// j_mn13.c -- today's matches: the teams and the results of the competition that is played, or of the friendlies

#include "common.h"

extern short DayNo;
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Fixture(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void Draw_Background_Special(short x, short y, short w, short h, short TabRow);

static short ScrollBase;
static char String1[17][100];
static char String2[17][100];
static char String3[17][100];
static char String4[17][100];
static char TitleString[100];
static short GroupFlag;
static short AmountOfFixtures;
static short AmountOfFixtures2;
static short FixtureSlots[150];
static short FriendlyFixtureSlots[150];
static short ViewFriendlies;

static MENU_ITEM FixTable[];

/*
================
Init_J_MN13_AND_M_MN50

Lists the matches of the day: the two teams, the result, and for the World Cup and its qualification the group, or the result over both legs of a
play-off. Friendlies have a list of their own, which comes up first when there are no other matches.
================
*/
void Init_J_MN13_AND_M_MN50(void)
{
    short Counter;
    short Index;
    short slot;
    short i;
    short Shit1;
    short Shit2;
    short slot_counter;
    short TempGroup;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        ScrollBase = 0;
        AmountOfFixtures = 0;    // BUG: AmountOfFixtures2 stays, so the friendlies are counted again each time the screen comes up
        for (i = 0; i < 150; i++) {
            FixtureSlots[i] = -1;
            FriendlyFixtureSlots[i] = -1;
        }

        for (Counter = 0, Index = 0, slot = 0; slot < MAX_FIXTURES; slot++) {
            if (FixtureInfo[slot].FixtureDate == DayNo) {
                if (Counter < 150) {
                    if (FixtureInfo[slot].Competition == FIXTURE_FRIENDLY) {
                        FriendlyFixtureSlots[Index] = slot;
                        Index++;
                        AmountOfFixtures2++;
                    } else {
                        FixtureSlots[Counter] = slot;
                        Counter++;
                        AmountOfFixtures++;
                    }
                }
            }
        }

        if (AmountOfFixtures == 0 && AmountOfFixtures2 > 0) {
            ViewFriendlies = 1;
        } else {
            ViewFriendlies = 0;
        }

        if (ViewFriendlies == 1) {
            GroupFlag = 0;
        } else if (FixtureInfo[FixtureSlots[0]].Competition == FIXTURE_QUALIFIER ||
                FixtureInfo[FixtureSlots[0]].Competition == FIXTURE_WORLDCUP_GROUP ||
                FixtureInfo[FixtureSlots[0]].Competition == FIXTURE_PLAYOFF_LEG2) {
            GroupFlag = 1;
        } else {
            GroupFlag = 0;
        }
    }

    if (ViewFriendlies == 1) {
        sprintf(TitleString, "%s %s", GetTextAddr(169), GetTextAddr(538));
        Var1[0] = 1559;
    } else {
        sprintf(TitleString, "%s %s", GetTextAddr(GetCompetitionNameRound(FixtureInfo[FixtureSlots[0]].Competition, &Shit1, &Shit2)), GetTextAddr(538));
        Var1[0] = 1560;
    }
    PCVar5[0] = TitleString;

    for (i = 0; i < 17; i++) {
        Index = i + ScrollBase;
        if (ViewFriendlies == 1) {
            slot = FriendlyFixtureSlots[Index];
        } else {
            slot = FixtureSlots[Index];
        }

        if (slot != -1) {
            sprintf(String1[i], "%s", PMW_GetInternationalTeamName(FixtureInfo[slot].HomeTeam));
            sprintf(String2[i], "%s", PMW_GetInternationalTeamName(FixtureInfo[slot].AwayTeam));
            sprintf(String3[i], "%d - %d", FixtureInfo[slot].HomeScore, FixtureInfo[slot].AwayScore);
            if (GroupFlag) {
                if (FixtureInfo[slot].Competition == FIXTURE_PLAYOFF_LEG2) {
                    for (slot_counter = 0; FixtureInfo[slot_counter].FixtureDate < DayNo; slot_counter++) {
                        if (FixtureInfo[slot_counter].Competition == FIXTURE_PLAYOFF_LEG1) {
                            if (FixtureInfo[slot_counter].HomeTeam == FixtureInfo[slot].AwayTeam) {
                                if (FixtureInfo[slot_counter].AwayTeam == FixtureInfo[slot].HomeTeam) {
                                    break;
                                }
                            }
                        }
                    }
                    printf("\n Slot= %d SlotCounter= %d\n", slot, slot_counter);
                    sprintf(String4[i], "(%d - %d)", FixtureInfo[slot].HomeScore + FixtureInfo[slot_counter].AwayScore,
                            FixtureInfo[slot].AwayScore + FixtureInfo[slot_counter].HomeScore);
                } else if (PMW_GetCompetition(slot) == FIXTURE_WORLDCUP_GROUP) {
                    TempGroup = PMW_GetWorldCupGroup(FixtureInfo[slot].HomeTeam);
                    if (TempGroup < 4) {
                        sprintf(String4[i], "%s", GetTextAddr(TempGroup + 1550));
                    } else {
                        sprintf(String4[i], "%s", GetTextAddr(TempGroup + 1687));
                    }
                } else {
                    sprintf(String4[i], "%s %d", GetTextAddr(813), PMW_GetDivision(FixtureInfo[slot].HomeTeam));
                }
            } else {
                sprintf(String4[i], "%s", GetTextAddr(-1));
            }

            PCVar1[i] = String1[i];
            PCVar2[i] = String2[i];
            PCVar3[i] = String3[i];
            PCVar4[i] = String4[i];
        } else {
            PCVar1[i] = GetTextAddr(-1);
            PCVar2[i] = GetTextAddr(-1);
            PCVar3[i] = GetTextAddr(-1);
        }
    }

    if (ViewFriendlies == 1) {
        if (AmountOfFixtures2 > 17) {
            SetMenuTableRows(17);
        } else {
            SetMenuTableRows(AmountOfFixtures2);
        }
    } else {
        if (AmountOfFixtures > 17) {
            SetMenuTableRows(17);
        } else {
            SetMenuTableRows(AmountOfFixtures);
        }
    }
}

/*
================
Func_ScrollUp

One line back
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase--;

    if (ScrollBase < 0) {
        ScrollBase = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

One line on, as far as the list goes
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (ViewFriendlies == 1) {
        ScrollBase++;
        if (ScrollBase + 17 > AmountOfFixtures2) {
            ScrollBase = AmountOfFixtures2 - 17;
        }
    } else {
        ScrollBase++;
        if (ScrollBase + 17 > AmountOfFixtures) {
            ScrollBase = AmountOfFixtures - 17;
        }
    }

    if (ScrollBase < 0) {
        ScrollBase = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_Fixture

Shows the friendlies instead of the matches of the competition, and the other way round
================
*/
static short Func_Fixture(HOTSPOT_ITEM *HS_Ptr)
{
    if (ViewFriendlies == 1) {
        ViewFriendlies = 0;
    } else {
        ViewFriendlies = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Back to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Draw_Background_Special

The bars behind one line of the list, with one more on the right for the group or the result over both legs
================
*/
static void Draw_Background_Special(short x, short y, short w, short h, short TabRow)
{
    DoColour(2, 0x7F7F3F);
    DoButton(58, y, 162, 20);
    DoButton(222, y, 56, 20);
    DoButton(279, y, 162, 20);
    if (GroupFlag) {
        DoButton(441, y, 100, 20);
        TableShadedBarSpecial(58, y, 480, 20, TabRow);
    } else {
        TableShadedBarSpecial(58, y, 380, 20, TabRow);
    }
}

static MENU_ITEM FixTable[] = {
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_Background_Special, NULL },
    { M_TEXT_PTR_CPTR, { { 216, 10, ALIGN_RIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 250, 10, ALIGN_CENTRE, 4 } }, PCVar3, NULL },
    { M_TEXT_PTR_CPTR, { { 284, 10, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 491, 10, ALIGN_CENTRE, 4 } }, PCVar4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_J_MN13[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN13_AND_M_MN50, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, PCVar5, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 0, 80, 0, 20 } }, FixTable, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 507, 20 } }, Var1, Func_Fixture },
    { M_END, { { 320, 456, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
