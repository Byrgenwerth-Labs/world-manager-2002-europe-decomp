// memory.c -- the game's memory pool and the pointers it keeps up to date when blocks move

#include "common.h"

static void CheckMemoryInit(void);
static void CheckMemHeader(MemoryHeaderT *mem);
static MemoryHeaderT *GetMemForPtr2Ptr(void **Ptr2Ptr);
static MemoryHeaderT *GetNextMem(MemoryHeaderT *Memory);
static MemoryHeaderT *GetBlock(int32 Size);
static MemoryHeaderT *FindOldestAutoBlock(void);
static MemoryHeaderT *GetBlockAtEnd(int32 Size);
static void JoinAllFreeBlocks(void);
static void SplitMem(MemoryHeaderT *Memory, int32 Size);

byte *MemoryBase = NULL;
static const int32 DebugLevel = 100;
int32 MemorySize;
uint32 MemoryFlags;

/*
================
InitMemory

Takes AllocSize kilobytes for the game's memory. A header at the end of it marks where it stops.
================
*/
void InitMemory(int32 AllocSize, uint32 Flags)
{
    int32 Size;
    MemoryHeaderT *Mem;

    if (MemoryBase) {
        ExitPrintf("Error: InitMemory(): Cannot initialise memory again\n");
    }

    Size = AllocSize * 1024;
    MemoryBase = malloc(Size);
    printf("InitMemory(): allocating %d bytes\n", Size);

    if (!MemoryBase) {
        ExitPrintf("Error: InitMemory(): malloc() failed: InitMemory() - size %d\n", Size);
    }
    if ((uint32) MemoryBase & 0xF) {
        ExitPrintf("Error: Memory base 0x%x incorrectly aligned.\n", MemoryBase);
    }

    MemorySize = Size;
    MemoryFlags = Flags;

    Mem = (MemoryHeaderT *) MemoryBase;
    Mem->Ptr2Ptr = NULL;
    Mem->Size = Size - sizeof(MemoryHeaderT);
    Mem->Type = MEMORY_FREE;
    Mem->AccessTime = 0;

    Mem = GetNextMem(Mem);
    Mem->Ptr2Ptr = NULL;
    Mem->Size = 0;
    Mem->Type = MEMORY_END;
    Mem->AccessTime = 0;

    printf("InitMemory(): %d bytes allocated\n", Size);
}

/*
================
UninitMemory

Gives the memory back. If something is still in use then, all blocks and a summary are printed.
================
*/
void UninitMemory(void)
{
    MemoryHeaderT *Mem;

    Mem = (MemoryHeaderT *) MemoryBase;
    if (!Mem) {
        ExitPrintf("Error: UninitMemory(): Cannot uninitialise before initialise\n");
    }
    FreeAutoMem();

    if (Mem->Type != MEMORY_FREE || Mem->Size != MemorySize - sizeof(MemoryHeaderT)) {
        while (Mem->Type != MEMORY_END) {
            CheckMemHeader(Mem);
            printf("UninitMemory(): Mem: 0x%06X ->Ptr2Ptr: 0x%06X  ->Size: %d  ->Type: %08X\n",
                    Mem, Mem->Ptr2Ptr, Mem->Size, Mem->Type);
            Mem = GetNextMem(Mem);
        }
        PrintMemSummary();
    }

    printf("UninitMemory(): All allocated memory released\n");
    free(MemoryBase);
    MemoryBase = NULL;
}

/*
================
CheckMemoryInit

Stops the game if its memory isn't set up
================
*/
static void CheckMemoryInit(void)
{
    if (!MemoryBase) {
        ExitPrintf("Error: Memory not initialised\n");
    }
}

/*
================
CheckMemHeader

Stops the game if a header is damaged: wrong address, unknown kind, or, for a block in use, a pointer that no longer points to it
================
*/
static void CheckMemHeader(MemoryHeaderT *mem)
{
    if (!mem) {
        ExitPrintf("Error: CheckMemHeader(): NULL pointer passed\n");
    }
    if ((byte *) mem < MemoryBase) {
        ExitPrintf("Error: CheckMemHeader(): address 0x%08X is before memory base 0x%08X\n", mem, MemoryBase);
    }
    if ((byte *) mem > MemoryBase + MemorySize) {
        ExitPrintf("Error: CheckMemHeader(): address 0x%08X is after memory end 0x%08X\n", mem, MemoryBase + MemorySize);
    }

    switch (mem->Type) {
    case MEMORY_END:
    case MEMORY_FREE:
        if (mem->Ptr2Ptr) {
            ExitPrintf("Error: CheckMemHeader(): Found Ptr2Ptr for free memory!\n");
        }
        break;
    case MEMORY_MANUAL_FREE:
    case MEMORY_AUTO_FREE:
    case MEMORY_MANUAL_NO_MOVE:
        if (!mem->Ptr2Ptr) {
            ExitPrintf("Error: CheckMemHeader(): No Ptr2Ptr for allocated memory!\n");
        }
        if (mem + 1 != *mem->Ptr2Ptr) {
            ExitPrintf("Error: CheckMemHeader(): Memory block has bad Ptr2Ptr\n");
        }
        break;
    default:
        ExitPrintf("Error: CheckMemHeader(): bad Mem type in header at 0x%08X\n", mem);
        break;
    }
}

/*
================
AllocateMemory

Gets a block of at least Size bytes, at an address that 16 divides, and puts its address into the caller's pointer.
The pointer has to stay where it is: when the block is moved, it is changed.
================
*/
void AllocateMemory(void **Ptr2Ptr, int32 Size, uint32 MemType)
{
    MemoryHeaderT *Mem;
    int32 BlockSize;

    CheckMemoryInit();

    Size = (Size + sizeof(MemoryHeaderT) - 1) / sizeof(MemoryHeaderT) * sizeof(MemoryHeaderT);
    BlockSize = Size + sizeof(MemoryHeaderT);
    if (MemType == MEMORY_MANUAL_NO_MOVE) {
        Mem = GetBlockAtEnd(BlockSize);
    } else {
        Mem = GetBlock(BlockSize);
    }
    CheckMemHeader(Mem);

    if ((uint32) (Mem + 1) & 0xF) {
        ExitPrintf("Allocated memory 0x%x not on 16 byte boundary!\n", Mem + 1);
    }
    Mem->Ptr2Ptr = Ptr2Ptr;
    Mem->Type = MemType;
    Mem->AccessTime = InterruptCounter;
    *Ptr2Ptr = Mem + 1;
}

/*
================
ResizeMemory

Makes a block smaller where it is, or larger into free memory behind it. If there isn't enough, the data goes to a new block and the caller's
pointer is changed.
================
*/
void ResizeMemory(void **Ptr2Ptr, int32 Size)
{
    MemoryHeaderT *Mem;
    MemoryHeaderT *NewMem;
    int32 BlockSize;
    int32 OtherBlock;

    CheckMemoryInit();

    Mem = GetMemForPtr2Ptr(Ptr2Ptr);
    CheckMemHeader(Mem);
    Size = (Size + sizeof(MemoryHeaderT) - 1) / sizeof(MemoryHeaderT) * sizeof(MemoryHeaderT);
    BlockSize = Size + sizeof(MemoryHeaderT);

    if (BlockSize != Mem->Size) {
        if (BlockSize < Mem->Size) {
            OtherBlock = Mem->Size - BlockSize;
            Mem->Size = BlockSize;

            Mem = GetNextMem(Mem);
            Mem->Ptr2Ptr = NULL;
            Mem->Size = OtherBlock;
            Mem->Type = MEMORY_FREE;
            Mem->AccessTime = 0;
            CheckMemHeader(Mem);
        } else {
            NewMem = GetNextMem(Mem);
            CheckMemHeader(NewMem);

            if (NewMem->Type == MEMORY_FREE && NewMem->Size + Mem->Size >= BlockSize) {
                if (DebugLevel > 100) {    // guess: the 100. The text is in the executable, and the compiler left the call out
                    printf("ResizeMemory(): adding following free block for resize\n");
                }
                if (NewMem->Size + Mem->Size > BlockSize) {
                    SplitMem(NewMem, BlockSize - Mem->Size);
                }
                if (NewMem->Size + Mem->Size != BlockSize) {
                    ExitPrintf("Error: ResizeMemory(): Memory block not split correctly\n");
                }

                Mem->Size = BlockSize;
                CheckMemHeader(Mem);
            } else {
                if (DebugLevel > 100) {    // guess: as above
                    printf("ResizeMemory(): creating a new block for resize\n");
                }
                if (Mem->Type == MEMORY_MANUAL_NO_MOVE) {
                    NewMem = GetBlockAtEnd(BlockSize);
                } else {
                    NewMem = GetBlock(BlockSize);
                }
                CheckMemHeader(NewMem);

                // Making room for the new block may have moved the old one.
                Mem = GetMemForPtr2Ptr(Ptr2Ptr);
                CheckMemHeader(Mem);
                memcpy(NewMem + 1, Mem + 1, Mem->Size - sizeof(MemoryHeaderT));

                NewMem->Ptr2Ptr = Mem->Ptr2Ptr;
                *NewMem->Ptr2Ptr = NewMem + 1;
                NewMem->Type = Mem->Type;
                NewMem->AccessTime = InterruptCounter;

                Mem->Ptr2Ptr = NULL;
                Mem->Type = MEMORY_FREE;
                Mem->AccessTime = 0;

                CheckMemHeader(NewMem);
                CheckMemHeader(Mem);
            }
        }
    }
}

/*
================
FreeMemory

Frees a block and clears the caller's pointer
================
*/
void FreeMemory(void **Ptr2Ptr)
{
    MemoryHeaderT *Mem;

    CheckMemoryInit();
    Mem = GetMemForPtr2Ptr(Ptr2Ptr);
    CheckMemHeader(Mem);

    *Ptr2Ptr = NULL;
    Mem->Ptr2Ptr = NULL;
    Mem->Type = MEMORY_FREE;
}

/*
================
ChangeMemoryPtr

Gives a block to another pointer and clears the old one. The block stays where it is.
================
*/
void ChangeMemoryPtr(void **OldPtr2Ptr, void **NewPtr2Ptr)
{
    MemoryHeaderT *Mem;

    CheckMemoryInit();
    Mem = GetMemForPtr2Ptr(OldPtr2Ptr);
    CheckMemHeader(Mem);

    Mem->Ptr2Ptr = NewPtr2Ptr;
    *NewPtr2Ptr = *OldPtr2Ptr;
    *OldPtr2Ptr = NULL;
    CheckMemHeader(Mem);
}

/*
================
FreeAutoMem

Frees all blocks of the kind that is freed by itself, clears their pointers, and joins and moves the rest together
================
*/
void FreeAutoMem(void)
{
    MemoryHeaderT *Mem;

    printf("Freeing all auto memory.\n");
    CheckMemoryInit();

    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);
        if (Mem->Type == MEMORY_AUTO_FREE) {
            FreeMemory(Mem->Ptr2Ptr);
        }
    }

    JoinAllFreeBlocks();
    TidyMemory();
}

/*
================
Gfxlib_GetMemorySize

How many bytes, without the headers: 0 all of the memory, 1 free, 2 free or freed by itself, 3 in use, 4 in use until it is freed by hand, 5 the
largest free block, 6 in use and not to be moved
================
*/
uint32 Gfxlib_GetMemorySize(short Type)
{
    int32 AutoSize;
    int32 ManualSize;
    int32 ManualFixedSize;
    int32 FreeSize;
    int32 LargestFree;
    MemoryHeaderT *Mem;

    CheckMemoryInit();

    AutoSize = 0;
    ManualSize = 0;
    ManualFixedSize = 0;
    FreeSize = 0;
    LargestFree = 0;

    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);

        switch (Mem->Type) {
        case MEMORY_MANUAL_NO_MOVE:
            ManualFixedSize += Mem->Size - sizeof(MemoryHeaderT);
            break;
        case MEMORY_MANUAL_FREE:
            ManualSize += Mem->Size - sizeof(MemoryHeaderT);
            break;
        case MEMORY_AUTO_FREE:
            AutoSize += Mem->Size - sizeof(MemoryHeaderT);
            break;
        case MEMORY_FREE:
            FreeSize += Mem->Size - sizeof(MemoryHeaderT);
            if (Mem->Size - sizeof(MemoryHeaderT) > LargestFree) {
                LargestFree = Mem->Size - sizeof(MemoryHeaderT);
            }
            break;
        }
    }

    switch (Type) {
    case 0:
        return (ManualSize + FreeSize) + (ManualFixedSize + AutoSize);
    case 1:
        return FreeSize;
    case 2:
        return AutoSize + FreeSize;
    case 3:
        return ManualSize + AutoSize + ManualFixedSize;
    case 4:
        return ManualSize + ManualFixedSize;
    case 5:
        return LargestFree;
    case 6:
        return ManualFixedSize;
    default:
        ExitPrintf("Gfxlib_GetMemorySize(): Unknown type parameter");
        break;
    }

    return -1;
}

/*
================
DebugMemSummary

Prints how many blocks of each kind there are, their size together and the largest, with the headers.
Gives the lines as texts, with NULL behind the last; the next call overwrites them.
================
*/
char **DebugMemSummary(void)
{
    MemoryHeaderT *Mem;
    int type;
    int i;
    int size[4];
    int count[4];
    int largest[4];
    char *text[4] = { "Free", "ManualFree", "AutoFree", "ManualNoMove" };
    static char str[5][64];
    static char *strtab[6];

    Mem = (MemoryHeaderT *) MemoryBase;

    for (i = 0; i < 4; i++) {
        count[i] = 0;
        size[i] = 0;
        largest[i] = 0;
    }

    while (Mem->Type != MEMORY_END) {
        CheckMemHeader(Mem);

        switch (Mem->Type) {
        case MEMORY_FREE:
            type = 0;
            break;
        case MEMORY_MANUAL_FREE:
            type = 1;
            break;
        case MEMORY_AUTO_FREE:
            type = 2;
            break;
        case MEMORY_MANUAL_NO_MOVE:
            type = 3;
            break;
        default:
            type = -1;
            break;
        }

        if (type != -1) {
            count[type]++;
            size[type] += Mem->Size;
            if (Mem->Size > largest[type]) {
                largest[type] = Mem->Size;
            }
        }

        Mem = GetNextMem(Mem);
    }

    strtab[0] = "MEM TYPE      NUM  TOTAL               LARGEST";
    printf("MEM TYPE      NUM  TOTAL          LARGEST\n");
    for (i = 0; i < 4; i++) {
        sprintf(str[i + 1], "%-12s  %3d  %9d (%5dk)  %9d (%5dk)",
                text[i], count[i], size[i], size[i] / 1024, largest[i], largest[i] / 1024);
        printf("%s  %d  %d (%dk)  %d (%dk)\n", text[i], count[i], size[i], size[i] / 1024, largest[i], largest[i] / 1024);
        strtab[i + 1] = str[i + 1];
    }

    strtab[5] = NULL;
    return strtab;
}

/*
================
PrintMemSummary

Prints the summary, in even columns
================
*/
void PrintMemSummary(void)
{
    char **strptr;

    strptr = DebugMemSummary();

    while (*strptr) {
        printf("%s\n", *strptr);
        strptr++;
    }
}

/*
================
SetMemAge

Changes a block's age: of the blocks that are freed by themselves the one with the lowest goes first
================
*/
void SetMemAge(void **Ptr2Ptr, int32 Age)
{
    MemoryHeaderT *Mem;

    CheckMemoryInit();
    Mem = GetMemForPtr2Ptr(Ptr2Ptr);
    CheckMemHeader(Mem);
    Mem->AccessTime = Age;
}

/*
================
SetMemType

Changes the kind of a block: whether it may be moved, and whether it is freed by itself
================
*/
void SetMemType(void **Ptr2Ptr, uint32 MemType)
{
    MemoryHeaderT *Mem;

    CheckMemoryInit();
    Mem = GetMemForPtr2Ptr(Ptr2Ptr);
    CheckMemHeader(Mem);
    Mem->Type = MemType;
}

/*
================
GetMemForPtr2Ptr

The header of a block, from the address of its pointer. Stops the game if the block doesn't belong to that pointer.
================
*/
static MemoryHeaderT *GetMemForPtr2Ptr(void **Ptr2Ptr)
{
    MemoryHeaderT *Mem;

    Mem = (MemoryHeaderT *) *Ptr2Ptr - 1;

    if (Mem->Ptr2Ptr != Ptr2Ptr) {
        ExitPrintf("Error: GetMemForPtr2Ptr(): Pointer is not for this memory (Ptr2Ptr=0x%08X, Mem->Ptr2Ptr=0x%08X)\n",
                Ptr2Ptr, Mem->Ptr2Ptr);
    }

    return Mem;
}

/*
================
GetNextMem

The header behind this block. There is none behind the one that marks the end.
================
*/
static MemoryHeaderT *GetNextMem(MemoryHeaderT *Memory)
{
    if (Memory->Size == 0) {
        ExitPrintf("GetNextMem(): memory list badly linked");
    }

    return (MemoryHeaderT *) ((byte *) Memory + Memory->Size);
}

/*
================
GetBlock

The first free block that is large enough, cut to Size bytes with its header. To make room it frees blocks that may be freed by themselves, the
oldest first, and moves others.
================
*/
static MemoryHeaderT *GetBlock(int32 Size)
{
    MemoryHeaderT *Mem;
    int32 CurrentFree;

    JoinAllFreeBlocks();

    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);
        if (Mem->Type == MEMORY_FREE) {
            if (Mem->Size >= Size) {
                if (Mem->Size > Size) {
                    SplitMem(Mem, Size);
                }
                return Mem;
            }
        }
    }

    CurrentFree = Gfxlib_GetMemorySize(1);

    while (CurrentFree < Size + 64) {
        Mem = FindOldestAutoBlock();
        if (!Mem) {
            break;
        }

        CheckMemHeader(Mem);
        printf("Freeing one auto memory.\n");
        CurrentFree += Mem->Size;
        FreeMemory(Mem->Ptr2Ptr);
    }

    JoinAllFreeBlocks();

    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);
        if (Mem->Type == MEMORY_FREE) {
            if (Mem->Size >= Size) {
                if (Mem->Size > Size) {
                    SplitMem(Mem, Size);
                }
                return Mem;
            }
        }
    }

    TidyMemory();

    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);
        if (Mem->Type == MEMORY_FREE) {
            if (Mem->Size >= Size) {
                if (Mem->Size > Size) {
                    SplitMem(Mem, Size);
                }
                return Mem;
            }
        }
    }

    // Fixed blocks can still leave the free space in pieces.
    while (TRUE) {
        Mem = FindOldestAutoBlock();
        if (!Mem) {
            break;
        }

        printf("Freeing one auto memory.\n");
        CheckMemHeader(Mem);
        FreeMemory(Mem->Ptr2Ptr);
        TidyMemory();

        for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
            CheckMemHeader(Mem);
            if (Mem->Type == MEMORY_FREE) {
                if (Mem->Size >= Size) {
                    if (Mem->Size > Size) {
                        SplitMem(Mem, Size);
                    }
                    return Mem;
                }
            }
        }
    }

    printf("%d Kbytes needed\n", Size / 1024);
    DebugMemSummary();
    printf("Error: GetBlock(): Cannot get block of %d bytes\n", Size);
    ExitPrintf("Error: GetBlock(): Cannot get block of %d bytes\n", Size);
    return NULL;
}

/*
================
FindOldestAutoBlock

The oldest block of those that are freed by themselves; NULL if there is none
================
*/
static MemoryHeaderT *FindOldestAutoBlock(void)
{
    MemoryHeaderT *Mem;
    MemoryHeaderT *OldestMem;

    OldestMem = NULL;
    for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
        CheckMemHeader(Mem);
        if (Mem->Type == MEMORY_AUTO_FREE) {
            if (!OldestMem || OldestMem->AccessTime > Mem->AccessTime) {
                OldestMem = Mem;
            }
        }
    }

    if (OldestMem) {
        CheckMemHeader(OldestMem);
    }

    return OldestMem;
}

/*
================
GetBlockAtEnd

A piece of Size bytes, with its header, at the end of the last free block that is large enough: for blocks that aren't moved. To make room it frees
and moves others.
================
*/
static MemoryHeaderT *GetBlockAtEnd(int32 Size)
{
    MemoryHeaderT *Mem;
    MemoryHeaderT *LastFreeMem;
    int32 CurrentFree;

    JoinAllFreeBlocks();
    TidyMemory();

    CurrentFree = Gfxlib_GetMemorySize(1);

    while (CurrentFree < Size + 64) {
        Mem = FindOldestAutoBlock();
        if (!Mem) {
            break;
        }

        CheckMemHeader(Mem);
        printf("Freeing one auto memory.\n");
        CurrentFree += Mem->Size;
        FreeMemory(Mem->Ptr2Ptr);
    }

    JoinAllFreeBlocks();
    TidyMemory();

    do {
        LastFreeMem = NULL;
        for (Mem = (MemoryHeaderT *) MemoryBase; Mem->Type != MEMORY_END; Mem = GetNextMem(Mem)) {
            CheckMemHeader(Mem);

            if (Mem->Type == MEMORY_FREE) {
                if (Mem->Size >= Size) {
                    LastFreeMem = Mem;
                }
            }
        }

        if (!LastFreeMem) {
            Mem = FindOldestAutoBlock();
            if (!Mem) {
                break;
            }

            CheckMemHeader(Mem);
            printf("Freeing one auto memory.\n");
            FreeMemory(Mem->Ptr2Ptr);
            JoinAllFreeBlocks();
            TidyMemory();
        }
    } while (!LastFreeMem);

    if (!LastFreeMem) {
        printf("%d Kbytes needed\n", Size / 1024);
        DebugMemSummary();
        printf("Error: GetBlockAtEnd(): failed to find a free block of %d bytes\n", Size);
        ExitPrintf("Error: GetBlockAtEnd(): failed to find a free block of %d bytes\n", Size);
    }

    Mem = LastFreeMem;
    if (Mem->Size > Size) {
        SplitMem(Mem, Mem->Size - Size);
        Mem = GetNextMem(Mem);
    }

    return Mem;
}

/*
================
TidyMemory

Moves the blocks that may be moved to the front, over the free ones, and changes their pointers.
Free blocks beside each other have to be joined before.
================
*/
void TidyMemory(void)
{
    MemoryHeaderT *Mem;
    MemoryHeaderT *Mem2;
    int32 FreeSize;

    Mem = (MemoryHeaderT *) MemoryBase;

    while (Mem->Type != MEMORY_END) {
        CheckMemHeader(Mem);

        if (Mem->Type == MEMORY_FREE) {
            Mem2 = GetNextMem(Mem);
            CheckMemHeader(Mem2);

            if (Mem2->Type == MEMORY_END) {
                break;
            }
            if (Mem2->Type == MEMORY_MANUAL_NO_MOVE) {
                Mem = Mem2;
                continue;
            }

            FreeSize = Mem->Size;
            memmove(Mem, Mem2, Mem2->Size);
            *Mem->Ptr2Ptr = Mem + 1;

            // The gap now follows the block that moved.
            Mem2 = GetNextMem(Mem);
            Mem2->Ptr2Ptr = NULL;
            Mem2->Size = FreeSize;
            Mem2->Type = MEMORY_FREE;
            Mem2->AccessTime = 0;
            JoinAllFreeBlocks();
            continue;
        }

        Mem = GetNextMem(Mem);
    }
}

/*
================
JoinAllFreeBlocks

Makes one block of free ones that stand beside each other
================
*/
static void JoinAllFreeBlocks(void)
{
    MemoryHeaderT *Mem;
    MemoryHeaderT *MemNext;

    Mem = (MemoryHeaderT *) MemoryBase;

    while (TRUE) {
        CheckMemHeader(Mem);
        MemNext = GetNextMem(Mem);
        CheckMemHeader(MemNext);

        if (MemNext->Type == MEMORY_END) {
            break;
        }

        if (Mem->Type == MEMORY_FREE && MemNext->Type == MEMORY_FREE) {
            Mem->Size += MemNext->Size;
        } else {
            Mem = MemNext;
        }
    }
}

/*
================
SplitMem

Cuts a free block in two; the first gets Size bytes with its header
================
*/
static void SplitMem(MemoryHeaderT *Memory, int32 Size)
{
    int32 NewSize;

    CheckMemHeader(Memory);

    if (Memory->Type != MEMORY_FREE) {
        ExitPrintf("Error: SplitMem(): Cannot split non-free block\n");
    }
    if (Size % sizeof(MemoryHeaderT)) {
        ExitPrintf("Error: SplitMem(): Split size must be a multiple of MemoryHeaderT\n");
    }
    if (Size >= Memory->Size) {
        ExitPrintf("Error: SplitMem(): Split size must be smaller than block size!\n");
    }

    NewSize = Memory->Size - Size;
    Memory->Size = Size;
    Memory = GetNextMem(Memory);
    Memory->Ptr2Ptr = NULL;
    Memory->Size = NewSize;
    Memory->Type = MEMORY_FREE;
    Memory->AccessTime = 0;
    CheckMemHeader(Memory);
}

/*
================
Type2Str

The name of a kind of block, for the lists
================
*/
char *Type2Str(int32 Type)
{
    static char *MemTypeStr[6] = {
        "**INVALID**",
        "End",
        "Free",
        "ManualFree",
        "AutoFree",
        "ManualNoMove"
    };

    switch (Type) {
    case MEMORY_END:
        return MemTypeStr[1];
    case MEMORY_FREE:
        return MemTypeStr[2];
    case MEMORY_MANUAL_FREE:
        return MemTypeStr[3];
    case MEMORY_AUTO_FREE:
        return MemTypeStr[4];
    case MEMORY_MANUAL_NO_MOVE:
        return MemTypeStr[5];
    default:
        return MemTypeStr[0];
    }
}

/*
================
DebugListMem

Prints every block with its pointer, size, kind and age, and the size of all together
================
*/
void DebugListMem(void)
{
    MemoryHeaderT *Mem;
    int32 Size;

    Mem = (MemoryHeaderT *) MemoryBase;
    Size = 0;
    printf("\n------------\n");

    while (Mem->Type != MEMORY_END) {
        CheckMemHeader(Mem);
        printf("Mem: 0x%06X ->Ptr2Ptr: 0x%06X  ->Size: %d  ->Type: %s  ->AccTime: %d\n",
                Mem, Mem->Ptr2Ptr, Mem->Size, Type2Str(Mem->Type), Mem->AccessTime);

        Size += Mem->Size;
        Mem = GetNextMem(Mem);
    }

    printf("DebugListMem(): Total size: %d\n", Size);
}
