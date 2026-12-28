// menucont.c -- runs the menus of the manager game: the start, the loop over all menus, the calendar and the menus at the top of the screen

#include "common.h"

static void DoCredits(void);
static void PsychoticCowsUnderABloodRedSky(void);
static void TeamBallSpecialDraw(short xpos, short ypos, short width, short height, short frame);
static short DropDown_Init(DROP_MENU_HEADER *DMHPtr);

bool IWentToTheBuySellScreenFromDecideMenu = 0;
short ShowDate = 0;
short DoneContract = 0;
short ComeFromJob = 0;
short ReturningFromIndividualTraining = 0;
static short CutDownDDMenus = 0;
short MenuStackIndex = 0;
short NewMenuCameFrom = 3;
short DrLowruitsMessageLevelHouse = 0;
short MenuOption_TextNumber[][2] = {
    { 89, 42 },
    { 0, -1 },
    { 700, 3 },
    { 29, 7 },
    { 497, 20 },
    { 1314, 26 },
    { 653, 69 },
    { 1497, 8 },
    { 1216, 27 },
    { 1032, 49 },
    { 700, 3 },
    { 252, 18 },
    { 136, 9 },
    { 73, 40 },
    { 1476, 30 },
    { 1690, 36 },
    { 795, 32 },
    { 180, 37 },
    { 1482, 59 },
    { 80, 60 },
    { 1475, 58 },
    { 1817, 12 },
    { 1833, 47 },
    { 1834, 48 },
    { 157, 11 },
    { 1620, -1 },
    { 1621, -1 },
    { 1682, 52 },
    { 167, 21 },
    { 911, -1 },
    { 701, 16 },
    { 426, -1 },
    { 427, -1 },
    { 80, 60 },
    { 2419, 61 },
    { 634, 63 },
    { 591, 64 },
    { 0 }
};
short MenuOption;
short MenuCameFrom;
short ViewSquad;
short ViewManager;
short CurrentDivision;
short ViewPlayer;
short DivisionViewing;
short BuyingTeam;
short GameHomeTeam;
short GameAwayTeam;
short GameCompetition;
char Datestring1[40];
char Datestring2[40];
short Dateicon1;
short Dateicon2;
short PlayerMenu_CameFrom;
short DecideWhatToPlay;
short Leg1;
short SquadMenu_CameFrom;
short MenuStack[6];
short CurrentMenuOption;
short MasterVolume;
short TempViewSquad;
short DecideMenuAfterPlayerContracts;
char TacticDescription[13];
short HumanTacticNumberBackup;
static short TheEnd;
short PlayerInfoMenuOption;
static short TempSlot;
short TitleScreenQuit;
short MouseX;
short MouseY;
long MouseButtons;
short Cunt;
static int TeamBallTeamNo;
static short resettime;

/*
================
DecideMenu

Which menu comes next: the end of the World Cup, a player that is offered, or else the main menu. Most of the others are left from a manager game with
clubs and never come up here, because the functions behind them always give 0: a sacking, a job, contracts, sales. After four weeks without saving
it reminds the player of that.
================
*/
void DecideMenu(void)
{
    long boardbid;
    long teambid;
    short bidresult;
    long FishPrizes;
    static char Temptext[100];
    short division;    // our name
    short days;    // our name

    if (MenuOption == -1) {
        return;
    }

    if (SvenScore > 0) {
        if (PMW_GetWorldCupVictor() == PMW_FindHumanTeam()) {
            DrawMenu_S_MN23();
        }
        MenuOption = MENU_S_MN20;
        return;
    }

    if (PMW_GetDayNo() == 365) {
        ViewSquad = PMW_FindHumanTeam();
        MenuOption = MENU_A_MN1;
        return;
    }

    if (PMW_GetDayNo() == 2) {
        DoneContract = 0;
    }

    if (PMW_GetHumanSackedValue()) {
        ViewManager = PMW_GetHumanSackedValue();
        MenuOption = MENU_M_MN25;
        return;
    }

    if (PMW_GetHumanPoachedValue()) {
        ViewManager = PMW_GetHumanPoachedValue();
        ViewSquad = PMW_GetHumanPoachedTeam();
        MenuOption = MENU_W_MN1;
        GoneFromAppointments = 2;
        return;
    }

    if (MenuOption != MENU_M_MN4) {
        MenuOption = MENU_A_MN1;
    }

    if (PMW_GetJobDate() == PMW_GetDayNo()) {
        if (PMW_GetJobAnswer()) {
            GoneFromAppointments = 2;
            MenuOption = MENU_W_MN1;
            ViewSquad = PMW_GetJobTeam();
            SetMessage(PMW_GetJobTeam(), -1, -1, -1, -1, -1, -1, -1, -1, -1);
            DoWaynesMessageBox(Make_Msg(74), 0, 3, PMW_GetJobTeam(), PMW_FindHumanTeam());
            return;
        }
        SetMessage(PMW_GetJobTeam(), -1, -1, -1, -1, -1, -1, -1, -1, -1);
        DoWaynesMessageBox(Make_Msg(73), 0, 2, PMW_GetJobTeam(), PMW_FindHumanTeam());
    }

    if (PMW_GetHumanAgentAvailableValue() >= 0) {
        PMW_SetClub(PMW_GetHumanAgentAvailableValue(), 1);
        FishPrizes = PMW_FindRealValuationByCalculation(PMW_GetHumanAgentAvailableValue());
        PMW_SetClub(PMW_GetHumanAgentAvailableValue(), 251);
        PMW_GetSquad(PMW_FindHumanTeam());

        if (FishPrizes < PMW_GetBalance(PMW_FindHumanTeam()) / 2 && SquadCount < 32) {
            MenuOption = 67;
            ViewSquad = PMW_FindHumanTeam();
            return;
        }

        PMW_SetHumanAgentAvailableValue(-1);
    }

    if (AnyHumanContracts()) {
        MenuOption = MENU_M_MN20;
        ViewManager = AnyHumanContracts();
        ViewSquad = PMW_FindHumanTeam();
        ViewPlayer = PMW_GetHumanContracts(ViewManager);
        DecideMenuAfterPlayerContracts = 1;
    }

    if (AnyHumanSales() && MenuOption == MENU_A_MN1) {
        ViewManager = AnyHumanSales();
        ViewSquad = PMW_FindHumanTeam();
        ViewPlayer = PMW_FindHumanSales(ViewManager);
        BuyingTeam = PMW_FindHumanSalesTeam(ViewManager);

        if (PMW_GetLoanList(ViewPlayer)) {
            MenuOption = MENU_M_MN22;
        } else {
            MenuOption = MENU_M_MN9;
            boardbid = PMW_FindBoardValuation(ViewPlayer);
            teambid = PMW_NegotiateHumanSalePrice(ViewPlayer, boardbid, 0, BuyingTeam, &bidresult, 0, 0);

            if (teambid < boardbid * 40 / 100) {
                MenuOption = MENU_A_MN1;
                ClearSales(ViewPlayer);
            }

            if (PMW_GetShirtNo(ViewPlayer)) {
                division = PMW_GetDivision(ViewSquad);
                if (PMW_GetDivision(BuyingTeam) - division >= 2) {
                    MenuOption = MENU_A_MN1;
                    ClearSales(ViewPlayer);
                }
            }
        }
    }

    if (PMW_GetDayNo() != FinalDay + 35) {
        IveAlreadyDoneFergiesShit = 0;
    }

    days = PMW_GetDaysSinceLastSave();
    if (days % 7 == 0 && days / 7 >= 4) {
        sprintf(Temptext, GetTextAddr(2024), days / 7);
        DoMessageBox(Temptext, 0);
        ViewSquad = PMW_FindHumanTeam();
        MenuOption = MENU_A_MN1;
    }
}

/*
================
DoMenu

Runs a menu until the player leaves it
================
*/
void DoMenu(MENU_ITEM *Menu)
{
    SetNewMenu(Menu);
    MenuControlFn();
}

/*
================
DoCredits

Shows the five pictures with the credits, each for 450 pictures of the screen. A button ends them all.
================
*/
static void DoCredits(void)
{
    DontCheckConnection = 1;
    DoBackground(B_CREDPR1);
    FinishedDrawing();
    if (!DelayWithInput(450)) {
        DoBackground(B_CREDPR2);
        FinishedDrawing();
        if (!DelayWithInput(450)) {
            DoBackground(B_CREDPR3);
            FinishedDrawing();
            if (!DelayWithInput(450)) {
                DoBackground(B_CREDART);
                FinishedDrawing();
                if (!DelayWithInput(450)) {
                    DoBackground(B_CREDTES);
                    FinishedDrawing();
                    DelayWithInput(450);
                }
            }
        }
    }
    DebounceButtons();
    DontCheckConnection = 0;
}

/*
================
ReloadEverything

Closes the menu system and starts it again
================
*/
void ReloadEverything(void)
{
    EXM_CloseExMenuSystem();
    EXM_InitExMenuSystem();
}

/*
================
PsychoticCowsUnderABloodRedSky

Shows three pictures one after the other, which depend on the language: a publisher, the title, and another company. A button ends each of them.
================
*/
static void PsychoticCowsUnderABloodRedSky(void)
{
    long MouseButtons;
    short WhichBackgrounds = 0;
    short XPos;
    short YPos;
    long Debounce;
    int i;
    short F[5] = { B_AlexF, B_TITGER, B_TITFRE, B_CALCIO, B_TITPor };
    short F3[5] = { B_ANCO, B_ANCOGer, B_ANCO, B_HALI_Ita, B_ANCO };
    short F2[5] = { B_3DOL, B_UBISOFT, B_UBISOFT_French, B_ANCOIta, B_EcoFilm };
    int seconds;    // our name

    if (Main_Lang == NATION_GERMANY) {
        WhichBackgrounds = 1;
    } else if (Main_Lang == NATION_FRANCE) {
        WhichBackgrounds = 2;
    } else if (Main_Lang == NATION_ITALY) {
        WhichBackgrounds = 3;
    } else if (Main_Lang == NATION_PORTUGAL) {
        WhichBackgrounds = 4;
    }

    DoBackground(F2[WhichBackgrounds]);
    FinishedDrawing();
    DontCheckConnection = 1;

    for (i = 0; i < 200; i++) {
        M_VSync();
        DoMouse(&XPos, &YPos, &MouseButtons);
        if (MouseButtons) {
            break;
        }
    }

    Debounce = 1;
    DoBackground(F[WhichBackgrounds]);
    FinishedDrawing();

    seconds = 5;    // guess: a number of seconds. What is proven is that 250 stands in a variable
    for (i = 0; i < seconds * 50; i++) {
        M_VSync();
        DoMouse(&XPos, &YPos, &MouseButtons);
        if (MouseButtons) {
            if (!Debounce) {
                break;
            }
        } else if (Debounce) {
            Debounce = 0;
        }
    }

    DoBackground(F3[WhichBackgrounds]);
    FinishedDrawing();

    for (i = 0; i < 200; i++) {
        M_VSync();
        DoMouse(&XPos, &YPos, &MouseButtons);
        if (MouseButtons) {
            break;
        }
    }

    DontCheckConnection = 0;
}

/*
================
MenuSystem

Shows the pictures at the start, once, and runs the menus. When DoMainMenu() ends, they begin again at MENU_M_MN23.
================
*/
void MenuSystem(void)
{
    while (1) {
        ViewManager = 1;
        MenuOption = MENU_M_MN23;
        MenuCameFrom = MENU_M_MN23;

        ClearShortList();
        ClearHumanBids();
        ClearNegotiateHumanContract();
        ClearNegotiateHumanSales();

        if (!TitleScreenQuit) {
            InsufficientSpaceWarningScreen();
            PsychoticCowsUnderABloodRedSky();
            DoCredits();
            TitleScreenQuit = 1;
        }

        DoMainMenu();
        ReloadEverything();
    }
}

/*
================
ThisIsTheFunctionThatWillChangeTheWorld

Lets the days go by, with their matches. DecideWhatToPlay: 0 is one day, 1 as many as it takes to the player's next match or to a certain day of
the week, while the calendar at the top turns its leaves, and 2 is the day of a match.
================
*/
void ThisIsTheFunctionThatWillChangeTheWorld(void)
{
    short human_comp_fixtures;
    short other_fixtures;
    short DayToMatchDay;

    Cunt = 0;

    if (DecideWhatToPlay == 0) {
        ClearNewsItems();
        GlobalFlags2000.NewSpellOfBusiness = 1;
        DoDay();
        GetNumberOfFixturesToday(&human_comp_fixtures, &other_fixtures);
        GoBackToMainMenu = 0;
        DoMatchdayControlMenu(human_comp_fixtures, other_fixtures);
        if (GoBackToMainMenu == 1) {
            TheEnd = 1;
        }
        PMW_AdvanceDays();
        DecideMenu();
    } else if (DecideWhatToPlay == 1) {
        if (PMW_GetNationBase() == NATION_ITALY) {
            DayToMatchDay = 1;
        } else {
            DayToMatchDay = 0;
        }

        ClearNewsItems();
        GlobalFlags2000.NewSpellOfBusiness = 1;

        do {
            DoDay();
            GetNumberOfFixturesToday(&human_comp_fixtures, &other_fixtures);
            GoBackToMainMenu = 0;
            DoMatchdayControlMenu(human_comp_fixtures, other_fixtures);
            RefreshScreen(&MouseX, &MouseY, &MouseButtons);
            if (GoBackToMainMenu == 1) {
                TheEnd = 1;
            }

            {
                int frame;
                short mouse_x;
                short mouse_y;
                long mouse_buttons;

                PMW_AdvanceDays();
                Auto_SetUp_Menus(2);
                DoFont(2);
                DoBGRestore(640, 0, 175, 42, ALIGN_TOPRIGHT);
                DoTextAddr(570, 20, Datestring1, ALIGN_BOTTOMRIGHT);
                DoTextAddr(570, 18, Datestring2, ALIGN_TOPRIGHT);
                DoFont(1);

                for (frame = 0; frame < 8; frame++) {
                    DoGraphic(578, -16, I_DatePad1 + (frame + 1) % 8, ALIGN_TOPLEFT);
                    DoGraphic(587, -10, PMW_GetDate() + I_DateNum1 - 1, ALIGN_TOPLEFT);
                    FinishedDrawing();
                    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
                    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
                }
            }

            DecideMenu();

            if (MenuOption == MENU_A_MN1) {
                if (PMW_GetDay() == DayToMatchDay) {
                    TheEnd = 1;
                } else {
                    TheEnd = PMW_SwapHumanFixture();
                    if (GoBackToMainMenu == 1) {
                        TheEnd = 1;
                    }
                }

                if (TheEnd) {
                    if (PMW_FindHumanTeam() >= 0) {
                        if (PMW_SwapHumanFixture()) {
                            PMW_LateFitnessTest(PMW_FindHumanTeam());
                        }
                    }
                }
            } else {
                TheEnd = 1;
            }
        } while (TheEnd != 1);
    } else if (DecideWhatToPlay == 2) {
        TheEnd = SwapHumanFixture();
        GetNumberOfFixturesToday(&human_comp_fixtures, &other_fixtures);
        ClearNewsItems();
        GlobalFlags2000.NewSpellOfBusiness = 1;
        DoMatchdayControlMenu(human_comp_fixtures, other_fixtures);
        PMW_AdvanceDays();
        DecideMenu();
    } else {
        MenuOption = -1;
    }
}

/*
================
DelayWithInput

Waits for a number of pictures, or until a button of the pad is pressed. The result is 1 if one was pressed.
================
*/
short DelayWithInput(short FrameDelay)
{
    long KissButt = 0;
    short Temp;
    short Temp2 = 0;

    for (Temp = 0; Temp < FrameDelay && KissButt == 0;) {
        DoMouse(&Temp2, &Temp2, &KissButt);
        Temp++;
        M_VSync();
    }

    if (KissButt) {
        return 1;
    }
    return 0;
}

/*
================
DoMainMenu

Shows one menu after the other. Each one sets MenuOption to the one that follows; -1 ends it.
================
*/
void DoMainMenu(void)
{
    BecauseMenuNavigationIsPants(-1, 0, 3);
    IveJustLoadedANewGame = 1;
    ClearSavedCriteria();
    ClearCriteria(&QuickSearchCriteria[0]);
    ClearCriteria(&QuickSearchCriteria[1]);

    while (MenuOption != -1) {
        switch (MenuOption) {
        case MENU_M_MN23:
            DoMenu(Menu_M_MN23);
            break;
        case MENU_M_MN25:
            DoMenu(Menu_M_MN25);
            break;
        case MENU_M_MN24:
            DoMenu(Menu_M_MN24);
            break;
        case 0:
            HourGlass(1);
            InitManagerGame();
            if (MenuOption != -1) {
                MenuOption = MENU_M_MN16;
            }
            HourGlass(0);
            break;
        case MENU_M_MN0:
            DoMenu(Menu_M_MN0);
            break;
        case 2:
            MenuOption = MENU_M_MN7;
            break;
        case MENU_M_MN4:
            DoMenu(Menu_M_MN4);
            if (GoneToPlayerInfoFromSellingScreen == 1) {
                MenuOption = MENU_M_MN9;
            } else if (GoneToPlayerInfoFromSellingScreen == 2) {
                MenuOption = MENU_M_MN20;
            }
            break;
        case MENU_M_MN5:
            InitialiseHumanTactics();
            DoMenu(Menu_M_MN5);
            if (MenuOption == MENU_M_MN0) {
                ReloadEverything();
            }
            break;
        case MENU_W_MN1:
            DoMenu(Menu_W_MN1);
            if (MenuOption != MENU_M_MN10 && GoneFromAppointments == 2) {
                DecideMenu();
                GoneFromAppointments = 0;
            }
            break;
        case MENU_M_MN7:
            DoMenu(Menu_M_MN7);
            break;
        case MENU_C_MN17:
            DoMenu(Menu_C_MN17);
            break;
        case MENU_C_MN22:
            DoMenu(Menu_C_MN22);
            break;
        case MENU_M_MN10:
            DoMenu(Menu_M_MN10);
            break;
        case MENU_M_MN11:
            DoMenu(Menu_M_MN11);
            break;
        case MENU_M_MN9:
            DoMenu(Menu_M_MN9);
            if (GoneToPlayerInfoFromSellingScreen != 1) {
                DecideMenu();
            }
            break;
        case MENU_M_MN12:
            DoMenu(Menu_M_MN12);
            break;
        case MENU_M_MN13:
            DoMenu(Menu_M_MN13);
            break;
        case MENU_M_MN20:
            DoMenu(Menu_M_MN20);
            if (DecideMenuAfterPlayerContracts) {
                if (!GoneToPlayerInfoFromSellingScreen) {
                    DecideMenu();
                }
            }
            break;
        case MENU_M_MN16:
            DoMenu(Menu_M_MN16);
            if (MenuOption == -1) {
                return;
            }
            PMW_HireAndFire();
            ProcessingTeamNameYPos = 206;
            PMW_ManagerDecisions(0);
            PMW_InitialCoach();
            break;
        case MENU_M_MN19:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_M_MN19);
            break;
        case MENU_M_MN22:
            DoMenu(Menu_M_MN22);
            DecideMenu();
            break;
        case MENU_M_MN30:
        case MENU_M_MN30_2:
        case MENU_M_MN30_3:
            DoMenu(Menu_M_MN30);
            break;
        case 39:
            if (DecideWhatToPlay == 2) {
                Leg1 = 1;
                DoMenu(Menu_M_MN50);
            }
            ThisIsTheFunctionThatWillChangeTheWorld();
            BeenTraining = 0;
            break;
        case 25:
            MatchEventNo = 0;
            PMW_AnyMatchRecording();
            do {
                TheEnd = PMW_PlayDay(&TempSlot);
            } while (TheEnd);
            PMW_AdvanceDays();
            DecideMenu();
            break;
        case MENU_M_MN36:
            DoMenu(Menu_M_MN36);
            break;
        case MENU_J_MN2:
            DoMenu(Menu_J_MN2);
            break;
        case MENU_M_MN17:
            DoMenu(Menu_M_MN17);
            break;
        case MENU_M_MN37:
        case MENU_M_MN37_2:
        case MENU_M_MN37_3:
        case MENU_M_MN37_4:
            DoMenu(Menu_M_MN37);
            break;
        case MENU_M_MN41:
            DoMenu(Menu_M_MN41);
            break;
        case MENU_M_MN42:
            DoMenu(Menu_M_MN42);
            break;
        case MENU_M_MN48:
            DoMenu(Menu_M_MN48);
            break;
        case MENU_S_MN13:
            S_MN13_LoadSaveFlag = S_MN13_LOAD;
            S_MN13_ReturnMenu = 0;
            S_MN13_FileType = FILE_TYPE_GAME;
            DoMenu(Menu_S_MN13);
            break;
        case MENU_S_MN13_2:
            S_MN13_LoadSaveFlag = S_MN13_SAVE;
            S_MN13_ReturnMenu = 0;
            S_MN13_FileType = FILE_TYPE_GAME;
            SaveTheGame();
            DoMenu(Menu_S_MN13);
            break;
        case MENU_S_MN13_3:
            S_MN13_LoadSaveFlag = S_MN13_LOAD;
            S_MN13_ReturnMenu = 0;
            S_MN13_FileType = FILE_TYPE_REPLAY;
            DoMenu(Menu_S_MN13);
            break;
        case 44:
            DecideMenu();
            break;
        case MENU_M_MN14:
        case MENU_M_MN14_2:
            DoMenu(Menu_M_MN14);
            break;
        case MENU_G_MN0:
            DoMenu(Menu_G_MN0);
            SetTheDuties(PMW_FindHumanTeam());
            break;
        case MENU_G_MN1:
            DoMenu(Menu_G_MN1);
            break;
        case MENU_G_MN2:
            DoMenu(Menu_G_MN2);
            break;
        case MENU_G_MN3:
            DoMenu(Menu_G_MN3);
            break;
        case MENU_S_MN0:
            DoMenu(Menu_S_MN0);
            break;
        case MENU_DEBUGMENU5:
            DoMenu(Menu_DebugMenu5);
            break;
        case MENU_M_MN15:
            DoMenu(Menu_M_MN15);
            break;
        case MENU_W_MN1_2:
            DoMenu(Menu_W_MN1);
            break;
        case MENU_M_MN28:
            DoMenu(Menu_M_MN28);
            break;
        case MENU_M_MN31:
            DoMenu(Menu_M_MN31);
            break;
        case 54:
            MenuOption = MENU_A_MN1;
            break;
        case MENU_S_MN7:
            DoMenu(Menu_S_MN7);
            break;
        case MENU_G_MN6:
            DoMenu(Menu_G_MN6);
            break;
        case 62:
            ViewReplay();
            MenuOption = MENU_M_MN23;
            break;
        case MENU_J_MN4:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_J_MN4);
            break;
        case MENU_J_MN6:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_J_MN6);
            break;
        case MENU_J_MN7:
        case MENU_J_MN7_2:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_J_MN7);
            break;
        case MENU_J_MN21:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_J_MN21);
            break;
        case MENU_J_MN28:
            ViewSquad = PMW_FindHumanTeam();
            DoMenu(Menu_J_MN28);
            break;
        case 67:
            DoMenu(Menu_S_MN17);
            DecideMenu();
            break;
        case MENU_S_MN18:
            DoMenu(Menu_S_MN18);
            break;
        case MENU_S_MN20:
            DoMenu(Menu_S_MN20);
            MenuOption = MENU_M_MN23;
            break;
        case MENU_A_MN1:
            ViewManager = 1;
            DoMenu(Menu_A_MN1);
            break;
        case MENU_A_MN2:
            DoMenu(Menu_A_MN2);
            break;
        case 81:
            SetupTrainingGame();
            MenuOption = MENU_A_MN1;
            BeenTraining = 1;
            break;
        case -1:
            break;
        default:
            ExitPrintf("Error: DoMainMenu(): Invalid MenuOption = %d\n", MenuOption);
            break;
        }
    }
}

/*
================
Auto_SetUp_Menus

Makes the upper edge of a menu ready. Flags: with 1 the bar has the colours of the team ViewSquad, with 2 the date is shown, and 4 cuts the menus at
the top of the screen down to the items that are always there (see DropDown_Init).
================
*/
void Auto_SetUp_Menus(short Flags)
{
    if (Flags & 2) {
        sprintf(Datestring1, "%s", GetTextAddr(PMW_GetDay() + 2));
        sprintf(Datestring2, "%s %d", GetTextAddr(PMW_GetMonth() + 9), PMW_GetYear());
        Dateicon1 = I_DatePad1;
        Dateicon2 = PMW_GetDate() + I_DateNum1 - 1;
    } else {
        Datestring1[0] = Datestring2[0] = '\0';
        Dateicon1 = 0;
        Dateicon2 = 0;
    }

    if (Flags & 1) {
        TeamBallInit(ViewSquad);
    } else {
        TeamBallInit(-1);
    }

    if (Flags & 4) {
        CutDownDDMenus = 1;
    } else {
        CutDownDDMenus = 0;
    }
}

/*
================
GetKit1ColForTeam

The number of the first colour of a team's shirt, for the player's own team that of the kit that he has designed
================
*/
short GetKit1ColForTeam(int team)
{
    if (DesignedKits[0].Changed && team == PMW_FindHumanTeam()) {
        return KitTableEntriesForDesignedKits[0].ShirtCols[0];
    }
    return KitTable[team].ShirtCols[0];
}

/*
================
GetKit2ColForTeam

The number of a team's second colour, for the player's own team that of the kit that he has designed
================
*/
short GetKit2ColForTeam(int team)
{
    if (DesignedKits[0].Changed && team == PMW_FindHumanTeam()) {
        return ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(&KitTableEntriesForDesignedKits[0]);
    }
    return ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign(&KitTable[team]);
}

/*
================
TeamBallInit

Which team's colours the bar at the top of a menu has, or -1 for no bar
================
*/
void TeamBallInit(int TeamNo)
{
    TeamBallTeamNo = TeamNo;
    if (IsItNewMenu()) {
        resettime = 0;
    }
}

/*
================
TeamBallSpecialDraw

Draws the bar at the top of a menu in the two colours of the team that TeamBallInit() has set
================
*/
static void TeamBallSpecialDraw(short xpos, short ypos, short width, short height, short frame)
{
    KitBallColoursT item;
    short Col1;    // our name
    short Col2;    // our name
    short R;    // our name
    short G;    // our name
    short B;    // our name
    short R2;    // our name
    short G2;    // our name
    short B2;    // our name

    if (TeamBallTeamNo == -1) {
        return;
    }

    Col1 = GetKit1ColForTeam(TeamBallTeamNo);
    Col2 = GetKit2ColForTeam(TeamBallTeamNo);

    item = KitBallColours2001[Col1];
    R = item.r;
    G = item.g;
    B = item.b;

    item = KitBallColours2001[Col2];
    R2 = item.r;
    G2 = item.g;
    B2 = item.b;

    DoShadedPoly(29, 4, 200, 4, 19, 36, 200, 36, R2, G2, B2, 157, 54, 23, R, G, B, 178, 61, 26);
}

/*
================
Func_GoTo

The function of all items of the menus at the top: goes to the menu that MenuOption_TextNumber[] has for the item's text, or sets what the item stands
for. As the function of a drop-down menu it gives 8 to leave that open and 9 to close it.
================
*/
short Func_GoTo(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *DMIPtr;
    short i;
    extern short MenuOption_TextNumber[][2];    // declared without its size

    DMIPtr = DMHPtr->DMIPtr;
    i = 0;

    while ((MenuOption_TextNumber[i][0] != 0 || MenuOption_TextNumber[i][1] != 0) &&
            MenuOption_TextNumber[i][0] != (short) (int) DMIPtr->TextString) {
        i++;
    }

    if (MenuOption_TextNumber[i][0] == 0 && MenuOption_TextNumber[i][1] == 0) {
        printf(__FILE__ " : Well done - You seem to have picked a menu item thats not listed in "
                "MenuOption_TextNumber[][] - Have you updated it?\n");
        return MENU_DDM_STAY;
    }

    if (DMIPtr->Status != DDMI_INACTIVE) {
        if (MenuOption_TextNumber[i][1] != -1) {
            if (MenuOption != MenuOption_TextNumber[i][1]) {
                MenuOption = MenuOption_TextNumber[i][1];
                if (MenuOption == MENU_M_MN7) {
                    SquadMenu_CameFrom = MENU_A_MN1;
                }
                if (MenuOption == MENU_C_MN17) {
                    MenuCameFrom = MENU_A_MN1;
                }
                return MENU_EXIT;
            }
        } else {
            if ((short) (int) DMIPtr->TextString == 0) {
                static MachineHotspotT hotspotchecktext[3] = {
                    { 392, 296, 140, 30, 248, ALIGN_CENTRE, 0, 0 },
                    { 248, 296, 140, 30, 249, ALIGN_CENTRE, 0, 0 },
                    { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
                };

                if (!DoHotspotBox(GetTextAddr(769), 0, hotspotchecktext)) {
                    return MENU_REDRAW;
                }
                MenuOption = -1;
                return MENU_EXIT;
            }
            if ((short) (int) DMIPtr->TextString == 1620) {
                UseJumpAroundInMenus = 0;
                HighlightJumpAround = 1;
                return MENU_DDM_CLOSE;
            }
            if ((short) (int) DMIPtr->TextString == 1621) {
                UseJumpAroundInMenus = 1;
                HighlightJumpAround = 1;
                return MENU_DDM_CLOSE;
            }
            if ((short) (int) DMIPtr->TextString == 911) {
                if (SoundVolumeOption > 0) {
                    SoundVolumeOption = 0;
                } else {
                    SoundVolumeOption = 10;
                }
                return MENU_DDM_CLOSE;
            }
            if ((short) (int) DMIPtr->TextString == 426) {
                DrLowruitsMessageLevelHouse = 0;
                return MENU_DDM_CLOSE;
            }
            if ((short) (int) DMIPtr->TextString == 427) {
                DrLowruitsMessageLevelHouse = 1;
                return MENU_DDM_CLOSE;
            }
        }
    }

    return MENU_DDM_STAY;
}

/*
================
DropDown_Init

Sets which items of a menu at the top can be chosen and which have a tick, before it is opened
================
*/
static short DropDown_Init(DROP_MENU_HEADER *DMHPtr)
{
    short i;
    short TextNumber;
    short MenuOpt;
    short FinalScrollDay;
    DROP_MENU_ITEM *dmi;    // our name

    if (MenuOption == MENU_S_MN13) {
        MenuOpt = MENU_S_MN13_2;
    } else {
        MenuOpt = MenuOption;
    }

    i = 0;
    while ((MenuOption_TextNumber[i][0] != 0 || MenuOption_TextNumber[i][1] != 0) &&
            MenuOption_TextNumber[i][1] != MenuOpt) {
        i++;
    }

    if (MenuOption_TextNumber[i][1] != MenuOpt) {
        TextNumber = -1;
    } else {
        TextNumber = MenuOption_TextNumber[i][0];
    }

    dmi = DMHPtr->VoidPtr;
    i = 0;
    do {
        if (dmi[i].Type == DDMI_ITEM_IMM || dmi[i].Type == DDMI_ITEM_LPTR) {
            if (CutDownDDMenus) {
                if ((int) dmi[i].TextString == 0 ||
                        (int) dmi[i].TextString == 1620 ||
                        (int) dmi[i].TextString == 1621 ||
                        (int) dmi[i].TextString == 426 ||
                        (int) dmi[i].TextString == 427 ||
                        (int) dmi[i].TextString == 911) {
                    dmi[i].Status = DDMI_ACTIVE;
                } else {
                    dmi[i].Status = DDMI_INACTIVE;
                }
            } else if ((int) dmi[i].TextString == 653 && PMW_GetDayNo() < 367) {
                dmi[i].Status = DDMI_INACTIVE;
            } else {
                dmi[i].Status = DDMI_ACTIVE;
            }

            if ((int) dmi[i].TextString == TextNumber) {
                dmi[i].Status = DDMI_INACTIVE;
            }
        }

        if ((int) dmi[i].TextString == 1620 && !UseJumpAroundInMenus) {
            dmi[i].Status |= DDMI_TICKED;
        }
        if ((int) dmi[i].TextString == 1621 && UseJumpAroundInMenus) {
            dmi[i].Status |= DDMI_TICKED;
        }
        if ((int) dmi[i].TextString == 911 && SoundVolumeOption > 0) {
            dmi[i].Status |= DDMI_TICKED;
        }
        if ((int) dmi[i].TextString == 426) {
            if (DrLowruitsMessageLevelHouse == 0) {
                dmi[i].Status |= DDMI_TICKED;
            }
        }
        if ((int) dmi[i].TextString == 427) {
            if (DrLowruitsMessageLevelHouse == 1) {
                dmi[i].Status |= DDMI_TICKED;
            }
        }

        if ((int) dmi[i].TextString == 1475) {
            dmi[i].Status = DDMI_INACTIVE;
        }
        if ((int) dmi[i].TextString == 1482) {
            dmi[i].Status = DDMI_INACTIVE;
        }

        if ((int) dmi[i].TextString == 701) {
            short loop;

            FinalScrollDay = 0;
            for (loop = 0; loop < MAX_FIXTURES; loop++) {
                if (PMW_GetHomeTeam(loop) == ViewSquad || PMW_GetAwayTeam(loop) == ViewSquad) {
                    if (PMW_GetFixtureDate(loop) > FinalScrollDay) {
                        FinalScrollDay = PMW_GetFixtureDate(loop);
                    }
                }
            }
            if (CutDownDDMenus || PMW_GetDayNo() >= FinalScrollDay - 15) {
                dmi[i].Status = DDMI_INACTIVE;
            } else {
                dmi[i].Status = DDMI_ACTIVE;
            }
        }

        i++;
    } while (dmi[i].Type != DDMI_END);

    return MENU_DDM_STAY;
}

/*
================
TableShadedBarSpecial

Draws the bar behind a line of a table; every second line is darker
================
*/
void TableShadedBarSpecial(short x, short y, short w, short h, short tabrow)
{
    short percent;

    DoColour(2, 0);
    if (tabrow & 1) {
        percent = 25;
    } else {
        percent = 50;
    }
    DoTransFill(x, y, w, h, percent);
}

/*
================
DrawShadedBar

Lays black over a rectangle. At a shading of 100 nothing shows through.
================
*/
void DrawShadedBar(short x, short y, short w, short h, short shading)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, shading);
}

/*
================
Draw_OutlineSpecial

Draws a black frame
================
*/
void Draw_OutlineSpecial(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoBox(x, y, w, h);
}

/*
================
Draw_ShadedBox_OutlineSpecial

Darkens a rectangle and draws a white frame around it
================
*/
void Draw_ShadedBox_OutlineSpecial(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 30);
    DoColour(2, 0xFCFCFC);
    DoBox(x, y, w, h);
}

/*
================
Draw_BottomPanelSpecial

Does nothing
================
*/
void Draw_BottomPanelSpecial(short x, short y, short w, short h, short tabrows)
{
}

/*
================
BecauseMenuNavigationIsPants

Remembers which menus the player came through, so that he can go back. action 0 forgets them, 2 puts new_menu on top, and 1 makes the one on top the
next menu, or the main menu when none is left. There are at most max_levels of them, 3 if that is below 2 and never more than 5.
================
*/
void BecauseMenuNavigationIsPants(short new_menu, short action, short max_levels)
{
    short temp_stack[6];
    short i;
    short j;

    if (max_levels <= 1) {
        max_levels = 3;
    }

    if (action == 1) {
        new_menu = CurrentMenuOption;
    }

    if (new_menu == MENU_A_MN1 || action == 0) {
        for (i = 0; i < 6; i++) {
            MenuStack[i] = -1;
        }
        MenuStackIndex = 0;
    } else {
        for (i = 0; i < 6; i++) {
            temp_stack[i] = -1;
        }

        for (i = 0, j = 0; i < MenuStackIndex; i++) {
            if (MenuStack[i] != new_menu) {
                temp_stack[j] = MenuStack[i];
                j++;
            }
        }

        MenuStackIndex = j;

        for (i = 0; i < 6; i++) {
            MenuStack[i] = temp_stack[i];
        }

        switch (action) {
        case 2:
            if (MenuStackIndex + 1 > max_levels || MenuStackIndex + 1 >= 6) {
                for (i = 1, j = 0; j < MenuStackIndex; i++, j++) {
                    MenuStack[j] = MenuStack[i];
                }
                MenuStackIndex--;
            }

            MenuStack[MenuStackIndex++] = new_menu;
            break;
        case 1:
            if (MenuStackIndex > 0) {
                MenuOption = MenuStack[MenuStackIndex - 1];
            }
            break;
        }
    }

    if (MenuStackIndex <= 0 && action != 0) {
        MenuOption = MENU_A_MN1;
    }
}

DROP_MENU_ITEM DM_MainCommon[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 447, NULL, DropDown_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 89, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1620, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1621, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 911, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, NULL, Func_GoTo, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Auto_SetUp_Menu[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_CPTR, { { 570, 20, ALIGN_BOTTOMRIGHT, 0 } }, Datestring1, NULL },
    { M_TEXT_CPTR, { { 570, 18, ALIGN_TOPRIGHT, 0 } }, Datestring2, NULL },
    { M_ICON_SPTR, { { 578, -16, ALIGN_TOPLEFT, 0 } }, &Dateicon1, NULL },
    { M_ICON_SPTR, { { 587, -10, ALIGN_TOPLEFT, 0 } }, &Dateicon2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { EXMTP_DROPMENU, { { 0, 0, 0, 0 } }, DM_MainCommon, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Auto_SetUp_Menu2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_CPTR, { { 570, 20, ALIGN_BOTTOMRIGHT, 0 } }, Datestring1, NULL },
    { M_TEXT_CPTR, { { 570, 18, ALIGN_TOPRIGHT, 0 } }, Datestring2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
