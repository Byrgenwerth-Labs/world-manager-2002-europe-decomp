// w_mn1.c -- the screen of a team that looks for a manager

#include "common.h"

static short Func_PlayerManager(HOTSPOT_ITEM *HS_Ptr);
static short Func_Manage(HOTSPOT_ITEM *HS_Ptr);
static short Func_Accept(HOTSPOT_ITEM *HS_Ptr);
static void M_MN35LeftSpecial(short x, short y, short w, short h, short tabrow);
static void Spin(short x, short y, short w, short h, short FrameNum);
static void GoodbyeFromW_MN1(void);
static short Func_ViewFixtures(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void ShadedSidePanel1(short x, short y, short w, short h, short tabrow);
static void DisplayPCVarOne6(short x, short y, short w, short h, short tabrow);

static short Scroll;
static long SquadBookValue;
static short AcceptJob;
static short DisplayOrder[32];
static char String1[150];
static char String2[150];
static char String3[150];
static char String4[150];
static char String5[150];
static char String6[150];
static char String7[150];
static char String8[150];
static char String9[150];
static char String10[150];
static long LoanLimit;

/*
================
SetUpShit

Makes the player the manager of the team that he looks at: no loans, captain and takers of set pieces from the shirts 1 to 10, the first training, and
the main menu next. GoneFromAppointments says how he came here: 1 and 2 are a change of job during the game, 0 is the start of one.
================
*/
short SetUpShit(void)
{
    short Manager = 1;
    short i;
    short j;    // our name
    short OldManager;    // our name

    Finance.LoanTaken = 0;
    Finance.LoanOutstanding = 0;
    Finance.RepaymentMonthsLeft = 0;
    Finance.LoanRepayment = 0;
    Finance.LoanMonths = 0;

    HourGlass(1);

    NewJobFlag = Manager;
    MenuOption = MENU_M_MN16;
    ClearManager(Manager);
    PMW_SetClubControl(ViewSquad, Manager);
    OldManager = PMW_FindManager(ViewSquad);

    PMW_PManagerSetup(Manager, OldManager);
    PMW_ManagerDecisions(Manager);
    PMW_SetUpSponsorship();

    PMW_GetSquad(ViewSquad);

    for (i = 0, j = 0; i < 5; j++) {
        if (PMW_GetShirtNo(Squad[j]) < 11 && PMW_GetShirtNo(Squad[j]) > 0) {
            Cap[i] = Squad[j];
            i++;
        }
    }

    for (i = 0, j = 0; i < 5; j++) {
        if (PMW_GetShirtNo(Squad[j]) < 11 && PMW_GetShirtNo(Squad[j]) > 1 && PMW_GetPositionType(Squad[j]) != PTYPE_KPR) {
            Frk[i] = Squad[j];
            Cor[i] = Squad[j];
            Pen[i] = Squad[j];
            i++;
        }
    }

    ValidateTheDuties(ViewSquad);

    if (GoneFromAppointments == 2) {
        GoneFromAppointments = 0;
        MenuOption = MENU_A_MN1;
        PMW_ClearAppointmentsForManager();

        PMW_SetShirtNo(ViewManager - 1, 0);
        PMW_SetHumanPoachedValue(0);
        PMW_CreateInitialHumanPlayers(ViewSquad);

        PMW_SetContractClause(ViewSquad, 1);
        PMW_SetTrainingClause(ViewSquad, 1);
        PMW_SetFinancialClause(ViewSquad, 1);
        PMW_SetHiringClause(ViewSquad, 1);
        PMW_SetStadiumClause(ViewSquad, 0);
        HourGlass(0);

        InitTraining();

        return 0;
    }

    if (GoneFromAppointments == 1) {
        MenuOption = MENU_A_MN1;

        GoneFromAppointments = 0;
        PMW_CreateInitialHumanPlayers(ViewSquad);
        HourGlass(0);
        PMW_SetContractClause(ViewSquad, 1);
        PMW_SetTrainingClause(ViewSquad, 1);
        PMW_SetFinancialClause(ViewSquad, 1);
        PMW_SetHiringClause(ViewSquad, 1);
        PMW_SetStadiumClause(ViewSquad, 0);

        InitTraining();

        return 0;
    }

    if (PMW_GetReputation(0) < PMW_GetClubReputation(ViewSquad)) {
        SetReputation(0, PMW_GetClubReputation(ViewSquad) * 75 / 100);
    }
    if (PMW_GetReputation(0) < 12) {
        SetReputation(0, 12);
    }

    Penalty_PlayerNo = -1;
    Captain_PlayerNo = -1;
    FreeKick_PlayerNo = -1;
    Corner_PlayerNo = -1;

    PMW_SetShirtNo(ViewManager - 1, 0);
    PMW_SetHumanPoachedValue(0);
    PMW_CreateInitialHumanPlayers(ViewSquad);

    InitTraining();

    HourGlass(0);

    PMW_SetContractClause(ViewSquad, 1);
    PMW_SetTrainingClause(ViewSquad, 1);
    PMW_SetFinancialClause(ViewSquad, 1);
    PMW_SetHiringClause(ViewSquad, 1);
    PMW_SetStadiumClause(ViewSquad, 0);
    return 0;
}

/*
================
Func_PlayerManager

Takes the job as a manager who also plays
================
*/
static short Func_PlayerManager(HOTSPOT_ITEM *HS_Ptr)
{
    PMW_SetPManagerClause(ViewSquad, 1);
    SetUpShit();

    if (GoneFromAppointments == 2) {
        DecideMenu();
        GoneFromAppointments = 0;
    }

    ComeFromJob = 0;
    return MENU_EXIT;
}

/*
================
Func_Manage

Takes the job as a manager only
================
*/
static short Func_Manage(HOTSPOT_ITEM *HS_Ptr)
{
    PMW_SetPManagerClause(ViewSquad, 0);
    SetUpShit();

    if (GoneFromAppointments == 2) {
        DecideMenu();
        GoneFromAppointments = 0;
    }

    ComeFromJob = 0;
    return MENU_EXIT;
}

/*
================
Func_Accept

Accepts the offer of another job. Who does well where he is now gets a question first, and has to press again.
================
*/
static short Func_Accept(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneFromAppointments == 2 && !AcceptJob) {
        if (PMW_FindPositionPercentage(PMW_FindHumanTeam()) > 6 && PMW_FindFormPercentage(PMW_FindHumanTeam()) > 35) {
            AcceptJob = TRUE;
            SetMessage(PMW_FindHumanTeam(), ViewSquad, -1, -1, -1, -1, -1, -1, -1, -1);
            DoWaynesMessageBox(Make_Msg(75), 0, 2, ViewSquad, -1);
            return MENU_REDRAW;
        }
    }

    SetUpShit();

    if (GoneFromAppointments == 2) {
        DecideMenu();
        GoneFromAppointments = 0;
    }

    ComeFromJob = 0;
    PMW_SetHumanSackedValue(0);
    return MENU_EXIT;
}

static DROP_MENU_ITEM Play_Manage[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1688, Func_PlayerManager, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1701, Func_Manage, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM ButtonsForStart[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 82, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, Play_Manage, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 83, Func_Done },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ButtonsForOffer[] = {
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 82, Func_Accept },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 83, Func_Done },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_W_MN1

Sets up the screen that shows a team to somebody who can become its manager: 17 lines of players with their values, and beside them place, standing,
stadium, crowds, money and what is expected of him. The buttons depend on how he came here.
================
*/
void Init_W_MN1(void)
{
    short i;
    short j;
    short Temp;    // our name

    if (IsItNewMenu()) {
        Auto_SetUp_Menus(7);

        HourGlass(1);
        PMW_GetSquad(ViewSquad);
        HourGlass(0);

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        AcceptJob = FALSE;

        if (GoneFromAppointments == 0) {
            TablePtr1 = ButtonsForStart;
        } else {
            TablePtr1 = ButtonsForOffer;
        }

        sprintf(String7, "%s %s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad))), GetTextAddr(1685));
        PCVar1[5] = String7;
        Var1[0] = 1686;

        SquadBookValue = 0;
        for (i = 0; i < 32; i++) {
            if (Squad[i] < 0) {
                break;
            }
            DisplayOrder[i] = Squad[i];
        }
        SquadCount = i;

        for (j = 0; j < SquadCount; j++) {
            for (i = 1; i < SquadCount; i++) {
                if (PMW_GetPositionType(DisplayOrder[i]) < PMW_GetPositionType(DisplayOrder[i - 1])) {
                    Temp = DisplayOrder[i - 1];
                    DisplayOrder[i - 1] = DisplayOrder[i];
                    DisplayOrder[i] = Temp;
                }
            }
        }

        Scroll = 0;
    }

    for (i = 0; i < 17; i++) {
        Var2[i] = DisplayOrder[i + Scroll];
        LVar1[i] = PMW_FindRealValuationByCalculation(Var2[i]);
    }

    Var4[0] = 256;
    DoColour(3, 3);
    sprintf(String1, "%s %s", Number2Str(GetRealLeaguePos(ViewSquad) + 1), GetTextAddr(PMW_GetShortLeagueName(PMW_GetDivision(ViewSquad))));
    PCVar1[0] = String1;
    DoColour(3, 0);

    Var4[1] = 1900;
    DoColour(3, 3);
    sprintf(String2, "%s", Number2Str(PMW_GetClubReputationPosition(ViewSquad) + 1));
    PCVar1[1] = String2;
    DoColour(3, 0);

    Var4[2] = 1349;
    sprintf(String3, "%d", PMW_GetStadCapacity(ViewSquad) * 1000);
    PCVar1[2] = String3;

    Var4[3] = 257;
    if (PMW_GetAvgAttendance(ViewSquad) != 0) {
        sprintf(String4, "%d", PMW_GetAvgAttendance(ViewSquad));
    } else {
        sprintf(String4, "-");
    }
    PCVar1[3] = String4;

    Var4[4] = 1371;
    DoColour(3, 1);
    LoanLimit = PMW_GetSquadValue(ViewSquad);
    LVar3[0] = LoanLimit / 100 * 30;
    sprintf(String9, "%s", Number2Str(LVar3[0]));
    PCVar1[8] = String9;

    sprintf(String5, "%s", Number2Str(PMW_FindClubBudget(ViewSquad)));
    DoColour(3, 0);
    PCVar1[4] = String5;

    Var4[5] = 1901;
    sprintf(String6, "%s", GetTextAddr(PMW_GetExpectations(ViewSquad)));
    PCVar1[6] = String6;

    Var4[6] = 1902;
    for (i = 0; i < 4; i++) {
        Var4[i + 7] = CompetitionTableText[PMW_GetNationBase()] + i;
    }

    Var6[0] = 892;
    LVar2[0] = 0;
    for (i = 0; i < SquadCount; i++) {
        LVar2[0] += PMW_FindRealValuationByCalculation(DisplayOrder[i]);
    }
    if (LVar2[0] > 0) {
        DoColour(3, 1);
        sprintf(String8, "%s", Number2Str(LVar2[0]));
        DoColour(3, 0);
    } else {
        sprintf(String8, "-");
    }
    PCVar1[7] = String8;

    Var6[1] = 836;
}

/*
================
M_MN35LeftSpecial

Prepares the two players in 3D who show the team's kits
================
*/
static void M_MN35LeftSpecial(short x, short y, short w, short h, short tabrow)
{
    if (IsItNewMenu()) {
        InitMenuPolygonPlayers1(x, y, w, h, 0, ViewSquad);
        SetAfterDrawingFn(InitMenuPolygonPlayers2);
    }
}

/*
================
Spin

Draws the next picture of the two players side by side, seen from the front
================
*/
static void Spin(short x, short y, short w, short h, short FrameNum)
{
    static short Frame = 0;

    if (IsItNewMenu()) {
        return;
    }

    Frame = (Frame + 1) % MotionLength;

    DisplayOSMInMenus(x, y, w / 2, h, Frame, 3072.0f, 0);
    DisplayOSMInMenus(x + w / 2, y, w / 2, h, Frame, 3072.0f, 1);
}

/*
================
GoodbyeFromW_MN1

Ends the drawing of the players in 3D when the screen is left
================
*/
static void GoodbyeFromW_MN1(void)
{
    UninitMenuPolygonPlayers();
    UpdateKitTableEntryForDesignedKit();
}

static SPECIAL_ANIMATION TheWorstPlaceInTheWorld = { 2, 180, Spin };

/*
================
Func_ViewFixtures
================
*/
static short Func_ViewFixtures(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN10;
    ComeFromJob = 1;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp

17 lines up the list of players
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (Scroll == 0) {
        return MENU_NOEXIT;
    }

    Scroll -= 17;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

17 lines down the list of players, as far as it goes
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll += 17;
    if (Scroll > SquadCount - 17) {
        Scroll = SquadCount - 17;
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Back without taking the job: to the list of jobs for somebody who came from there, otherwise to the choice of a team
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (GoneFromAppointments == 1) {
        MenuOption = MENU_M_MN25;
        GoneFromAppointments = 0;
        return MENU_EXIT;
    }

    if (GoneFromAppointments == 0) {
        MenuOption = MENU_M_MN5;
    } else {
        PMW_SetHumanPoachedValue(0);

        MenuOption = MENU_M_MN25;
        GoneFromAppointments = 2;
    }

    ComeFromJob = 0;
    return MENU_EXIT;
}

/*
================
ShadedSidePanel1

Draws the panel behind the figures of the team
================
*/
static void ShadedSidePanel1(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x1C0730);
    DoColour(4, 0);
    DoButton(314, 80, 290, 206);
}

static MENU_ITEM Menu_Tab2[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 260, 20 } }, TableShadedBarSpecial, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 0, 1, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_SPECIAL, { { 162, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 220, 2, ALIGN_TOPLEFT, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
DisplayPCVarOne6

Writes what is expected of the manager into a box of several lines
================
*/
static void DisplayPCVarOne6(short x, short y, short w, short h, short tabrow)
{
    XDoTextAddr(x, y, PCVar1[6], 6, w, h);
}

MENU_ITEM Menu_W_MN1[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_W_MN1, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_JobScreen, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, &PCVar1[5], NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 640, 480 } }, ShadedSidePanel1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 34, 80, 260, 340 } }, Draw_OutlineSpecial, NULL },
    { M_TABLE, { { 34, 80, 11, 20 } }, Menu_Tab2, NULL },
    { M_TABLE, { { 34, 80, 17, 20 } }, Menu_Tab1, NULL },
    { M_TEXT_SPTR, { { 332, 88, ALIGN_TOPLEFT, 0 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 332, 108, ALIGN_TOPLEFT, 0 } }, &Var4[1], NULL },
    { M_TEXT_SPTR, { { 332, 128, ALIGN_TOPLEFT, 0 } }, &Var4[2], NULL },
    { M_TEXT_SPTR, { { 332, 148, ALIGN_TOPLEFT, 0 } }, &Var4[3], NULL },
    { M_TEXT_SPTR, { { 332, 168, ALIGN_TOPLEFT, 0 } }, &Var4[4], NULL },
    { M_TEXT_SPTR, { { 332, 188, ALIGN_TOPLEFT, 0 } }, Var6, NULL },
    { M_TEXT_SPTR, { { 332, 208, ALIGN_TOPLEFT, 0 } }, &Var6[1], NULL },
    { M_TEXT_SPTR, { { 454, 227, ALIGN_TOP, 0 } }, &Var4[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_PTR_CPTR, { { 581, 88, ALIGN_TOPRIGHT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 581, 108, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 581, 128, ALIGN_TOPRIGHT, 0 } }, &PCVar1[2], NULL },
    { M_TEXT_PTR_CPTR, { { 581, 148, ALIGN_TOPRIGHT, 0 } }, &PCVar1[3], NULL },
    { M_TEXT_PTR_CPTR, { { 581, 168, ALIGN_TOPRIGHT, 0 } }, &PCVar1[4], NULL },
    { M_TEXT_PTR_CPTR, { { 581, 188, ALIGN_TOPRIGHT, 0 } }, &PCVar1[7], NULL },
    { M_TEXT_PTR_CPTR, { { 581, 208, ALIGN_TOPRIGHT, 0 } }, &PCVar1[8], NULL },
    { M_SPECIAL, { { 324, 247, 260, 40 } }, DisplayPCVarOne6, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 1497, Func_ViewFixtures },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_SPECIAL, { { 309, 290, 290, 138 } }, M_MN35LeftSpecial, NULL },
    { M_ANIMATION, { { 309, 290, 290, 138 } }, &TheWorstPlaceInTheWorld, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromW_MN1, Func_NoExit }
};
