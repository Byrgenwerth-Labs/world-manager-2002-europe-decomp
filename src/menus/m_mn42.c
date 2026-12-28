// m_mn42.c -- the records of the leagues and cups

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);

char String[10][200];
static char Teams[8][20];

/*
================
Init_M_MN42

Sets up the list of records: the highest transfer, the highest win, the largest crowd and the most goals of a player in a season, each with a line for
what it is and one for who and when. The game keeps none of these records any more, so the last three have no second line.
================
*/
void Init_M_MN42(void)
{
    short i;
    short Temp1;
    short Temp2;
    short Temp3;
    short Temp4;
    long Price;

    if (IsItNewMenu()) {
        for (i = 0; i < 21; i++) {
            Var2[i] = -1;
            PCVar1[i] = "";
        }

        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    Var2[0] = 556;
    Price = PMW_GetRecordTransferInfo(&Temp3, &Temp2, &Temp1, &Temp4);
    // BUG: the price is always 0 and the four values are never set, so the line shows a transfer that never was
    if (Price != 0x80000000) {
        sprintf(Teams[0], "%s", GetTextAddr(Temp1));
        sprintf(String[0], "%s   %s %s %s   %s   %d", PMW_GetSurnameStr(Temp3), Teams[0], GetTextAddr(596), GetTextAddr(Temp2),
                Number2Str(Price * 100), PMW_GetYearFromThis(Temp4));
        PCVar1[1] = String[0];
    } else {
        PCVar1[1] = "";
    }

    Var2[2] = 558;
    Temp1 = PMW_GetRecordWinClub(&Temp2, &Temp3);
    if (PMW_GetRecordWinGoalsFor(Temp1) > PMW_GetRecordWinGoalsAgainst(Temp1)) {
        sprintf(Teams[0], "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Temp1))));
        sprintf(String[1], "%d-%d %s %s %s %d", PMW_GetRecordWinGoalsFor(Temp1), PMW_GetRecordWinGoalsAgainst(Temp1), Teams[0], GetTextAddr(152),
                GetTextAddr(Temp2), PMW_GetYearFromThis(Temp3));
        PCVar1[3] = String[1];
    } else {
        PCVar1[3] = "";
    }

    Var2[4] = 555;
    Temp1 = PMW_GetRecordCrowdClub(&Temp2, &Temp3);
    if (PMW_GetRecordCrowd(Temp1) > 0) {
        sprintf(Teams[0], "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Temp1))));
        sprintf(String[2], "%d %s %s %s %d", PMW_GetRecordCrowd(Temp1), Teams[0], GetTextAddr(152), GetTextAddr(Temp3), PMW_GetYearFromThis(Temp2));
        PCVar1[5] = String[2];
    } else {
        PCVar1[5] = "";
    }

    Var2[6] = 560;
    Temp1 = PMW_GetRecordGoalsScoredInSeason(&Temp2, &Temp3);
    if (PMW_GetRecordGoals(Temp1) > 0) {
        sprintf(String[6], "%d %s %s %d", PMW_GetRecordGoals(Temp1), PMW_GetSurnameStr(Temp3), GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(Temp1))),
                PMW_GetYearFromThis(Temp2));
        PCVar1[7] = String[6];
    } else {
        PCVar1[7] = "";
    }
}

/*
================
Func_Done
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN41;
    return MENU_EXIT;
}

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 520, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_SPTR, { { 20, 2, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 40, 2, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN42[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN42, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_ICON_IMM, { { 76, 112, ALIGN_LEFT, 0 } }, (void *) I_TINYPRE, NULL },
    { M_ICON_IMM, { { 564, 112, ALIGN_RIGHT, 0 } }, (void *) I_TINYLOW, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1469, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 60, 200, 8, 20 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 60, 200, 520, 160 } }, Draw_OutlineSpecial, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
