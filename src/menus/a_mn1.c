// a_mn1.c -- the main menu: the diary with the next matches, and the way to all that a manager does

#include "common.h"

static short Func_TeamFixtures(HOTSPOT_ITEM *HS_Ptr);
static short Func_Friendlies(HOTSPOT_ITEM *HS_Ptr);
inline short Func_Squad(HOTSPOT_ITEM *HS_Ptr);
inline short Func_Tactics(HOTSPOT_ITEM *HS_Ptr);
inline short Func_Training(HOTSPOT_ITEM *HS_Ptr);
inline short Func_ShortList(HOTSPOT_ITEM *HS_Ptr);
inline short Func_Fixtures(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Events(HOTSPOT_ITEM *HS_Ptr);
static short Func_DiaryFixtures(HOTSPOT_ITEM *HS_Ptr);

static short ScrollBase;
static short TableRows;
static short WhatViewing;
static short AmountOfFixtures;
static short TheFixtureList2[3450];

static DROP_MENU_ITEM DiaryPopUp[];
static DROP_MENU_ITEM PickSquadPopUp[];
static DROP_MENU_ITEM JustSquadPopUp[];
static MENU_ITEM SquadButtons[];
static MENU_ITEM JustSquadButtons[];
static MENU_ITEM PickButtonTable[];
static MENU_ITEM TeamListTable[];

/*
================
Init_A_MN1

The diary, which is the main menu: the next matches of the player's team, 16 at a time, and what there is to do today
================
*/
void Init_A_MN1(void)
{
    static char FixDateString[16][15];
    static char CompString[16][100];
    short i;
    short Slot;
    short FixWkDay;
    short FixDay;
    short FixMonth;
    short YearShit;
    short include;
    short TempGroup;

    if (Main_Lang == NATION_FRANCE) {
        for (i = 0; i < 5; i++) {
            if (GroupMembers[8][i] == NATION_ENGLAND) {
                GroupMembers[8][i] = NATION_FRANCE;
                Finals18[0] = NATION_ENGLAND;
                TeamInfo[NATION_FRANCE].Division = 9;
            }
        }
    }

    if (IsItNewMenu()) {
        MenuCameFrom = MENU_A_MN1;
        Auto_SetUp_Menus(3);
        ScrollBase = 0;
        for (i = 0; i < 3450; i++) {
            TheFixtureList2[i] = -1;
        }
    }

    for (Slot = 0, AmountOfFixtures = 0; Slot < 3450; Slot++) {
        if (PMW_GetHomeTeam(Slot) == ViewSquad || PMW_GetAwayTeam(Slot) == ViewSquad) {
            if (PMW_GetFixtureDate(Slot) == 1023) {
                break;
            }

            if (PMW_GetFixtureDate(Slot) >= PMW_GetDayNo()) {
                if (WhatViewing == 0) {
                    include = TRUE;
                } else if (WhatViewing == 1 && PMW_GetCompetition(Slot) != FIXTURE_PICK_SQUAD &&
                        PMW_GetCompetition(Slot) != FIXTURE_PICK_FINALS_SQUAD && PMW_GetCompetition(Slot) != FIXTURE_TRAINING) {
                    include = TRUE;
                } else if (WhatViewing == 2) {
                    include = TRUE;
                } else {
                    include = FALSE;
                }

                if (include == TRUE) {
                    TheFixtureList2[AmountOfFixtures] = Slot;
                    AmountOfFixtures++;
                }
            }
        }
    }

    if (WhatViewing == 1) {
        Var10[0] = 100;
    } else {
        Var10[0] = 827;
    }

    for (i = 0; i < 16; i++) {
        Slot = i + ScrollBase;
        if (TheFixtureList2[Slot] != -1) {
            JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetFixtureDate(TheFixtureList2[Slot]), &FixWkDay, &FixDay, &FixMonth, &YearShit);
            Var4[i] = FixWkDay + 127;
            sprintf(FixDateString[i], "%02d/%s/%02d", FixDay, GetTextAddr(FixMonth + 814), YearShit);
            PCVar1[i] = FixDateString[i];

            if (PMW_GetVenue(TheFixtureList2[Slot]) == 0) {
                if (PMW_GetHomeTeam(TheFixtureList2[Slot]) == ViewSquad) {
                    Var3[i] = 102;
                } else {
                    Var3[i] = 103;
                }
            } else {
                Var3[i] = 1498;
            }

            if (PMW_GetHomeTeam(TheFixtureList2[Slot]) == ViewSquad) {
                PCVar3[i] = PMW_GetInternationalTeamName(PMW_GetAwayTeam(TheFixtureList2[Slot]));
            } else {
                PCVar3[i] = PMW_GetInternationalTeamName(PMW_GetHomeTeam(TheFixtureList2[Slot]));
            }

            TableRows = PMW_GetCompetition(TheFixtureList2[Slot]);
            if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_FRIENDLY) {
                sprintf(CompString[i], "%s", GetTextAddr(169));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_QUALIFIER) {
                sprintf(CompString[i], "%s %s %d", GetTextAddr(811), GetTextAddr(813), PMW_GetDivision(ViewSquad));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_WORLDCUP_GROUP) {
                TempGroup = PMW_GetWorldCupGroup(ViewSquad);
                if (TempGroup < 4) {
                    sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(TempGroup + 1550));
                } else {
                    sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(TempGroup + 1687));
                }
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_WORLDCUP_ROUND2) {
                sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(117));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_WORLDCUP_QUARTER) {
                sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(122));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_WORLDCUP_SEMI) {
                sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(123));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_WORLDCUP_FINAL) {
                sprintf(CompString[i], "%s %s", GetTextAddr(812), GetTextAddr(124));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_PLAYOFF_LEG1) {
                sprintf(CompString[i], "%s", GetTextAddr(112));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_PLAYOFF_LEG2) {
                sprintf(CompString[i], "%s", GetTextAddr(113));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_PICK_SQUAD) {
                sprintf(CompString[i], "%s", GetTextAddr(834));
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_PICK_FINALS_SQUAD) {
                sprintf(CompString[i], "%s", GetTextAddr(834));
                PCVar3[i] = GetTextAddr(812);
            } else if (PMW_GetCompetition(TheFixtureList2[Slot]) == FIXTURE_TRAINING) {
                sprintf(CompString[i], "%s", GetTextAddr(461));
            } else {
                sprintf(CompString[i], "%s", GetTextAddr(-1));
            }
            PCVar2[i] = CompString[i];
            Var12[i] = TheFixtureList2[i];
        }
    }

    if (AmountOfFixtures > 16) {
        SetMenuTableRows(16);
        TableRows = 16;
    } else {
        SetMenuTableRows(AmountOfFixtures);
        TableRows = AmountOfFixtures;
    }

    if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_SQUAD ||
            PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_FINALS_SQUAD) {
        Var5[0] = 635;
    } else if (PMW_GetTodaysFixtureComp(PMW_GetNationBase()) >= FIXTURE_FRIENDLY) {
        Var5[0] = 399;
    } else {
        Var5[0] = 75;
    }

    if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_TRAINING && !BeenTraining) {
        Var5[1] = FCOL_White;
    } else {
        Var5[1] = FCOL_spare2;
    }

    PMW_GetSquad(PMW_GetNationBase());
    if (SquadCount >= 11) {
        PickSpareShirts(PMW_GetNationBase(), 5, 0, 0);
        TablePtr1 = SquadButtons;
    } else {
        TablePtr1 = JustSquadButtons;
    }
}

/*
================
Func_PlayerSearch

To the search for players. Nothing refers to this one.
================
*/
short Func_PlayerSearch(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN30;
    return MENU_EXIT;
}

/*
================
Func_Squad

To the squad
================
*/
short Func_Squad(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = 2;    // DoMainMenu() makes MENU_M_MN7 of it
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Tactics

To the tactics
================
*/
short Func_Tactics(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN2;
    return MENU_EXIT;
}

/*
================
Func_Training

To the training match, on the one day before a match on which there is one
================
*/
short Func_Training(HOTSPOT_ITEM *HS_Ptr)
{
    if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_TRAINING && !BeenTraining) {
        MenuOption = MENU_A_MN2;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_ShortList

To the short list
================
*/
short Func_ShortList(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_C_MN17;
    return MENU_EXIT;
}

/*
================
Func_Fixtures

To the qualification for the World Cup and its finals
================
*/
short Func_Fixtures(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN12;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp1

Scrolls up by a line
================
*/
static short Func_ScrollUp1(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase--;
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown1

Scrolls down by a line, but not past the last match
================
*/
static short Func_ScrollDown1(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase++;
    if (AmountOfFixtures < ScrollBase + 16) {
        ScrollBase = AmountOfFixtures - 16;
    }
    if (ScrollBase < 0) {
        ScrollBase = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

On to the next day or the match. First the squad must be picked when it is time for that: as many players as asked for, and no injured or suspended
ones. Before a match the captain and the takers must be chosen, too.
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    short howmany;
    short i;
    short comp;    // our name

    howmany = IsItTimeToPick();

    if (howmany != 0) {
        if (PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_SQUAD ||
                PMW_GetLastFixtureComp(PMW_GetNationBase()) == FIXTURE_PICK_FINALS_SQUAD) {
            GetSquad(PMW_GetNationBase());
            if (SquadSize < howmany) {
                if (howmany == 23) {
                    DoMessageBox(GetTextAddr(1048), 0);
                } else {
                    DoMessageBox(GetTextAddr(626), 0);
                }
                MenuOption = MENU_M_MN7;
                return MENU_EXIT;
            }
            if (SquadSize > howmany) {
                DoMessageBox(GetTextAddr(621), 0);
                MenuOption = MENU_M_MN7;
                return MENU_EXIT;
            }

            for (i = 0; i < SquadCount; i++) {
                if (PMW_GetInjuryFlag(Squad[i])) {
                    DoMessageBox(GetTextAddr(585), 0);
                    MenuOption = MENU_M_MN7;
                    return MENU_EXIT;
                }
                if (PMW_IsHeSuspended(Squad[i])) {
                    DoMessageBox(GetTextAddr(585), 0);
                    MenuOption = MENU_M_MN7;
                    return MENU_EXIT;
                }
            }
        }
    }

    comp = PMW_GetTodaysFixtureComp(PMW_GetNationBase());
    if (comp >= FIXTURE_FRIENDLY && comp <= FIXTURE_WORLDCUP_FINAL) {
        if (!SetTheDuties(PMW_GetNationBase())) {
            DoMessageBox(GetTextAddr(WhichDutieIsEmpty + 979), 0);
            MenuOption = MENU_G_MN0;
            ViewSquad = PMW_GetNationBase();
            return MENU_EXIT;
        }

        GetSquad(PMW_GetNationBase());
        for (i = 0; i < SquadCount; i++) {
            if (PMW_GetShirtNo(Squad[i])) {
                if (PMW_GetInjuryFlag(Squad[i])) {
                    DoMessageBox(GetTextAddr(585), 0);
                    MenuOption = MENU_M_MN7;
                    return MENU_EXIT;
                }
                if (PMW_IsHeSuspended(Squad[i])) {
                    DoMessageBox(GetTextAddr(585), 0);
                    MenuOption = MENU_M_MN7;
                    return MENU_EXIT;
                }
            }
        }
    }

    MenuOption = 39;    // DecideWhatToPlay says which menu that is
    DecideWhatToPlay = TRUE;
    return MENU_EXIT;
}

/*
================
Func_Events

Shows the matches and the days on which the squad is picked and trains
================
*/
static short Func_Events(HOTSPOT_ITEM *HS_Ptr)
{
    WhatViewing = 0;
    return MENU_REDRAW;
}

/*
================
Func_TeamFixtures

To the matches of the player's team in this season. Nothing refers to this one.
================
*/
static short Func_TeamFixtures(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN10;
    return MENU_EXIT;
}

/*
================
Func_DiaryFixtures

Shows the matches only
================
*/
static short Func_DiaryFixtures(HOTSPOT_ITEM *HS_Ptr)
{
    WhatViewing = 1;
    return MENU_REDRAW;
}

/*
================
Func_Friendlies

Shows the same as Func_Events(). Nothing refers to this one.
================
*/
static short Func_Friendlies(HOTSPOT_ITEM *HS_Ptr)
{
    WhatViewing = 2;
    return MENU_REDRAW;
}

/*
================
Draw_Paper_Special

Draws nothing any more
================
*/
void Draw_Paper_Special(short x, short y, short w, short h, short tabrow)
{
}

static DROP_MENU_ITEM DiaryPopUp[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 827, Func_Events, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 100, Func_DiaryFixtures, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PickSquadPopUp[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 29, Func_Squad, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1314, Func_Tactics, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_ShortList, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM JustSquadPopUp[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 29, Func_Squad, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM SquadButtons[] = {
    { EXMTP_BUTTON_IMM, { { 267, 457, 97, 20 } }, (void *) 453, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PickSquadPopUp, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JustSquadButtons[] = {
    { EXMTP_BUTTON_IMM, { { 267, 457, 97, 20 } }, (void *) 453, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, JustSquadPopUp, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM PickButtonTable[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 97, 20 } }, (void *) 826, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DiaryPopUp, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[1], NULL },
    { EXMTP_BUTTON_IMM, { { 166, 457, 97, 20 } }, (void *) 445, Func_Training },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 368, 457, 97, 20 } }, (void *) 538, Func_Fixtures },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { EXMTP_BUTTON_LPTR, { { 469, 457, 97, 20 } }, Var5, Func_Done },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM TeamListTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_TEXT_SPTR, { { 41, 10, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_TEXT_PTR_CPTR, { { 66, 10, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_TEXT_SPTR, { { 161, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 181, 10, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_TEXT_PTR_CPTR, { { 341, 10, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN1[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN1, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_Diary, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_ICON_IMM, { { 65, 449, ALIGN_TOPLEFT, 0 } }, (void *) I_SvenBot, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 909, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_TEXT_SPTR, { { 39, 76, ALIGN_LEFT, 0 } }, Var10, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Paper_Special, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 92, 0, 20 } }, TeamListTable, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, PickButtonTable, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp1 },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown1 },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
