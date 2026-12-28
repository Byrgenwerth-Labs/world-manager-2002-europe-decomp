// replay.c -- a goal that was saved on the memory card is shown again

#include "common.h"

static void ViewReplayInternal(void);

/*
================
ViewReplayInternal

Takes the loaded file apart and starts the match with it: 256 bytes for the memory card's own menu, then the header, the teams and the frames
================
*/
static void ViewReplayInternal(void)
{
    EnterGameInfoT *Enter;
    byte *BPtr;

    Enter = CreateEnterInfo();
    SetupReplay();

    BPtr = LoadedReplayStorage;
    BPtr += 256;
    memcpy(&ReplayHeader, BPtr, sizeof(ReplayHeader));
    BPtr += sizeof(ReplayHeader);
    memcpy(GetEnterInfo(), BPtr, sizeof(EnterGameInfoT));
    BPtr += sizeof(EnterGameInfoT);
    memcpy(Replay, BPtr, sizeof(ReplayT) * 400);
    FreeMemory((void **) &LoadedReplayStorage);

    GetEnterInfo()->PlayOptions.GameOption = 2;
    PS22001ScannerQWatch = 2;
    RunAMatch(Enter, 1);
}

/*
================
ViewReplay
================
*/
void ViewReplay(void)
{
    ViewReplayInternal();
}
