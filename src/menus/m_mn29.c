// m_mn29.c -- the figures of the last match, with bars that compare the two teams

#include "common.h"


extern short DayNo;
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr);
static short Func_Anal(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr);
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr);
static short Func_Timeline(HOTSPOT_ITEM *HS_Ptr);

static long PossesionH;
static long PossesionA;
static short ShotsH;
static short ShotsOnH;
static short CornersH;
static short ShotsA;
static short ShotsOnA;
static short CornersA;
static ExitGameInfoT *ExitInfo;
static EnterGameInfoT *GameInfo;
static TeamReturnT *team_info;

static DROP_MENU_ITEM DisplayListBar[];

/*
================
Init_M_MN29

The figures of the last match: in which part of the pitch it was played, possession, shots, corners, the man of the match, the crowd and the result.
Straight after a match it looks for the last one up to today, otherwise for the last one before today.
================
*/
void Init_M_MN29(void)
{
    short DefPercent;
    short MidPercent;
    short AttPercent;
    short ManOfMatch;
    static char String[7][10];
    static char String1[300];
    static char String2[400];
    short last_fixture_on_this_day;
    short i;
    short slot;
    long Temp;

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(2);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        ExitInfo = GetExitInfo();
        GameInfo = GetEnterInfo();

        if (statflag.CameStraightFromMatch) {
            for (i = 0; i < MAX_FIXTURES; i++) {
                if (FixtureInfo[i].FixtureDate > DayNo) {
                    break;
                }
            }
        } else {
            for (i = 0; i < MAX_FIXTURES; i++) {
                if (FixtureInfo[i].FixtureDate >= DayNo) {
                    break;
                }
            }
        }

        if (i >= MAX_FIXTURES) {
            last_fixture_on_this_day = MAX_FIXTURES - 1;
        } else {
            last_fixture_on_this_day = i - 1;
        }

        LastHumanMatchSlotNo = 0;
        for (slot = last_fixture_on_this_day; slot >= 0; slot--) {
            if (FixtureInfo[slot].HomeTeam == ViewSquad || FixtureInfo[slot].AwayTeam == ViewSquad) {
                LastHumanMatchSlotNo = slot;
                break;
            }
        }
    }

    Temp = 1000000 / (ExitInfo->PitchSegment1 + ExitInfo->PitchSegment2 + ExitInfo->PitchSegment3);

    DefPercent = Temp * ExitInfo->PitchSegment1 / 10000;
    AttPercent = Temp * ExitInfo->PitchSegment3 / 10000;
    MidPercent = 100 - DefPercent - AttPercent;

    team_info = &ExitInfo->TeamReturn[0];

    PossesionH = team_info->Possession;
    ShotsH = team_info->ShotsOnTarget + team_info->ShotsOffTarget;
    ShotsOnH = team_info->ShotsOnTarget;
    CornersH = team_info->Corners;
    ManOfMatch = team_info->ManOfMatch;

    team_info = &ExitInfo->TeamReturn[1];

    if (ManOfMatch == -1) {
        ManOfMatch = team_info->ManOfMatch;
    }

    PossesionA = team_info->Possession;
    ShotsA = team_info->ShotsOnTarget + team_info->ShotsOffTarget;
    ShotsOnA = team_info->ShotsOnTarget;
    CornersA = team_info->Corners;

    Temp = 1000000 / (PossesionH + PossesionA);
    PossesionH = Temp * PossesionH / 10000;
    PossesionA = 100 - PossesionH;

    sprintf(String[0], "%d%%", DefPercent);
    sprintf(String[1], "%d%%", MidPercent);
    sprintf(String[2], "%d%%", AttPercent);
    PCVar1[0] = String[0];
    PCVar1[1] = String[1];
    PCVar1[2] = String[2];

    sprintf(String[3], "%d%%", PossesionH);
    sprintf(String[4], "%d%%", PossesionA);
    PCVar1[3] = String[3];
    PCVar1[4] = String[4];

    Var2[0] = ShotsH;
    Var2[1] = ShotsA;

    Var2[2] = ShotsOnH;
    Var2[3] = ShotsOnA;

    Var2[4] = CornersH;
    Var2[5] = CornersA;

    sprintf(String1, "%s (%s)", GetTextAddr(PMW_GetPlayerNameNo(ManOfMatch)),
            GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(ManOfMatch)))));
    PCVar1[7] = String1;

    LVar1[0] = MatchAttendance;

    sprintf(String2, "%s %d - %d %s", GameInfo->TeamInfo[0].NameWithAllAccents, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
            FixtureInfo[LastHumanMatchSlotNo].AwayScore, GameInfo->TeamInfo[1].NameWithAllAccents);
    PCVar2[0] = String2;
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
    statflag.Exit = TRUE;
    if (!statflag.CameStraightFromMatch) {
        MenuOption = MENU_A_MN1;
        statflag.DejaVu = FALSE;
    }
    return MENU_EXIT;
}

/*
================
Func_TimeLine

On to Menu_M_MN2, which PlayDay() shows for the 2 in ShowGraphs. Nothing calls it, the menu has Func_Timeline() below.
================
*/
static short Func_TimeLine(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 2;
    return MENU_EXIT;
}

/*
================
Func_Distb

On to Menu_M_MN31, which PlayDay() shows for the 0 in ShowGraphs
================
*/
static short Func_Distb(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 0;
    return MENU_EXIT;
}

/*
================
Func_Perf

On to Menu_M_MN8, which PlayDay() shows for the 1 in ShowGraphs
================
*/
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 1;
    return MENU_EXIT;
}

/*
================
Func_Timeline

On to Menu_M_MN2, which PlayDay() shows for the 2 in ShowGraphs
================
*/
static short Func_Timeline(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 2;
    return MENU_EXIT;
}

/*
================
Func_Anal

On to Menu_M_MN31, like Func_Distb(). Nothing calls it.
================
*/
static short Func_Anal(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 0;
    return MENU_EXIT;
}

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1835, Func_Timeline, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distb, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 243, Func_Perf, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Menu_M_MN29[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN29, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_ICON_IMM, { { 128, 52, ALIGN_TOPLEFT, 0 } }, (void *) I_BackGp4Icon, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 36, ALIGN_CENTRE, 0 } }, PCVar2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheGraphics, NULL },
    { M_TEXT_PTR_CPTR, { { 220, 120, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 120, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 420, 120, ALIGN_CENTRE, 0 } }, &PCVar1[2], NULL },
    { M_TEXT_IMM, { { 320, 170, ALIGN_CENTRE, 0 } }, (void *) 970, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_PTR_CPTR, { { 190, 192, ALIGN_RIGHT, 0 } }, &PCVar1[3], NULL },
    { M_TEXT_PTR_CPTR, { { 450, 192, ALIGN_LEFT, 0 } }, &PCVar1[4], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 214, ALIGN_CENTRE, 0 } }, (void *) 1432, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_NUMBER_SPTR, { { 190, 236, ALIGN_RIGHT, 0 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 450, 236, ALIGN_LEFT, 0 } }, &Var2[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 258, ALIGN_CENTRE, 0 } }, (void *) 922, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_NUMBER_SPTR, { { 190, 280, ALIGN_RIGHT, 0 } }, &Var2[2], NULL },
    { M_NUMBER_SPTR, { { 450, 280, ALIGN_LEFT, 0 } }, &Var2[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 302, ALIGN_CENTRE, 0 } }, (void *) 444, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_NUMBER_SPTR, { { 190, 324, ALIGN_RIGHT, 0 } }, &Var2[4], NULL },
    { M_NUMBER_SPTR, { { 450, 324, ALIGN_LEFT, 0 } }, &Var2[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 346, ALIGN_CENTRE, 0 } }, (void *) 917, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 368, ALIGN_CENTRE, 0 } }, &PCVar1[7], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 390, ALIGN_CENTRE, 0 } }, (void *) 1333, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_NUMBER_LPTR, { { 320, 412, ALIGN_CENTRE, 0 } }, LVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 440, 507, 30 } }, (void *) 623, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_CENTRE, 0 } }, (void *) I_Triangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
