// timerint.c -- counts vertical syncs and scan lines and runs poll functions on each vertical sync

#include "common.h"

static int InterruptPollFunction(int ignore);
volatile long InterruptCounter = 0;    // volatile: the vertical sync interrupt increments it while message boxes wait on it
volatile short PollFunctionsValid = 0;    // volatile: the vertical sync interrupt checks this flag while the game changes the poll list
void (*PollFunction[5])();
static int (*OldFn)();
static unsigned long HSyncTimer;

/*
================
InterruptPollFunction

Updates both counters on each vertical sync. Runs the poll functions in slot order unless the list is being changed.
================
*/
static int InterruptPollFunction(int ignore)
{
    int i;

    InterruptCounter++;

    HSyncTimer += *T0_COUNT;
    *T0_COUNT = 0;

    if (PollFunctionsValid) {
        for (i = 0; i < 5; i++) {
            if (PollFunction[i]) {
                PollFunction[i]();
            }
        }
    }
    return 0;
}

/*
================
GetHSyncTimer

Returns the total number of scan lines, including those since the last vertical sync
================
*/
unsigned long GetHSyncTimer(void)
{
    return HSyncTimer + *T0_COUNT;
}

/*
================
SetPollFunction

Registers Fn in the first free slot for calls on each vertical sync. The game exits if all five slots are in use.
================
*/
void SetPollFunction(void (*Fn)())
{
    int i;

    for (i = 0; i < 5; i++) {
        if (!PollFunction[i]) {
            break;
        }
    }
    if (i >= 5) {
        printf("Too many poll functions!\n");
        exit(0);
    }

    PollFunctionsValid = 0;
    EmptyFunction();
    PollFunction[i] = Fn;
    EmptyFunction();
    PollFunctionsValid = 1;
}

/*
================
ClearPollFunction

Removes the first entry for Fn from the poll list. Prints a warning if Fn is missing.
================
*/
void ClearPollFunction(void (*Fn)())
{
    int i;

    for (i = 0; i < 5; i++) {
        if (PollFunction[i] == Fn) {
            break;
        }
    }
    if (i >= 5) {
        printf("Can't clear poll function!\n");
    } else {
        PollFunctionsValid = 0;
        EmptyFunction();
        PollFunction[i] = NULL;
        EmptyFunction();
        PollFunctionsValid = 1;
    }
}

/*
================
ClearPollFunctions

Removes all poll functions while the counters keep running
================
*/
void ClearPollFunctions(void)
{
    int i;

    PollFunctionsValid = 0;
    EmptyFunction();

    for (i = 4; i >= 0; i--) {
        PollFunction[i] = NULL;
    }

    EmptyFunction();
    PollFunctionsValid = 1;
}

/*
================
InitInterruptCounter

Clears the poll list and sets up the vertical sync callback and scan line timer. The accumulated counts carry over.
================
*/
void InitInterruptCounter(void)
{
    ClearPollFunctions();

    OldFn = sceGsSyncVCallback(InterruptPollFunction);

    *T0_MODE = 0x183;
    *T0_COUNT = 0;
}

/*
================
UninitInterruptCounter

Clears the poll list and restores the previous vertical sync callback
================
*/
void UninitInterruptCounter(void)
{
    ClearPollFunctions();
    sceGsSyncVCallback(OldFn);
}
