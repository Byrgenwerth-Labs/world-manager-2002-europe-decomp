// m_mn10.c -- the matches of a national team in this season, with their results

#include "common.h"

static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tables(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr);

static char GettingMouseClickSeq = 0;
static MENU_ITEM NoButton[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static MENU_ITEM YesButton[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 1207, Func_Tables },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static short ScrollBase;
short TheFixtureList[3450];
static short AmountOfFixtures;

static MENU_ITEM Menu_Tab1[];

/*
================
Init_M_MN10

The matches of a national team in this season, 18 at a time: date, home, away or neutral, the opponent, the result and the competition. The list
begins ten lines before the next match.
================
*/
void Init_M_MN10(void)
{
    static char FixDateString[18][15];
    static char CompString[18][200];
    short i;
    short Slot;
    short FixWkDay;
    short FixDay;
    short FixMonth;
    short YearShit;
    short FirstFixtureNotPlayedInList;
    short AmountOfFixturesPlayed;

    if (PMW_GetNation(ViewSquad) != Base) {
        ViewSquad = PMW_FindHumanTeam();
    }

    if (IsItNewMenu()) {
        if (ComeFromJob == TRUE) {
            TablePtr1 = NoButton;
            Auto_SetUp_Menus(6);
        } else {
            TablePtr1 = YesButton;
            Auto_SetUp_Menus(3);
        }

        for (i = 0; i < 3450; i++) {
            TheFixtureList[i] = -1;
        }

        AmountOfFixtures = 0;
        AmountOfFixturesPlayed = 0;
        FirstFixtureNotPlayedInList = -1;
        ScrollBase = 0;

        Var1[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        if (PMW_GetNation(ViewSquad) != PMW_GetNationBase()) {
            Var1[1] = 291;
            TablePtr1 = NoButton;
        } else {
            Var1[1] = 100;
        }

        for (Slot = 0; Slot < 3450; Slot++) {
            if (PMW_GetHomeTeam(Slot) == ViewSquad || PMW_GetAwayTeam(Slot) == ViewSquad) {
                if (PMW_GetFixtureDate(Slot) == 1023) {
                    break;
                }

                if (PMW_GetCompetition(Slot) == FIXTURE_FRIENDLY || PMW_GetCompetition(Slot) == FIXTURE_QUALIFIER ||
                        PMW_GetCompetition(Slot) == FIXTURE_WORLDCUP_GROUP) {
                    TheFixtureList[AmountOfFixtures] = Slot;
                    AmountOfFixtures++;
                    if (PMW_GetFixtureDate(Slot) < PMW_GetDayNo()) {
                        AmountOfFixturesPlayed++;
                    } else if (FirstFixtureNotPlayedInList == -1) {
                        FirstFixtureNotPlayedInList = AmountOfFixtures;
                    }
                }
            }
        }

        if (AmountOfFixturesPlayed >= 10 && FirstFixtureNotPlayedInList > 0) {
            ScrollBase = FirstFixtureNotPlayedInList - 10;
            if (ScrollBase + 18 > AmountOfFixtures) {
                ScrollBase = AmountOfFixtures - 18;
            }
        } else {
            ScrollBase = 0;
        }

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp1);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown1);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 32; i++) {
        PCVar1[i] = "";
        PCVar2[i] = "";
        Var2[i] = -1;
        Var3[i] = -1;
        Var4[i] = -32768;
        Var5[i] = -32768;
        Var6[i] = -1;
    }

    for (i = 0; i < 18; i++) {
        if (TheFixtureList[i + ScrollBase] != -1) {
            JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetFixtureDate(TheFixtureList[i + ScrollBase]), &FixWkDay, &FixDay, &FixMonth, &YearShit);
            sprintf(FixDateString[i], "%s %02d/%02d", GetTextAddr(FixWkDay + 127), FixDay, FixMonth + 1);
            PCVar1[i] = FixDateString[i];

            if (PMW_GetVenue(TheFixtureList[i + ScrollBase]) != 0) {
                Var3[i] = 1498;
            } else if (PMW_GetHomeTeam(TheFixtureList[i + ScrollBase]) == ViewSquad) {
                Var3[i] = 102;
            } else {
                Var3[i] = 103;
            }

            if (PMW_GetHomeTeam(TheFixtureList[i + ScrollBase]) == ViewSquad) {
                Var2[i] = PMW_GetAwayTeam(TheFixtureList[i + ScrollBase]);
                if (PMW_GetFixtureDate(TheFixtureList[i + ScrollBase]) < PMW_GetDayNo()) {
                    Var4[i] = PMW_GetHomeScore(TheFixtureList[i + ScrollBase]);
                    Var6[i] = 125;
                    Var5[i] = PMW_GetAwayScore(TheFixtureList[i + ScrollBase]);
                } else {
                    Var4[i] = -32768;
                    Var6[i] = 152;
                    Var5[i] = -32768;
                }
            } else {
                Var2[i] = PMW_GetHomeTeam(TheFixtureList[i + ScrollBase]);
                if (PMW_GetFixtureDate(TheFixtureList[i + ScrollBase]) < PMW_GetDayNo()) {
                    Var4[i] = PMW_GetAwayScore(TheFixtureList[i + ScrollBase]);
                    Var6[i] = 125;
                    Var5[i] = PMW_GetHomeScore(TheFixtureList[i + ScrollBase]);
                } else {
                    Var4[i] = -32768;
                    Var6[i] = 152;
                    Var5[i] = -32768;
                }
            }

            if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_FRIENDLY) {
                sprintf(CompString[i], "%s", GetTextAddr(169));
            } else if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_QUALIFIER) {
                sprintf(CompString[i], "%s %s %d", GetTextAddr(811), GetTextAddr(813), PMW_GetDivision(ViewSquad) + 1);
            } else if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_WORLDCUP_GROUP) {
                sprintf(CompString[i], "%s", GetTextAddr(812));
            } else if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_PICK_SQUAD) {
                sprintf(CompString[i], "%s", GetTextAddr(834));
            } else if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_PICK_FINALS_SQUAD) {
                sprintf(CompString[i], "%s", GetTextAddr(834));
            } else if (PMW_GetCompetition(TheFixtureList[i + ScrollBase]) == FIXTURE_TRAINING) {
                sprintf(CompString[i], "%s", GetTextAddr(461));
            } else {
                sprintf(CompString[i], "%s", GetTextAddr(-1));
            }
            PCVar2[i] = CompString[i];
        }
    }
}

/*
================
Func_ScrollUp1

Scrolls up by 17 lines
================
*/
static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr)
{
    GettingMouseClickSeq = 0;
    ScrollBase -= 17;
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown1

Scrolls down by 17 lines, but not past the last one
================
*/
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr)
{
    GettingMouseClickSeq = 0;
    ScrollBase += 17;
    if (AmountOfFixtures < ScrollBase + 18) {
        ScrollBase = AmountOfFixtures - 18;
    }
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Back to the national team when the screen was opened from an offered job, otherwise to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    GettingMouseClickSeq = 0;
    if (ComeFromJob == 1) {
        MenuOption = MENU_W_MN1;
    } else {
        MenuOption = MENU_A_MN1;
    }
    return MENU_EXIT;
}

/*
================
Func_ViewSquad

Shows the opponent of the match on this line
================
*/
static short Func_ViewSquad(HOTSPOT_ITEM *HS_Ptr)
{
    if (ComeFromJob != TRUE) {
        if (TheFixtureList[HS_Ptr->HS_TabRowNum + ScrollBase] != -1) {
            TempViewSquad = ViewSquad;
            if (PMW_GetAwayTeam(TheFixtureList[HS_Ptr->HS_TabRowNum + ScrollBase]) == ViewSquad) {
                ViewSquad = PMW_GetHomeTeam(TheFixtureList[HS_Ptr->HS_TabRowNum + ScrollBase]);
            } else {
                ViewSquad = PMW_GetAwayTeam(TheFixtureList[HS_Ptr->HS_TabRowNum + ScrollBase]);
            }
            MenuOption = 2;    // DoMainMenu() makes MENU_M_MN7 of it
            MenuCameFrom = MENU_M_MN10;
            SquadMenu_CameFrom = MENU_M_MN10;
            return MENU_EXIT;
        }
    }
    return MENU_NOEXIT;
}

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 576, 20 } }, TableShadedBarSpecial, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 160, 0, 172, 20 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 160, 0, 172, 20 } }, (void *) -1, Func_ViewSquad },
    { M_TEXT_PTR_CPTR, { { 6, 2, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_TEXT_SPTR, { { 89, 2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_NUMBER_SPTR, { { 120, 2, ALIGN_TOPRIGHT, 2 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 130, 2, ALIGN_TOP, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 140, 2, ALIGN_TOPLEFT, 2 } }, Var5, NULL },
    { M_TEXT_PTR_CPTR, { { 337, 2, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN10[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN10, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, Var1, NULL },
    { M_TEXT_SPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, &Var1[1], NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 32, 70, 576, 360 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE, { { 32, 70, 18, 20 } }, Menu_Tab1, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp1 },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown1 },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
