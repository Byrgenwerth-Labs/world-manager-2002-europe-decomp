// dgraph.c -- the page with two diagrams about the players of a match: two bars for each player on the left, two more on the right

#include "common.h"

static void Draw3DBar_MN8(short x, short y, short w, short h, short r, short g, short b, short r2, short g2, short b2, short LastBar);
static void DrawTheBars(short xstart, short Data1, short Data2, short Step, short MaxValueForBar);
static void DrawTheBars2(short xstart, short Data1, short Data2, short Step, short MaxValueForBar);
static void Draw_Legend(short x, short y, short w, short h, short tabrows);
static void Draw_TheAxis(short x, short y, short w, short h, short tabrows);
static void Draw_TheBars1(short x, short y, short w, short h, short tabrows);
static void Draw_TheAxisBackDrop(short x, short y, short w, short h, short tabrows);
static void Draw_TheBars2(short x, short y, short w, short h, short tabrows);

short TempData1[14];
short TempData2[14];
short PerfData1[14];
short PerfData2[14];
short MaxValueForBar1;
short MaxValueForBar2;
short AmountInMN8Graph;

static MENU_ITEM Menu_Tab1[];

/*
================
Draw_Legend

The explanations below the diagrams: a red and an ochre field for each, with the texts of Var1[0] to Var1[3]
================
*/
static void Draw_Legend(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);

    DoColour(2, 0x0000CC);
    DoFill(200, 410, 14, 14);
    DoColour(2, 0x2D9BB7);
    DoFill(200, 424, 14, 14);
    DoText(220, 410, Var1[0], ALIGN_TOPLEFT);
    DoText(220, 424, Var1[1], ALIGN_TOPLEFT);

    DoColour(2, 0x0000CC);
    DoFill(411, 410, 14, 14);
    DoColour(2, 0x2D9BB7);
    DoFill(411, 424, 14, 14);
    DoText(431, 410, Var1[2], ALIGN_TOPLEFT);
    DoText(431, 424, Var1[3], ALIGN_TOPLEFT);

    DoColour(2, 0);
    DoBox(200, 410, 14, 14);
    DoBox(200, 424, 14, 14);
    DoBox(411, 410, 14, 14);
    DoBox(411, 424, 14, 14);
}

/*
================
Draw_TheAxis

The axes of both diagrams, with a mark and a number for every 5 on the left and for every 20 on the right
================
*/
static void Draw_TheAxis(short x, short y, short w, short h, short tabrows)
{
    short i;

    DoColour(2, 0xCCCCCC);

    DoLine(200, AmountInMN8Graph * 20 + 109, 189, 0);
    DoLine(200, 109, 0, AmountInMN8Graph * 20);
    for (i = 0; i < MaxValueForBar1 + 1; i++) {
        if (i % 5 == 0) {
            DoLine(i * 189 / MaxValueForBar1 + 200, AmountInMN8Graph * 20 + 109, 0, 4);
            DoNumber(i * 189 / MaxValueForBar1 + 200, AmountInMN8Graph * 20 + 113, i, ALIGN_TOP);
        }
    }

    DoLine(411, AmountInMN8Graph * 20 + 109, 189, 0);
    DoLine(411, 109, 0, AmountInMN8Graph * 20);
    for (i = 0; i < MaxValueForBar2 + 1; i++) {
        if (i % 20 == 0) {
            DoLine(i * 189 / MaxValueForBar2 + 411, AmountInMN8Graph * 20 + 109, 0, 4);
            DoNumber(i * 189 / MaxValueForBar2 + 411, AmountInMN8Graph * 20 + 113, i, ALIGN_TOP);
        }
    }
}

/*
================
Draw3DBar_MN8

A bar that looks like a box: its front goes from the first colour at the top to the second one at the bottom. With LastBar it has no right side.
================
*/
static void Draw3DBar_MN8(short x, short y, short w, short h, short r, short g, short b, short r2, short g2, short b2, short LastBar)
{
    DoShadedPoly(x, y, x + w, y, x, y + h, x + w, y + h, r, g, b, r, g, b, r2, g2, b2, r2, g2, b2);
    DoShadedPoly(x + 8, y - 8, x + w + 8, y - 8, x, y, x + w, y, r2, g2, b2, r2, g2, b2, r, g, b, r, g, b);
    if (!LastBar) {
        DoShadedPoly(x + w, y, x + w + 8, y - 8, x + w, y + h, x + w + 8, y - 8 + h, r, g, b, r2, g2, b2, r2, g2, b2, r2, g2, b2);
    }

    DoColour(2, 0);
    DoBox(x, y, w, h);
    if (!LastBar) {
        DoLine(x + 8, y - 8, -8, 8);
        DoLine(x + 8, y - 8, w, 0);
        DoLine(x + w + 8, y - 8, -8, 8);
        DoLine(x + w + 8, y - 8, 0, h - 1);
        DoLine(x + w - 1, y + h - 1, 8, -8);
    } else {
        DoLine(x + w, y, 8, -8);
    }
}

/*
================
DrawTheBars

The two bars of player number Step, one on top of the other
================
*/
static void DrawTheBars(short xstart, short Data1, short Data2, short Step, short MaxValueForBar)
{
    short b;

    Draw3DBar_MN8(xstart, Step * 20 + 109, Data1 * 189 / MaxValueForBar, 20, 204, 0, 0, 104, 0, 0, FALSE);
    b = 45;
    Draw3DBar_MN8(xstart, Step * 20 + 109, Data2 * 189 / MaxValueForBar, 20, 183, 155, b, 83, 55, 45, TRUE);
}

/*
================
DrawTheBars2

The two bars of player number Step, one below the other
================
*/
static void DrawTheBars2(short xstart, short Data1, short Data2, short Step, short MaxValueForBar)
{
    short b;

    b = 45;
    Draw3DBar_MN8(xstart, Step * 20 + 119, Data2 * 189 / MaxValueForBar, 10, 183, 155, b, 83, 55, 45, FALSE);
    Draw3DBar_MN8(xstart, Step * 20 + 109, Data1 * 189 / MaxValueForBar, 10, 204, 0, 0, 104, 0, 0, FALSE);
}

/*
================
Draw_TheBars1

The bars of the diagram on the left, from the last player up
================
*/
static void Draw_TheBars1(short x, short y, short w, short h, short tabrows)
{
    short i;

    for (i = AmountInMN8Graph - 1; i >= 0; i--) {
        DrawTheBars(200, TempData1[i], TempData2[i], i, MaxValueForBar1);
    }
}

/*
================
Draw_TheAxisBackDrop

What stands behind the bars of both diagrams: a grey wall with a line for every 5 on the left and for every 20 on the right
================
*/
static void Draw_TheAxisBackDrop(short x, short y, short w, short h, short tabrows)
{
    short i;

    DoColour(2, 0x4C4C4C);
    DoTransFill(202, 101, 197, AmountInMN8Graph * 20 + 8, 50);

    DoColour(2, 0x191919);
    DoLine(200, AmountInMN8Graph * 20 + 109, 8, -8);
    DoLine(208, AmountInMN8Graph * 20 + 101, 189, 0);
    DoLine(208, 101, 0, AmountInMN8Graph * 20);
    DoLine(389, AmountInMN8Graph * 20 + 109, 8, -8);
    DoLine(397, AmountInMN8Graph * 20 + 101, 0, -(AmountInMN8Graph * 20));
    for (i = 0; i < MaxValueForBar1 + 1; i++) {
        if (i % 5 == 0) {
            DoLine(i * 189 / MaxValueForBar1 + 200, AmountInMN8Graph * 20 + 109, 8, -8);
            DoLine(i * 189 / MaxValueForBar1 + 208, AmountInMN8Graph * 20 + 101, 0, -(AmountInMN8Graph * 20));
        }
    }

    DoColour(2, 0x4C4C4C);
    DoTransFill(413, 101, 197, AmountInMN8Graph * 20 + 8, 50);

    DoColour(2, 0x191919);
    DoLine(411, AmountInMN8Graph * 20 + 109, 8, -8);
    DoLine(419, AmountInMN8Graph * 20 + 101, 189, 0);
    DoLine(419, 101, 0, AmountInMN8Graph * 20);
    DoLine(600, AmountInMN8Graph * 20 + 109, 8, -8);
    DoLine(608, AmountInMN8Graph * 20 + 101, 0, -(AmountInMN8Graph * 20));
    for (i = 0; i < MaxValueForBar2 + 1; i++) {
        if (i % 20 == 0) {
            DoLine(i * 189 / MaxValueForBar2 + 411, AmountInMN8Graph * 20 + 109, 8, -8);
            DoLine(i * 189 / MaxValueForBar2 + 419, AmountInMN8Graph * 20 + 101, 0, -(AmountInMN8Graph * 20));
        }
    }
}

/*
================
Draw_TheBars2

The bars of the diagram on the right, from the last player up
================
*/
static void Draw_TheBars2(short x, short y, short w, short h, short tabrows)
{
    short i;

    for (i = AmountInMN8Graph - 1; i >= 0; i--) {
        DrawTheBars2(411, PerfData1[i], PerfData2[i], i, MaxValueForBar2);
    }
}

static MENU_ITEM Menu_Tab1[] = {
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_NUMBER_SPTR, { { 10, 4, ALIGN_TOP, 2 } }, Var3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_PERF_DRAW[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheAxisBackDrop, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheBars1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheBars2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheAxis, NULL },
    { M_TABLE, { { 32, 109, 0, 20 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Legend, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
