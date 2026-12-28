// newdisk.c -- packing and unpacking the items in a memory card save

#include "common.h"

static uint32 NewDisk_GetSizeOneItem(NewDisk_ItemListT *oneitem);

/*
================
NewDisk_ID2Str

Returns a copy of the eight-byte item ID with a trailing zero for printing.
The next call overwrites the copy.
================
*/
char *NewDisk_ID2Str(char *ID)
{
    static char str[9];

    strncpy(str, ID, 8);
    str[8] = 0;
    return str;
}

/*
================
NewDisk_ItemListLength

Counts the items up to the first empty ID. A null list counts as empty.
================
*/
int NewDisk_ItemListLength(NewDisk_ItemListT *items)
{
    int count;

    if (!items) {
        return 0;
    }

    for (count = 0; items[count].ID[0]; count++) {
    }

    return count;
}

/*
================
NewDisk_CheckItemList

Returns -1 if two items have the same ID, or 0 if all IDs are distinct.
A negative count means to check the whole list.
================
*/
int NewDisk_CheckItemList(NewDisk_ItemListT *items, int count)
{
    int i;
    int j;

    if (count < 0) {
        count = NewDisk_ItemListLength(items);
    }

    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (strncmp(items[i].ID, items[j].ID, sizeof(items[i].ID)) == 0) {
                return -1;
            }
        }
    }

    return 0;
}

/*
================
NewDisk_ItemSearch

Returns the index of the first item with this ID, or -1 if there is none.
A negative count means to search the whole list.
================
*/
int NewDisk_ItemSearch(NewDisk_ItemListT *items, int count, char *ID)
{
    int i;

    if (count < 0) {
        count = NewDisk_ItemListLength(items);
    }

    for (i = 0; i < count; i++) {
        if (strncmp(items[i].ID, ID, sizeof(items[i].ID)) == 0) {
            return i;
        }
    }

    return -1;
}

/*
================
NewDisk_Save

Packs the listed items into a buffer for the memory card. Returns 1 and gives
the caller the buffer and its padded size in bytes, or returns 0 on failure.
================
*/
int NewDisk_Save(NewDisk_ItemListT *items, byte **ppdata, uint32 *psize)
{
    int itemcount;
    NewFileT *NFile;
    int ret;    // our name
    int i;
    DataBlockHdrT EndItemHeader;
    byte **pptr;
    uint32 size;
    char BlankDescription[256];

    itemcount = NewDisk_ItemListLength(items);
    if (NewDisk_CheckItemList(items, itemcount) < 0) {
        return 0;
    }

    NFile = NewFile_OpenNewMemBuffer(0);
    if (!NFile) {
        return 0;
    }

    // Reserve space for the PlayStation header.
    ret = NewFile_WriteBlock(NFile, BlankDescription, sizeof(BlankDescription));
    if (ret < 0) {
        NewFile_Close(NFile);
        return 0;
    }

    for (i = 0; i < itemcount; i++) {
        ret = NewDisk_WriteOneItem(NFile, &items[i]);
        if (ret < 0) {
            NewFile_Close(NFile);
            return 0;
        }
    }

    memset(&EndItemHeader, 0, sizeof(EndItemHeader));
    strncpy(EndItemHeader.ID, "*ENDEND*", sizeof(EndItemHeader.ID));
    EndItemHeader.Size = 0;

    if (NewFile_WriteBlock(NFile, &EndItemHeader, sizeof(EndItemHeader)) < 0) {
        NewFile_Close(NFile);
        return 0;
    }

    NewFile_GetDataAddressSize(NFile, (void **) &pptr, &size);
    *psize = GetSizeOnMemCard(size);

    // The bytes after the end marker come from this function itself.
    if (NewFile_WriteBlock(NFile, (void *) NewDisk_Save, *psize - size) < 0) {
        NewFile_Close(NFile);
        return 0;
    }

    NewFile_GetDataAddressSize(NFile, (void **) &pptr, psize);
    ChangeMemoryPtr((void **) pptr, (void **) ppdata);
    return 1;
}

/*
================
NewDisk_WriteOneItem

Writes the item's ID, size and data to the save buffer. Returns 0 on success,
-20 if the header write fails, -21 if the data write fails, or a negative callback result.
================
*/
int NewDisk_WriteOneItem(NewFileT *NFile, NewDisk_ItemListT *oneitem)
{
    int ret;
    void *Address;
    uint32 Size;
    NewDisk_CallbackInfoT cbdata;
    DataBlockHdrT ItemHeader;

    memset(&cbdata, 0, sizeof(cbdata));
    strncpy(cbdata.ID, oneitem->ID, sizeof(cbdata.ID));
    cbdata.tableitem = oneitem;

    cbdata.Reason = NEWDISK_REASON_STARTSAVING;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }

    cbdata.Reason = NEWDISK_REASON_GETADDRESS;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    Address = cbdata.Address1;
    if (!Address) {
        ExitPrintf("Error: NewDisk_WriteOneItem(): NULL address returned for item '%s'\n", NewDisk_ID2Str(oneitem->ID));
    }

    cbdata.Reason = NEWDISK_REASON_GETSIZE;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    Size = cbdata.Integer1;

    memset(&ItemHeader, 0, sizeof(ItemHeader));
    strncpy(ItemHeader.ID, oneitem->ID, sizeof(ItemHeader.ID));
    ItemHeader.Size = Size;

    if (NewFile_WriteBlock(NFile, &ItemHeader, sizeof(ItemHeader)) < 0) {
        return -20;
    }
    if (NewFile_WriteBlock(NFile, Address, Size) < 0) {
        return -21;
    }

    cbdata.Reason = NEWDISK_REASON_ENDSAVING;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

/*
================
NewDisk_Load

Restores the listed items and takes ownership of the buffer once the list passes
the duplicate check. If an item is missing, its callback can reject the save
or let the game clear the item's data.
Returns 0 on success or a negative error code on failure.
================
*/
int NewDisk_Load(NewDisk_ItemListT *items, byte **pUncompData)
{
    int itemcount;
    NewFileT *NFile;
    int ret;
    byte *itemflags;
    int i;
    int itemnum;
    NewDisk_CallbackInfoT cbdata;
    byte *Address;
    uint32 msize;    // BUG: read without being initialised

    itemcount = NewDisk_ItemListLength(items);
    if (NewDisk_CheckItemList(items, itemcount) < 0) {
        return -1;
    }

    NFile = NewFile_OpenExistingMemBuffer((void **) pUncompData, msize, 0);
    if (!NFile) {
        if (*pUncompData) {
            FreeMemory((void **) pUncompData);
        }
        return -5;
    }

    // Skip the PlayStation header.
    NewFile_Seek(NFile, 256, SCE_SEEK_SET);

    AllocateMemory((void **) &itemflags, itemcount, MEMORY_MANUAL_NO_MOVE);
    memset(itemflags, 0, itemcount);

    while (1) {
        ret = NewDisk_ReadOneItem(NFile, items, itemcount, &itemnum);
        if (ret < 0) {
            FreeMemory((void **) &itemflags);
            NewFile_Close(NFile);
            return ret;
        }

        if (ret == 0) {
            if (itemnum >= 0 && itemnum < itemcount) {
                itemflags[itemnum] = 1;
            }
        }

        if (ret == 10) {
            break;
        }
    }

    for (i = 0; i < itemcount; i++) {
        if (!itemflags[i]) {
            memset(&cbdata, 0, sizeof(cbdata));
            strncpy(cbdata.ID, items[i].ID, sizeof(cbdata.ID));
            cbdata.tableitem = &items[i];

            cbdata.Reason = NEWDISK_REASON_MISSINGONLOAD;
            ret = NewDisk_DoCallbacks(items[i].FuncPtr, &cbdata);
            if (ret < 0) {
                FreeMemory((void **) &itemflags);
                NewFile_Close(NFile);
                return ret;
            }

            cbdata.Reason = NEWDISK_REASON_GETADDRESS;
            ret = NewDisk_DoCallbacks(items[i].FuncPtr, &cbdata);
            if (ret < 0) {
                FreeMemory((void **) &itemflags);
                NewFile_Close(NFile);
                return ret;
            }
            Address = cbdata.Address1;
            if (!Address) {
                ExitPrintf("Error: NewDisk_Load(): NULL address returned for item '%s'\n", NewDisk_ID2Str(items[i].ID));
            }

            cbdata.Reason = NEWDISK_REASON_GETSIZE;
            ret = NewDisk_DoCallbacks(items[i].FuncPtr, &cbdata);
            if (ret < 0) {
                FreeMemory((void **) &itemflags);
                NewFile_Close(NFile);
                return ret;
            }

            memset(Address, 0, cbdata.Integer1);
        }
    }

    FreeMemory((void **) &itemflags);
    if (NewFile_Close(NFile) < 0) {
        return -3;
    }
    return 0;
}

/*
================
NewDisk_ReadOneItem

Reads the next item and puts its list index in *itemnum, or -1 if there is no match.
Returns 0 when the item loads, 1 when it skips an unknown ID, 10 at the end
marker or a negative error code on failure.
================
*/
int NewDisk_ReadOneItem(NewFileT *NFile, NewDisk_ItemListT *items, int itemcount, int *itemnum)
{
    int ret;
    void *Address;
    NewDisk_CallbackInfoT cbdata;
    NewDisk_ItemListT *oneitem;
    DataBlockHdrT ItemHeader;
    int itemindex;

    *itemnum = -1;

    if (itemcount < 0) {
        itemcount = NewDisk_ItemListLength(items);
    }

    if (NewFile_ReadBlock(NFile, &ItemHeader, sizeof(ItemHeader)) < 0) {
        return -4;
    }

    if (strncmp(ItemHeader.ID, "*ENDEND*", sizeof(ItemHeader.ID)) == 0) {
        return 10;
    }

    itemindex = NewDisk_ItemSearch(items, itemcount, ItemHeader.ID);
    if (itemindex == -1) {
        if (NewFile_Seek(NFile, ItemHeader.Size, SCE_SEEK_CUR) < 0) {
            return -21;
        }
        return 1;
    }
    if (itemindex < 0) {
        return -22;
    }

    oneitem = &items[itemindex];
    *itemnum = itemindex;

    memset(&cbdata, 0, sizeof(cbdata));
    strncpy(cbdata.ID, oneitem->ID, sizeof(cbdata.ID));
    cbdata.tableitem = oneitem;

    cbdata.Reason = NEWDISK_REASON_STARTLOADING;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }

    cbdata.Reason = NEWDISK_REASON_GETADDRESS;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    Address = cbdata.Address1;

    cbdata.Reason = NEWDISK_REASON_GETSIZE;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }

    // For a known item the callback supplies the number of bytes to read.
    if (NewFile_ReadBlock(NFile, Address, cbdata.Integer1) < 0) {
        return -22;
    }

    cbdata.Reason = NEWDISK_REASON_ENDLOADING;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

/*
================
NewDisk_DoCallbacks

Gives the item's callback first chance to handle the request. A zero result
passes the request to the default callback. Returns a positive value on
success or a negative error code on failure.
================
*/
int NewDisk_DoCallbacks(int (*usercallback)(), NewDisk_CallbackInfoT *cbdata)
{
    int ret = 0;

    if (usercallback) {
        ret = usercallback(cbdata);
    }

    if (ret == 0) {
        ret = NewDisk_DefaultCallback(cbdata);
    }

    if (ret == 0) {
        ExitPrintf("Error: NewDisk_DoCallbacks(): Default callback didn't handle a case (%d)\n", cbdata->Reason);
    }

    return ret;
}

/*
================
NewDisk_DefaultCallback

Supplies the address and size from the item list and decides whether a
missing item may be cleared on load. Returns 1 on success, a negative error
code on failure or 0 for an unknown request.
================
*/
int NewDisk_DefaultCallback(NewDisk_CallbackInfoT *cbdata)
{
    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        if (!cbdata->tableitem) {
            return -100;
        }
        if (!cbdata->tableitem->ItemAddress) {
            return -101;
        }
        cbdata->Address1 = cbdata->tableitem->ItemAddress;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        if (!cbdata->tableitem) {
            return -100;
        }
        if (!cbdata->tableitem->ItemSize) {
            return -101;
        }
        cbdata->Integer1 = cbdata->tableitem->ItemSize;
        return 1;

    case NEWDISK_REASON_MISSINGONLOAD:
        if ((cbdata->tableitem->ItemFlags & 0x10000) == 0) {
            return -1;
        } else {
            return 1;
        }

    case NEWDISK_REASON_STARTSAVING:
    case NEWDISK_REASON_STARTLOADING:
    case NEWDISK_REASON_ENDSAVING:
    case NEWDISK_REASON_ENDLOADING:
        return 1;

    default:
        return 0;
    }
}

/*
================
NewDisk_GetSizeOneItem

Returns the item's size in bytes including its header. On failure the
negative callback result comes back as an unsigned value.
================
*/
static uint32 NewDisk_GetSizeOneItem(NewDisk_ItemListT *oneitem)
{
    int ret;
    uint32 Size;
    NewDisk_CallbackInfoT cbdata;
    DataBlockHdrT ItemHeader;

    memset(&cbdata, 0, sizeof(cbdata));
    strncpy(cbdata.ID, oneitem->ID, sizeof(cbdata.ID));
    cbdata.tableitem = oneitem;

    cbdata.Reason = NEWDISK_REASON_GETSIZE;
    ret = NewDisk_DoCallbacks(oneitem->FuncPtr, &cbdata);
    if (ret < 0) {
        return ret;
    }
    Size = cbdata.Integer1;

    return sizeof(ItemHeader) + Size;
}

/*
================
NewDisk_GetSize

Returns the space the save needs on the memory card in bytes, rounded up
to a multiple of 1024. Duplicate item IDs give a size of zero.
================
*/
uint32 NewDisk_GetSize(NewDisk_ItemListT *items)
{
    int itemcount;
    int i;
    DataBlockHdrT EndItemHeader;
    uint32 size;

    itemcount = NewDisk_ItemListLength(items);
    if (NewDisk_CheckItemList(items, itemcount) < 0) {
        return 0;
    }

    size = 256;    // PlayStation header

    for (i = 0; i < itemcount; i++) {
        size += NewDisk_GetSizeOneItem(&items[i]);
    }

    size += sizeof(EndItemHeader);

    return GetSizeOnMemCard(size);
}
