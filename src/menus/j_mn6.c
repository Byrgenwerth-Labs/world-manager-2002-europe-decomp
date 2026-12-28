// j_mn6.c -- the menu with the team's training timetable for the week

#include "common.h"

static short Func_SelectStdOption(void);
static short Func_Session1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Session2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Session3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Session4(HOTSPOT_ITEM *HS_Ptr);
static short GetTimetableDay(short weekday);
static short GetWeekdayFromTimetableRow(short rownum);
static short CheckTrainingLevels(short *message);
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr);
static void Func_FuckOff(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void DrawShadedBackground(short x, short y, short w, short h, short tabrow);
static void ShadeFixtures(short x, short y, short w, short h, short tabrow);
static void Func_Rest(HOTSPOT_ITEM *HS_Ptr);
static void Func_Control(HOTSPOT_ITEM *HS_Ptr);
static void Func_Training(HOTSPOT_ITEM *HS_Ptr);
static void Func_Tactics(HOTSPOT_ITEM *HS_Ptr);
static void Func_FreeKick(HOTSPOT_ITEM *HS_Ptr);
static void Func_Corner(HOTSPOT_ITEM *HS_Ptr);
static void Func_5ASide(HOTSPOT_ITEM *HS_Ptr);

static struct {
    unsigned int ReturnToPreviousMenu : 1;
    unsigned int : 7;
} MenuFlag = { 0 };
static int8 SpecialOptionFlag = -1;
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static char PString1[3][85];
static short WhatTraining;
struct { short slot; int8 when; } AnyFixtures[7];
static int8 NumPlayers;

static MENU_ITEM TimetableTable[];
static MENU_ITEM FixturesTable[];
static MENU_ITEM MessageTable[];

/*
================
Init_J_MN6

Sets up the weekly team training timetable, listing each day's date, fixture, planned sessions, and any training advice for the squad
================
*/
void Init_J_MN6(void)
{
    short days_of_week[7] = { 4, 5, 6, 7, 8, 2, 3 };
    short std_trng_names[8] = { 855, 473, 245, 261, 612, 444, 984, 2467 };
    static char timetable_date[7][20];
    short i;
    short j;
    short day_no;
    short temp_day;
    short day_of_mth;
    short month;
    short real_weekday;
    short weekday;
    short year;
    short slot;
    short oppos;
    short venue;
    short cup_round;
    short cup_replay;
    short venue_text[2] = { 102, 103 };
    static char oppo_text[7][30];
    static char competition[7][50];
    short message[3];
    short trng_icon[7] = { I_Rest, I_Control, I_LightTraining, I_Tactics, I_FreeKick, I_Corner, I_5ASide };
    short option;    // our name

    if (IsItNewMenu()) {
        MenuFlag.ReturnToPreviousMenu = FALSE;
        CurrentMenuOption = MenuOption;
        BecauseMenuNavigationIsPants(-1, 0, 3);
        BecauseMenuNavigationIsPants(MenuOption, 2, 3);

        for (i = 0; i < 7; i++) {
            AnyFixtures[i].slot = -1;
        }

        GetSquad(ViewSquad);

        for (i = 0, NumPlayers = 0; i < 32; i++) {
            if (Squad[i] >= 0) {
                NumPlayers++;
            }
        }

        Var6[9] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));
        WhatTraining = 0;
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 32; i++) {
        Var1[i] = -1;
        Var2[i] = -1;
        Var3[i] = 0;
        Var4[i] = -1;
        Var5[i] = 0;
        Var6[i] = -1;
        Var7[i] = 0;
        Var8[i] = -32768;
        Var9[i] = 0;
        Var10[i] = 0;
        Var11[i] = 0;
        LVar1[i] = 0x80000000;
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
        PCVar5[i] = GetTextAddr(-1);
    }

    Var11[TrainingParams.CurrentTeamOption - START_TEAM_STD_OPTIONS] = FCOL_Highlight;

    TablePtr1 = BlankTable;
    TablePtr2 = BlankTable;
    TablePtr3 = BlankTable;
    TablePtr4 = BlankTable;
    TablePtr5 = BlankTable;
    TablePtr6 = BlankTable;
    TablePtr7 = BlankTable;

    for (i = 0; i < 7; i++) {
        oppo_text[i][0] = '\0';
        competition[i][0] = '\0';
    }

    temp_day = day_no = PMW_GetDayNo();
    Var6[9] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));

    for (i = 0; i < 7; i++) {
        Var1[i] = days_of_week[i];
        JustGetTheFuckingDate(PMW_GetSeasonNo(), temp_day, &real_weekday, &day_of_mth, &month, &year);
        weekday = GetTimetableDay(real_weekday);

        if (temp_day == day_no) {
            Var5[weekday] = FCOL_Highlight;
        }

        sprintf(timetable_date[weekday], "%d %s %d", day_of_mth, GetTextAddr(month + 9), year);
        PCVar1[weekday] = timetable_date[weekday];

        if ((AnyFixtures[weekday].slot = GetFixtureForClubOnThisDay(ViewSquad, temp_day)) >= 0) {
            slot = AnyFixtures[weekday].slot;
            if (real_weekday >= 2) {
                AnyFixtures[weekday].when = 1;
            } else {
                AnyFixtures[weekday].when = 0;
            }

            if (FixtureInfo[slot].HomeTeam == ViewSquad) {
                oppos = PMW_GetTeamNameNo(PMW_GetTeamNo(FixtureInfo[slot].AwayTeam));
                venue = 0;
            } else {
                oppos = PMW_GetTeamNameNo(PMW_GetTeamNo(FixtureInfo[slot].HomeTeam));
                venue = 1;
            }

            if (FixtureInfo[slot].Venue) {
                venue = 2;
            }

            if (venue < 2) {
                sprintf(oppo_text[weekday], "%s (%s)", GetTextAddr(oppos), GetTextAddr(venue_text[venue]));
            }

            sprintf(competition[weekday], "%s", GetTextAddr(GetCompetitionNameRound(FixtureInfo[slot].Competition, &cup_round, &cup_replay)));
            if (cup_round != -1) {
                sprintf(competition[weekday], "%s %s", competition[weekday], GetTextAddr(cup_round));
            }
            if (cup_replay != -1) {
                sprintf(competition[weekday], "%s %s", competition[weekday], GetTextAddr(cup_replay));
            }

            PCVar2[weekday] = oppo_text[weekday];
            PCVar3[weekday] = competition[weekday];
        }

        for (j = 0; j < 4; j++) {
            option = GetTeamsFlaggedTraining(real_weekday, j);
            if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
                option -= START_TEAM_STD_OPTIONS;
                Var4[j * 7 + weekday] = std_trng_names[option];
                Var10[j * 7 + weekday] = trng_icon[option];
            }
        }

        temp_day++;
        if (month == 11 && day_of_mth == 31) {
            year++;
        }
    }

    for (i = 0; i < 7; i++) {
        Var2[i] = std_trng_names[i];
        if (TrainingParams.CurrentTeamOption == i) {
            Var3[i] = FCOL_Highlight;
        }
    }

    if (CheckTrainingLevels(message)) {
        for (i = 0; i < 3; i++) {
            if (message[i] != -1) {
                strcpy(PString1[i], Make_Msg(message[i]));
                PCVar5[i + 7] = PString1[i];
            }
        }
    } else {
        Var6[12] = 2538;
        Var6[13] = 2539;
    }

    SetupStaffNameListForPopUp(NULL);
}

/*
================
Func_Session1

Assigns the selected training option to the first session of the chosen day, or warns if no coach is employed
================
*/
static short Func_Session1(HOTSPOT_ITEM *HS_Ptr)
{
    short timetable_day;    // our name: the three functions below have it
    short i;
    bool flag;

    flag = FALSE;
    if (SpecialOptionFlag == -1) {
        for (i = 0; i < 5; i++) {
            if (ClubCoach[i].Status >= COACH_EMPLOYED) {
                flag = TRUE;
            }
        }
        if (!flag) {
            DoMessageBox(GetTextAddr(424), 0);
            return MENU_REDRAW;
        }
        timetable_day = GetWeekdayFromTimetableRow(HS_Ptr->HS_TabRowNum);
        SetTeamsFlaggedTraining(timetable_day, 0, TrainingParams.CurrentTeamOption);
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Session2

Assigns the selected training option to the second session of the chosen day, or warns if no coach is employed
================
*/
static short Func_Session2(HOTSPOT_ITEM *HS_Ptr)
{
    short timetable_day;
    short i;
    bool flag;

    flag = FALSE;
    if (SpecialOptionFlag == -1) {
        timetable_day = HS_Ptr->HS_TabRowNum;
        for (i = 0; i < 5; i++) {
            if (ClubCoach[i].Status >= COACH_EMPLOYED) {
                flag = TRUE;
            }
        }
        if (!flag) {
            DoMessageBox(GetTextAddr(424), 0);
            return MENU_REDRAW;
        }
        timetable_day = GetWeekdayFromTimetableRow(timetable_day);
        SetTeamsFlaggedTraining(timetable_day, 1, TrainingParams.CurrentTeamOption);
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Session3

Assigns the selected training option to the third session of the chosen day, or warns if no coach is employed
================
*/
static short Func_Session3(HOTSPOT_ITEM *HS_Ptr)
{
    short timetable_day;
    short i;
    bool flag;

    flag = FALSE;
    if (SpecialOptionFlag == -1) {
        timetable_day = HS_Ptr->HS_TabRowNum;
        for (i = 0; i < 5; i++) {
            if (ClubCoach[i].Status >= COACH_EMPLOYED) {
                flag = TRUE;
            }
        }
        if (!flag) {
            DoMessageBox(GetTextAddr(424), 0);
            return MENU_REDRAW;
        }
        timetable_day = GetWeekdayFromTimetableRow(timetable_day);
        SetTeamsFlaggedTraining(timetable_day, 2, TrainingParams.CurrentTeamOption);
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Session4

Assigns the selected training option to the fourth session of the chosen day, refusing to add another rest session when 24 or more are already
planned
================
*/
static short Func_Session4(HOTSPOT_ITEM *HS_Ptr)
{
    short timetable_day;
    short count;
    short i;
    short j;

    if (SpecialOptionFlag == -1) {
        timetable_day = HS_Ptr->HS_TabRowNum;
        if (TrainingParams.CurrentTeamOption >= START_TEAM_STD_OPTIONS && TrainingParams.CurrentTeamOption < END_TEAM_STD_OPTIONS) {
            for (i = 0, count = 0; i < 7; i++) {
                for (j = 0; j < 4; j++) {
                    if (TeamTrainingSchedule[i][j].Planned == TEAM_NO_TRAINING) {
                        count++;
                    }
                }
            }

            if (count >= 24 && TrainingParams.CurrentTeamOption == TEAM_NO_TRAINING) {
                DoMessageBox(GetTextAddr(84), 0);
                return MENU_REDRAW;
            }

            timetable_day = GetWeekdayFromTimetableRow(timetable_day);
            SetTeamsFlaggedTraining(timetable_day, 3, TrainingParams.CurrentTeamOption);
            return MENU_REDRAW;
        }
    }
    return MENU_NOEXIT;
}

/*
================
Func_SelectStdOption

Selects the standard team training option chosen by the bottom icons
================
*/
static short Func_SelectStdOption(void)
{
    if (SpecialOptionFlag == -1) {
        if (WhatTraining < 7) {
            TrainingParams.CurrentTeamOption = WhatTraining + START_TEAM_STD_OPTIONS;
            return MENU_REDRAW;
        }
    }
    return MENU_NOEXIT;
}

/*
================
GetTimetableDay

Converts a calendar weekday (0 for Saturday through 6 for Friday) to its row in the timetable (0 for Monday through 6 for Sunday)
================
*/
static short GetTimetableDay(short weekday)
{
    return (weekday + 5) % 7;
}

/*
================
GetWeekdayFromTimetableRow

Converts a row in the timetable (0 for Monday through 6 for Sunday) to its calendar weekday (0 for Saturday through 6 for Friday)
================
*/
static short GetWeekdayFromTimetableRow(short rownum)
{
    return (rownum + 2) % 7;
}

/*
================
Func_GoToStaffAppointments

Opens the staff appointments menu
================
*/
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN4;
    return MENU_EXIT;
}

/*
================
Func_FuckOff

Called when the menu is left
================
*/
static void Func_FuckOff(void)
{
    if (MenuFlag.ReturnToPreviousMenu) {
        BecauseMenuNavigationIsPants(CurrentMenuOption, 1, 3);
    }
}

/*
================
Func_Done

Goes back to the menu that the player came from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuFlag.ReturnToPreviousMenu = TRUE;
    return MENU_EXIT;
}

/*
================
DrawShadedBackground

The dark area behind the training advice messages
================
*/
static void DrawShadedBackground(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(45, 321, 550, 62, 50);
}

/*
================
ShadeFixtures

Shades each row of the timetable that has a fixture
================
*/
static void ShadeFixtures(short x, short y, short w, short h, short tabrow)
{
    short i;
    short weekday;    // our name

    DoColour(2, 0x0C0C0C);

    for (i = 0; i < 7; i++) {
        weekday = GetTimetableDay(i);
        if (AnyFixtures[weekday].slot >= 0) {
            DoTransFill(214, weekday * 32 + 74, 346, 30, 70);
        }
    }
}

/*
================
Func_Rest

Selects rest as the current training option
================
*/
static void Func_Rest(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 0;
    Func_SelectStdOption();
}

/*
================
Func_Control

Selects individual skills training as the current training option
================
*/
static void Func_Control(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 1;
    Func_SelectStdOption();
}

/*
================
Func_Training

Selects fitness training as the current training option
================
*/
static void Func_Training(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 2;
    Func_SelectStdOption();
}

/*
================
Func_Tactics

Selects tactics training as the current training option
================
*/
static void Func_Tactics(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 3;
    Func_SelectStdOption();
}

/*
================
Func_FreeKick

Selects free-kick training as the current training option
================
*/
static void Func_FreeKick(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 4;
    Func_SelectStdOption();
}

/*
================
Func_Corner

Selects corner training as the current training option
================
*/
static void Func_Corner(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 5;
    Func_SelectStdOption();
}

/*
================
Func_5ASide

Selects five-a-side training as the current training option
================
*/
static void Func_5ASide(HOTSPOT_ITEM *HS_Ptr)
{
    WhatTraining = 6;
    Func_SelectStdOption();
}

static MENU_ITEM TimetableTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var5, NULL },
    { M_TEXT_SPTR, { { -110, 4, ALIGN_TOPLEFT, 2 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { -110, 18, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 51, 3, 52, 28 } }, (void *) -1, Func_Session1 },
    { M_ICON_SPTR, { { 55, 7, ALIGN_TOPLEFT, 2 } }, Var10, NULL },
    { EXMTP_BUTTON_IMM, { { 138, 3, 52, 28 } }, (void *) -1, Func_Session2 },
    { M_ICON_SPTR, { { 142, 7, ALIGN_TOPLEFT, 2 } }, &Var10[7], NULL },
    { EXMTP_BUTTON_IMM, { { 225, 3, 52, 28 } }, (void *) -1, Func_Session3 },
    { M_ICON_SPTR, { { 229, 7, ALIGN_TOPLEFT, 2 } }, &Var10[14], NULL },
    { EXMTP_BUTTON_IMM, { { 312, 3, 52, 28 } }, (void *) -1, Func_Session4 },
    { M_ICON_SPTR, { { 316, 7, ALIGN_TOPLEFT, 2 } }, &Var10[21], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM FixturesTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 208, 12, ALIGN_CENTRE, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 208, 15, ALIGN_CENTRE, 4 } }, PCVar5, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 208, 25, ALIGN_CENTRE, 4 } }, PCVar3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM MessageTable[] = {
    { M_TEXT_PTR_CPTR, { { 0, 0, ALIGN_LEFT, 4 } }, &PCVar5[7], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_J_MN6[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN6, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 2 } }, &Var6[9], NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_RIGHT, 0 } }, (void *) 461, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShadedBackground, NULL },
    { M_TABLE, { { 180, 74, 7, 32 } }, TimetableTable, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, ShadeFixtures, NULL },
    { M_TABLE, { { 180, 74, 7, 32 } }, FixturesTable, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 56, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 136, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 216, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 296, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 376, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 456, 391, 52, 28 } }, (void *) -1, NULL },
    { EXMTP_BUTTON_IMM, { { 536, 391, 52, 28 } }, (void *) -1, NULL },
    { M_ICON_IMM, { { 60, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Rest, Func_Rest },
    { M_ICON_IMM, { { 140, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Control, Func_Control },
    { M_ICON_IMM, { { 220, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_LightTraining, Func_Training },
    { M_ICON_IMM, { { 300, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Tactics, Func_Tactics },
    { M_ICON_IMM, { { 380, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_FreeKick, Func_FreeKick },
    { M_ICON_IMM, { { 460, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Corner, Func_Corner },
    { M_ICON_IMM, { { 540, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_5ASide, Func_5ASide },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var11, NULL },
    { M_TEXT_IMM, { { 82, 421, ALIGN_TOP, 0 } }, (void *) 855, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[1], NULL },
    { M_TEXT_IMM, { { 162, 421, ALIGN_TOP, 0 } }, (void *) 473, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[2], NULL },
    { M_TEXT_IMM, { { 242, 421, ALIGN_TOP, 0 } }, (void *) 245, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[3], NULL },
    { M_TEXT_IMM, { { 322, 421, ALIGN_TOP, 0 } }, (void *) 261, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[4], NULL },
    { M_TEXT_IMM, { { 402, 421, ALIGN_TOP, 0 } }, (void *) 612, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[5], NULL },
    { M_TEXT_IMM, { { 482, 421, ALIGN_TOP, 0 } }, (void *) 444, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var11[6], NULL },
    { M_TEXT_IMM, { { 562, 421, ALIGN_TOP, 0 } }, (void *) 984, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 61, 337, 3, 16 } }, MessageTable, NULL },
    { M_TEXT_SPTR, { { 320, 343, ALIGN_CENTRE, 2 } }, &Var6[12], NULL },
    { M_TEXT_SPTR, { { 320, 363, ALIGN_CENTRE, 2 } }, &Var6[13], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 79, Func_GoToStaffAppointments },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 976, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &StaffPopUpTablePtr1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_FuckOff, Func_NoExit }
};
