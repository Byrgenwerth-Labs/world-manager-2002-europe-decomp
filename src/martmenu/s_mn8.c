// s_mn8.c -- the order of the takers in a penalty shootout

#include "common.h"

static short Func_Number(PM_HotspotInfoT *HSInfo);
static short Func_Done(PM_HotspotInfoT *HSInfo);
static short Func_HSText(PM_HotspotInfoT *HSInfo);
static long ReturnPlayerType(long type);
static int SqueezingSpongesOverPolicemensHeads(short *A, short *B);

static EnterGameInfoT *GameInfo;
static short PlayersOnScreen[10];
static short DaisyLeopardsRaucousBaskets;

/*
================
Func_Number

Picks a player on the shootout list to swap, or swaps the order of the previously picked player and this one in PenaltyShootoutOrder[]
================
*/
static short Func_Number(PM_HotspotInfoT *HSInfo)
{
    int Pos1;    // our name
    int Pos2;    // our name

    if (HSInfo->Status != PMHS_RELEASE || PlayersOnScreen[HSInfo->ID] < 0) {
        return PMR_NOEXIT;
    }

    if (DaisyLeopardsRaucousBaskets >= 0) {
        for (Pos1 = 0; PenaltyShootoutOrder[FootballTeam][Pos1] != PlayersOnScreen[DaisyLeopardsRaucousBaskets]; Pos1++) {
        }
        for (Pos2 = 0; PenaltyShootoutOrder[FootballTeam][Pos2] != PlayersOnScreen[HSInfo->ID]; Pos2++) {
        }

        PenaltyShootoutOrder[FootballTeam][Pos1] = PlayersOnScreen[HSInfo->ID];
        PenaltyShootoutOrder[FootballTeam][Pos2] = PlayersOnScreen[DaisyLeopardsRaucousBaskets];
        DaisyLeopardsRaucousBaskets = -1;
    } else {
        DaisyLeopardsRaucousBaskets = HSInfo->ID;
    }

    return PMR_REDRAW;
}

/*
================
Func_Done

Leaves the shootout menu when the button is released
================
*/
static short Func_Done(PM_HotspotInfoT *HSInfo)
{
    return HSInfo->Status != PMHS_RELEASE ? PMR_NOEXIT : PMR_EXIT;
}

/*
================
Func_HSText

Shows the full name of the highlighted ability column (shooting, composure or deadball) at the top of the screen while the pointer is over it,
and clears it when the pointer leaves
================
*/
static short Func_HSText(PM_HotspotInfoT *HSInfo)
{
    static short Headings[] = { 45, 55, 48 };

    if (HSInfo->Status == PMHS_LEAVE) {
        Var1[0] = -1;
        return PMR_REDRAW;
    }

    if (HSInfo->Status == PMHS_ENTER) {
        Var1[0] = Headings[HSInfo->ID];
        return PMR_REDRAW;
    }

    return PMR_NOEXIT;
}

PM_MenuItemT MenuS_MN8[] = {
    { PMI_BACKGROUND, PMD_SPTR, PMA_STATIC, 0, 0, 0, 0, Var26, NULL },
    { PMI_TITLE, PMD_TEXT_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 1511, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 150, 95, 340, 260, (void *) -1, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 316, 99, 30, 20, (void *) 479, Func_HSText },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 352, 103, 30, 20, (void *) 489, Func_HSText },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 388, 103, 30, 20, (void *) 482, Func_HSText },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 444, 103, 30, 20, (void *) 69, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 320, 60, 40, 20, Var1, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, Var4, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var13, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 125, 322, 22, Var2, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { 8, PMD_NONE, 15, 160, 125, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 129, 30, 20, Var18, Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 129, 110, 20, PCVar1, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var8, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 129, 30, 20, Var5, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var9, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 129, 30, 20, Var6, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var10, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 129, 30, 20, Var7, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 129, 20, 30, Var3, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[1], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 147, 322, 22, &Var2[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { 8, PMD_NONE, 15, 160, 147, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 151, 30, 20, &Var18[1], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 151, 110, 20, &PCVar1[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 151, 30, 20, &Var5[1], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 151, 30, 20, &Var6[1], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 151, 30, 20, &Var7[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 151, 20, 30, &Var3[1], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[2], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 169, 322, 22, &Var2[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { 8, PMD_NONE, 15, 160, 169, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 173, 30, 20, &Var18[2], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 173, 110, 20, &PCVar1[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 173, 30, 20, &Var5[2], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 173, 30, 20, &Var6[2], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 173, 30, 20, &Var7[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 173, 20, 30, &Var3[2], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[3], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 191, 322, 22, &Var2[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { 8, PMD_NONE, 15, 160, 191, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 195, 30, 20, &Var18[3], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 195, 110, 20, &PCVar1[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 195, 30, 20, &Var5[3], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 195, 30, 20, &Var6[3], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 195, 30, 20, &Var7[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 195, 20, 30, &Var3[3], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[4], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 213, 322, 22, &Var2[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { 8, PMD_NONE, 15, 160, 213, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 217, 30, 20, &Var18[4], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 217, 110, 20, &PCVar1[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 217, 30, 20, &Var5[4], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 217, 30, 20, &Var6[4], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 217, 30, 20, &Var7[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 217, 20, 30, &Var3[4], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[5], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 235, 322, 22, &Var2[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { 8, PMD_NONE, 15, 160, 235, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 239, 30, 20, &Var18[5], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 239, 110, 20, &PCVar1[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 239, 30, 20, &Var5[5], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 239, 30, 20, &Var6[5], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 239, 30, 20, &Var7[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 239, 20, 30, &Var3[5], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[6], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 257, 322, 22, &Var2[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { 8, PMD_NONE, 15, 160, 257, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 261, 30, 20, &Var18[6], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 261, 110, 20, &PCVar1[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 261, 30, 20, &Var5[6], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 261, 30, 20, &Var6[6], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 261, 30, 20, &Var7[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 261, 20, 30, &Var3[6], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[7], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 279, 322, 22, &Var2[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { 8, PMD_NONE, 15, 160, 279, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 283, 30, 20, &Var18[7], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 283, 110, 20, &PCVar1[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 283, 30, 20, &Var5[7], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 283, 30, 20, &Var6[7], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 283, 30, 20, &Var7[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 283, 20, 30, &Var3[7], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[8], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 301, 322, 22, &Var2[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { 8, PMD_NONE, 15, 160, 301, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 305, 30, 20, &Var18[8], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 305, 110, 20, &PCVar1[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 305, 30, 20, &Var5[8], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 305, 30, 20, &Var6[8], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 305, 30, 20, &Var7[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 305, 20, 30, &Var3[8], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var4[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[9], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 160, 323, 322, 22, &Var2[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { 8, PMD_NONE, 15, 160, 323, 322, 22, NULL, Func_Number },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 444, 327, 30, 20, &Var18[9], Func_Number },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 194, 327, 110, 20, &PCVar1[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var8[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 316, 327, 30, 20, &Var5[9], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 327, 30, 20, &Var6[9], NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var10[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 388, 327, 30, 20, &Var7[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 164, 327, 20, 30, &Var3[9], NULL },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 64, 440, 512, 20, (void *) 75, Func_Done },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
ReturnPlayerType

The kind of player for a position: goalkeeper, defence, midfield or forward; -1 above 13
================
*/
static long ReturnPlayerType(long type)
{
    if (type == 0) {
        return PTYPE_KPR;
    }
    if (type < 5) {
        return PTYPE_DEF;
    }
    if (type < 10) {
        return PTYPE_MID;
    }
    if (type < 13) {
        return PTYPE_FWD;
    }
    if (type == 13) {
        return PTYPE_MID;
    }
    return -1;
}

/*
================
SqueezingSpongesOverPolicemensHeads

For qsort: the player with the higher sum of shooting, composure and deadball comes first, empty places (-1) come last
================
*/
static int SqueezingSpongesOverPolicemensHeads(short *A, short *B)
{
    short ScreenPosA;
    int ScreenPosB;    // our name

    if (*A == -1) {
        return 1;
    }
    if (*B == -1) {
        return -1;
    }

    for (ScreenPosA = 0; PlayersOnScreen[ScreenPosA] != *A; ScreenPosA++) {
    }
    for (ScreenPosB = 0; PlayersOnScreen[ScreenPosB] != *B; ScreenPosB++) {
    }

    return (Var5[ScreenPosB] + Var6[ScreenPosB] + Var7[ScreenPosB]) - (Var5[ScreenPosA] + Var6[ScreenPosA] + Var7[ScreenPosA]);
}

/*
================
IGShootoutMenu

Works out the order in which FootballTeam's players on the pitch take their penalties, without the goalkeeper: the best sum of shooting, composure and
deadball first. It also fills the tables of the screen, with the abilities in green, light green, white, pink and red, but the menu itself never opens.
================
*/
void IGShootoutMenu(void)
{
    short Position;
    short OnScreen;
    short Player;
    short i;

    GameInfo = GetEnterInfo();

    Var26[0] = GameInfo->LookOptions.StadiumInfo.TimeOfDay + 8;

    OnScreen = 0;

    for (i = 0; i < 11; i++) {
        Var4[i] = PM_BTN_BLACK50PANEL;
    }

    for (Position = 1; Position < 11; Position++) {
        Player = Football_GetPlayerInPosition(FootballTeam, Position);
        if (Football_IsPlayerOnPitch(FootballTeam, Player)) {
            PlayersOnScreen[OnScreen] = Player + FootballTeam * 16;
            Var2[OnScreen] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[Player].PlayerType;

            Var5[OnScreen] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[Player].Stats.Real_Shooting;
            if (Var5[OnScreen] > 90) {
                Var8[OnScreen] = 6;
            } else if (Var5[OnScreen] > 75) {
                Var8[OnScreen] = 10;
            } else if (Var5[OnScreen] > 30) {
                Var8[OnScreen] = 0;
            } else if (Var5[OnScreen] > 15) {
                Var8[OnScreen] = 9;
            } else {
                Var8[OnScreen] = 4;
            }

            Var6[OnScreen] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[Player].Stats.Real_Composure;
            if (Var6[OnScreen] > 90) {
                Var9[OnScreen] = 6;
            } else if (Var6[OnScreen] > 75) {
                Var9[OnScreen] = 10;
            } else if (Var6[OnScreen] > 30) {
                Var9[OnScreen] = 0;
            } else if (Var6[OnScreen] > 15) {
                Var9[OnScreen] = 9;
            } else {
                Var9[OnScreen] = 4;
            }

            Var7[OnScreen] = GameInfo->TeamInfo[FootballTeam].PlayerInfo[Player].Stats.Real_Deadball;
            if (Var7[OnScreen] > 90) {
                Var10[OnScreen] = 6;
            } else if (Var7[OnScreen] > 75) {
                Var10[OnScreen] = 10;
            } else if (Var7[OnScreen] > 30) {
                Var10[OnScreen] = 0;
            } else if (Var7[OnScreen] > 15) {
                Var10[OnScreen] = 9;
            } else {
                Var10[OnScreen] = 4;
            }

            Var3[OnScreen] = PMW_GetShirtNo(GameInfo->TeamInfo[FootballTeam].PlayerInfo[Player].Stats.RealNo);
            Var4[OnScreen] = PM_BTN_NONE;
            OnScreen++;
        }
    }

    for (; OnScreen < 10; OnScreen++) {
        PlayersOnScreen[OnScreen] = -1;
        Var2[OnScreen] = 0;
        PCVar1[OnScreen] = "";
        Var5[OnScreen] = -32768;
        Var6[OnScreen] = -32768;
        Var7[OnScreen] = -32768;
        Var18[OnScreen] = -32768;
        Var3[OnScreen] = -32768;
        Var8[OnScreen] = 0;
        Var9[OnScreen] = 0;
        Var10[OnScreen] = 0;
    }

    for (OnScreen = 0; OnScreen < 10; OnScreen++) {
        PenaltyShootoutOrder[FootballTeam][OnScreen] = PlayersOnScreen[OnScreen];
    }

    qsort(PenaltyShootoutOrder[FootballTeam], 10, sizeof(short),
            (int (*)(const void *, const void *)) SqueezingSpongesOverPolicemensHeads);

    PM_SetPointerPosition(320, 450);
}
