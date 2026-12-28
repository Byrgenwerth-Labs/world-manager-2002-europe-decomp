// debug.c -- debug messages and the wait on a fatal error

#include "common.h"

/*
================
printf

Does nothing: the messages of the whole game end here
================
*/
void printf(char *Format, ...)
{
}

static volatile short ExitExitPrintf = 0;    // volatile: ExitPrintf() waits until it changes. guess: somebody sets it in the debugger

/*
================
ExitPrintf

The game's end after an error: prints the message, with up to seven values, and waits for ExitExitPrintf, which nothing sets
================
*/
void ExitPrintf(char *Format, ...)
{
    int hack_arg_list[7];
    va_list Args;    // our name

    printf("----------------\n");

    va_start(Args, Format);
    hack_arg_list[0] = va_arg(Args, int);
    hack_arg_list[1] = va_arg(Args, int);
    hack_arg_list[2] = va_arg(Args, int);
    hack_arg_list[3] = va_arg(Args, int);
    hack_arg_list[4] = va_arg(Args, int);
    hack_arg_list[5] = va_arg(Args, int);
    hack_arg_list[6] = va_arg(Args, int);
    va_end(Args);

    printf(Format, hack_arg_list[0], hack_arg_list[1], hack_arg_list[2], hack_arg_list[3],
            hack_arg_list[4], hack_arg_list[5], hack_arg_list[6]);
    printf("----------------\n");
    printf("\n");

    while (!ExitExitPrintf) {
    }

    printf("\n");
}

/*
================
EmptyFunction

Does nothing. The poll functions are changed between two calls of it. guess: the call keeps the compiler from moving the statements around it
================
*/
void EmptyFunction(void)
{
}
