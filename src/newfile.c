// newfile.c -- reading and writing save files in memory

#include "common.h"

/*
================
NewFile_WriteBlock

Writes a block at the present position, and makes the memory larger when it has to. Gives -1 if the file has no memory, otherwise 0.
================
*/
int NewFile_WriteBlock(NewFileT *DiskInfo, void *Data, uint32 Size)
{
    if (DiskInfo->MemBuffer) {
        if (DiskInfo->BufOffset + Size > DiskInfo->BufAllocSize) {
            ResizeMemory((void **) &DiskInfo->MemBuffer, DiskInfo->BufOffset + Size + 4096);
            DiskInfo->BufAllocSize = DiskInfo->BufOffset + Size + 4096;
        }

        memcpy(&DiskInfo->MemBuffer[DiskInfo->BufOffset], Data, Size);
        DiskInfo->BufOffset += Size;

        if (DiskInfo->BufOffset > DiskInfo->BufSize) {
            DiskInfo->BufSize = DiskInfo->BufOffset;
        }
        return 0;
    }
    return -1;
}

/*
================
NewFile_ReadBlock

Reads a block and moves the position behind it. Gives -1, and reads nothing, if the file has no memory or fewer bytes are left; otherwise 0.
================
*/
int NewFile_ReadBlock(NewFileT *DiskInfo, void *Data, uint32 Size)
{
    if (DiskInfo->MemBuffer) {
        if (DiskInfo->BufOffset + Size > DiskInfo->BufSize) {
            return -1;
        }

        memcpy(Data, &DiskInfo->MemBuffer[DiskInfo->BufOffset], Size);
        DiskInfo->BufOffset += Size;
        return 0;
    }
    return -1;
}

/*
================
NewFile_Seek

Moves the position, counted from the start, the present position or the end. It can't go past the end: that gives -1, otherwise 0.
================
*/
int NewFile_Seek(NewFileT *DiskInfo, int32 Offset, int Where)
{
    uint32 base;

    if (DiskInfo->MemBuffer) {
        switch (Where) {
        case SCE_SEEK_SET:
            base = 0;
            break;
        case SCE_SEEK_CUR:
            base = DiskInfo->BufOffset;
            break;
        case SCE_SEEK_END:
            base = DiskInfo->BufSize;
            break;
        default:
            return -1;
        }

        if (base + Offset > DiskInfo->BufSize) {
            return -1;
        }

        DiskInfo->BufOffset = base + Offset;
        return 0;
    }
    return -1;
}

/*
================
NewFile_OpenNewMemBuffer

Makes an empty file with room for 4096 bytes; NULL if there is no memory for its description
================
*/
NewFileT *NewFile_OpenNewMemBuffer(int32 Flags)
{
    NewFileT *diskinfo;

    diskinfo = malloc(sizeof(NewFileT));
    if (!diskinfo) {
        return NULL;
    }
    memset(diskinfo, 0, sizeof(NewFileT));

    AllocateMemory((void **) &diskinfo->MemBuffer, 4096, MEMORY_MANUAL_FREE);

    diskinfo->BufAllocSize = 4096;
    diskinfo->BufSize = 0;
    diskinfo->BufOffset = 0;
    return diskinfo;
}

/*
================
NewFile_OpenExistingMemBuffer

Makes a file of memory that is there already, and takes it over: the caller's pointer is cleared. NULL if there is no memory for its description.
================
*/
NewFileT *NewFile_OpenExistingMemBuffer(void **Ptr2Ptr, uint32 MemorySize, int32 Flags)
{
    NewFileT *diskinfo;

    diskinfo = malloc(sizeof(NewFileT));
    if (!diskinfo) {
        return NULL;
    }
    memset(diskinfo, 0, sizeof(NewFileT));

    ChangeMemoryPtr(Ptr2Ptr, (void **) &diskinfo->MemBuffer);
    diskinfo->BufSize = MemorySize;
    diskinfo->BufAllocSize = MemorySize;
    return diskinfo;
}

/*
================
NewFile_GetDataAddressSize

Where the pointer to the file's memory stands, and how many bytes are in use. Gives -1 if the file has no memory, otherwise 0.
================
*/
int NewFile_GetDataAddressSize(NewFileT *diskinfo, void **Ptr2Ptr, uint32 *pSize)
{
    if (diskinfo->MemBuffer) {
        *Ptr2Ptr = &diskinfo->MemBuffer;
        *pSize = diskinfo->BufSize;
        return 0;
    }
    return -1;
}

/*
================
NewFile_Close

Frees the file's memory, but not its description. Always gives 0.
================
*/
int NewFile_Close(NewFileT *diskinfo)
{
    if (diskinfo->MemBuffer) {
        FreeMemory((void **) &diskinfo->MemBuffer);
    }
    return 0;
}
