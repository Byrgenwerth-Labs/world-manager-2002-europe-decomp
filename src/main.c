// main.c -- where the program starts

#include "common.h"

short Language;
short Main_Lang;

/*
================
main
================
*/
int main(void)
{
    FirstInitMachine();
    Main_Lang = NATION_ENGLAND;
    Language = 0;
    InitText();
    EXMenuEntry();
    printf("Goodbye from Player Manager 2001\n");
    return 0;
}
