// Draw_TheCoverage (menus/m_mn31.c, 52 bytes): 1 of 13 instructions differs
//
// OPEN: the original has a nop in front of the function's end (16E84C) that the compiler puts only in front of a loop. So a loop that never runs
// stood behind DoColour(), somewhere in the lines 1433 to 1484, and Places[] belonged to it. What it did can't be seen: `for (i = 0; i < Count; i++)`
// with a Count that is always 0, `while (FALSE)` and `do { } while (FALSE)` match, empty or with a call in them. An empty loop over 270 places
// doesn't (7 of 20 instructions differ).
/*
================
Draw_TheCoverage

Once drew where a player had been; all that is left is the colour for it
================
*/
void Draw_TheCoverage(short x, short y, short w, short h, short tabrows)
{
    short Places[270][2];    // unused in the original as well

    if (WhatAmIViewing == 7) {
        DoColour(2, 0xE50000);
    }
}
