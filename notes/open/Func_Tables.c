// Func_Tables (menus/m_mn10.c, 28 bytes): 8 of 7 instructions differ, by the registers and by where the result is loaded
//
// OPEN: The original has 9 in a1 and the address of MenuOption in a2, as if a0, HS_Ptr, were still needed, and loads the result, 6, in front of the
// store to MenuOption. Twelve forms were tried: tests of HS_Ptr, of its members, of ComeFromJob and of GettingMouseClickSeq with the same statement
// in both arms or with nothing under them, a switch with a default only, and dead assignments. None changes the registers. Func_Done has the same
// first line and matches.
/*
================
Func_Tables

To the tables
================
*/
static short Func_Tables(HOTSPOT_ITEM *HS_Ptr)
{
    GettingMouseClickSeq = 0;
    MenuOption = MENU_M_MN11;
    return MENU_EXIT;
}
