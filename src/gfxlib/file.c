// file.c -- opening files on the disc and reading whole or partial sectors

#include "common.h"

static void ReinitCD(void);
static void CDMInit(void);
static int CDMOpen(char *Filename);
static void CDMClose(long i);
static void RetryingRead(short NumSects, unsigned long *Buffer, u_int WhereL);
static long CDMReadNonBlock(char *Buffer, long Num, void (*CallbackFn)());
static void CDMCallbackFn(int val);

static sceCdRMode OurCDMode = { 6, 1, 0, 0 };
static u_char cb_stack[8192];
static int my_thid;
static sceCdlFILE Phibes[10];
static char PhibesUsed[10];
static char SectorBuffer[2048];
static short BufferPos;
static u_int WhereNow;
static short GlobalNumSex;
static char *GlobalBuffer;
static void (*GlobalCallbackFn)();
static short NumTotalAttempts;

/*
================
ReinitCD

Waits 100 frames and then for the drive, after errors
================
*/
static void ReinitCD(void)
{
    int i;

    printf("ReinitCD\n");

    for (i = 0; i < 100; i++) {
        sceGsSyncV(0);
    }
    sceCdDiskReady(0);
}

/*
================
CDMInit

Sets the drive up; no file is open
================
*/
static void CDMInit(void)
{
    long i;

    sceCdInit(SCECdINIT);
    sceCdMmode(1);
    sceFsReset();
    sceCdInitEeCB(0, cb_stack, sizeof(cb_stack));
    my_thid = GetThreadId();
    ChangeThreadPriority(my_thid, 1);
    sceCdDiskReady(0);

    for (i = 0; i < 10; i++) {
        PhibesUsed[i] = 0;
    }
}

/*
================
CDMOpen

Looks a file up on the disc and gives its number, 0 to 9. There is one position for all open files: it goes to the start of this one.
================
*/
static int CDMOpen(char *Filename)
{
    int i;
    short SearchAttempts;
    sceCdlLOCCD cl;

    for (i = 0; i < 10; i++) {
        if (!PhibesUsed[i]) {
            break;
        }
    }
    if (i == 10) {
        ExitPrintf("Too many open files!!!\n");
    }

    PhibesUsed[i] = 1;
    while (sceCdDiskReady(0) != SCECdComplete) {
    }

    do {
        SearchAttempts = 0;

        // After the third failure it searches a fourth time before it looks at the count.
        while ((sceCdSearchFile(&Phibes[i], Filename) != 1 ||
                sceCdSync(0) != 0 || sceCdGetError() != 0) && SearchAttempts < 3) {
            SearchAttempts++;
        }
        if (SearchAttempts >= 3) {
            printf("Trying to open '%s'\n", Filename);
            ReinitCD();
        }
    } while (SearchAttempts >= 3);

    sceCdIntToPos(Phibes[i].lsn, &cl);
    printf("File pos Minute %d Second %d Sector %d\n", cl.minute, cl.second, cl.sector);

    BufferPos = 2048;
    WhereNow = Phibes[i].lsn;
    return i;
}

/*
================
CDMClose

Gives the number free. What is left of the last sector is thrown away.
================
*/
static void CDMClose(long i)
{
    PhibesUsed[i] = 0;
    BufferPos = 2048;
}

/*
================
RetryingRead

Reads whole sectors and waits until they are there
================
*/
static void RetryingRead(short NumSects, unsigned long *Buffer, u_int WhereL)
{
    short ReadAttempts = 0;

    while (TRUE) {
        while (ReadAttempts < 3) {
            if (sceCdRead(WhereL, NumSects, Buffer, &OurCDMode) == 1 && sceCdSync(0) == 0 && sceCdGetError() == 0) {
                return;
            }
            ReadAttempts++;
        }

        // BUG: ReadAttempts stays 3, so this goes on for ever without another read
        ReinitCD();
    }
}

/*
================
CDMRead

Reads Num bytes from the present position and waits for them. The rest of the last sector is kept for the next call. Always gives 1.
================
*/
long CDMRead(char *Buffer, long Num)
{
    short NumSex;
    u_int Where;

    if (BufferPos < 2048) {
        if (BufferPos + Num <= 2048) {
            memcpy(Buffer, &SectorBuffer[BufferPos], Num);
            BufferPos += Num;
            return 1;
        } else {
            memcpy(Buffer, &SectorBuffer[BufferPos], 2048 - BufferPos);
            Num -= 2048 - BufferPos;
            Buffer += 2048 - BufferPos;
        }
    }

    NumSex = (Num + 2047) / 2048;
    Where = WhereNow;

    if ((Num & 0x7FF) == 0) {
        RetryingRead(NumSex, (unsigned long *) Buffer, Where);
        WhereNow += NumSex;
        BufferPos = 2048;
    } else {
        if (NumSex > 1) {
            RetryingRead(NumSex - 1, (unsigned long *) Buffer, Where);
            Buffer += (NumSex - 1) * 2048;
            WhereNow += NumSex - 1;
            Where = WhereNow;
            Num -= (NumSex - 1) * 2048;
        }

        RetryingRead(1, (unsigned long *) SectorBuffer, Where);
        BufferPos = Num;
        WhereNow++;
        memcpy(Buffer, SectorBuffer, Num);
    }

    return 1;
}

/*
================
CDMReadNonBlock

Starts to read whole sectors, from the start of a sector, and gives 1 without waiting. CallbackFn is called when they are there; until then nothing
else may be read.
================
*/
static long CDMReadNonBlock(char *Buffer, long Num, void (*CallbackFn)())
{
    u_int Where;

    if (BufferPos < 2048 || (Num & 0x7FF) != 0) {
        ExitPrintf("Please only use whole sectors in non-blocking functions\n");
    }

    GlobalNumSex = (Num + 2047) / 2048;
    GlobalCallbackFn = CallbackFn;
    GlobalBuffer = Buffer;
    NumTotalAttempts = 0;

    Where = WhereNow;
    sceCdCallback(CDMCallbackFn);

    // BUG: sceCdRead() gives 0 when it fails, so this asks for the same sectors again until the drive refuses because it is busy.
    while (sceCdRead(Where, GlobalNumSex, Buffer, &OurCDMode) != 0) {
    }
    return 1;
}

/*
================
CDMCallbackFn

The drive has finished a read: after an error it is started again, otherwise the position moves on and the function of CDMReadNonBlock() is called
================
*/
static void CDMCallbackFn(int val)
{
    u_int Where;

    if (val != SCECdFuncRead) {
        printf("CDMCallbackfunction passed %d.\n", val);
        return;
    }

    printf("CDMCallbackfunction passed SCECdFuncRead.\n");

    if (sceCdGetError() != 0) {
        NumTotalAttempts++;

        if (NumTotalAttempts >= 3) {
            ReinitCD();
            NumTotalAttempts = 0;
        }

        Where = WhereNow;

        // BUG: as in CDMReadNonBlock()
        while (sceCdRead(Where, GlobalNumSex, GlobalBuffer, &OurCDMode) != 0) {
        }
    } else {
        WhereNow += GlobalNumSex;
        BufferPos = 2048;
        sceCdCallback(NULL);
        GlobalCallbackFn();
    }
}

/*
================
CDMFileSize

A file's size in bytes
================
*/
u_int CDMFileSize(int i)
{
    return Phibes[i].size;
}

/*
================
CDMSeek

Moves the position to Pos bytes from the start of a file, without a look at the file's size. Always gives 1.
================
*/
int CDMSeek(long i, u_int Pos)
{
    int Whereint;
    long NumSex;

    Whereint = Phibes[i].lsn;
    NumSex = (Pos + 2048) / 2048 - 1;
    WhereNow = Whereint + NumSex;
    BufferPos = Pos - NumSex * 2048;

    if (BufferPos > 0) {
        // BUG: this is the first sector of the file, and not the one that Pos is in
        RetryingRead(1, (unsigned long *) SectorBuffer, Whereint);
        WhereNow++;
    } else {
        BufferPos = 2048;
    }
    return 1;
}

/*
================
CDMSkip

Moves the position forward by Pos bytes. It reads only when it lands in the middle of a new sector. Always gives 1.
================
*/
long CDMSkip(u_int Pos)
{
    long NumSex;

    if (BufferPos + Pos <= 2048) {
        BufferPos += Pos;
        return 1;
    }

    Pos -= 2048 - BufferPos;

    if ((Pos & 0x7FF) == 0) {
        BufferPos = 2048;
        WhereNow += Pos / 2048;
    } else {
        NumSex = (Pos + 2048) / 2048;
        WhereNow += NumSex - 1;

        RetryingRead(1, (unsigned long *) SectorBuffer, WhereNow);
        WhereNow++;
        BufferPos = Pos & 0x7FF;
    }

    return 1;
}

/*
================
InitFileSystem

Sets the drive up for the functions below
================
*/
void InitFileSystem(void)
{
    CDMInit();
}

/*
================
OpenFile

Opens a file on the disc and gives its number. The next read starts at its beginning, even if another file is open.
================
*/
int OpenFile(char *FName)
{
    return CDMOpen(FName);
}

/*
================
FileSize

An open file's size in bytes
================
*/
int FileSize(int file)
{
    return CDMFileSize(file);
}

/*
================
FileSeek

Moves the position to Pos bytes from the start of the file. Behind the first sector only the starts of sectors work (CDMSeek).
================
*/
void FileSeek(int file, int Pos)
{
    CDMSeek(file, Pos);
}

/*
================
FileSkip

Moves the position forward. It is the same one for all files, so file is not used.
================
*/
void FileSkip(int file, int Pos)
{
    CDMSkip(Pos);
}

/*
================
FileRead

Reads Len bytes at the position, which is the same one for all files, and waits for them
================
*/
void FileRead(int file, int Len, void *Buffer)
{
    CDMRead(Buffer, Len);
}

/*
================
FileReadNonBlock

Starts to read Len bytes, whole sectors only, and calls Fn when they are there. Until then nothing else may be read.
================
*/
void FileReadNonBlock(int file, int Len, void *Buffer, void (*Fn)())
{
    CDMReadNonBlock(Buffer, Len, Fn);
}

/*
================
CloseFile

Closes a file. What is left of the last sector is thrown away.
================
*/
void CloseFile(int file)
{
    CDMClose(file);
}

/*
================
ReadWholeFile

Gets memory for a file and reads it. Its address goes to BufferPtr, and its size comes back.
================
*/
int ReadWholeFile(char *Filename, void **BufferPtr, uint32 MemType)
{
    int Size;
    int file;

    file = OpenFile(Filename);
    Size = FileSize(file);
    AllocateMemory(BufferPtr, Size, MemType);
    FileRead(file, Size, *BufferPtr);
    CloseFile(file);
    return Size;
}
