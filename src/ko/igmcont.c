// igmcont.c -- in-game pause, substitution, performance and penalty shootout menus

#include "common.h"

static EnterGameInfoT *Enter;    // nothing reads it

/*
================
InGameMenusLoop

Runs the in-game menu screens until the player leaves them, then restores the match display. After the tactics screen it rebuilds both teams' match
tactics from the updated formations.
================
*/
void InGameMenusLoop(void)
{
    if (MenuSystemOperational == 0) {
        InitSetOfMenus();
        PM_Init(0);
    }

    PM_StartSetOfMenus();
    Enter = GetEnterInfo();

    while (Football_MenuOption != -1) {
        switch (Football_MenuOption) {
        case 1:
            IGTacticsMenu();

            memcpy(OrigTact, InGameTactics[0], sizeof(OrigTact));
            SetUpPlayerFlags(0);
            ConvertTacticFromManagerToKickoff(0);
            memcpy(OrigTact, InGameTactics[1], sizeof(OrigTact));
            SetUpPlayerFlags(1);
            ConvertTacticFromManagerToKickoff(1);
            break;

        case 2:
            IGPlayerStatsMenu();
            break;

        case 4:
            IGPlayerAbilityStatsMenu();
            break;

        case 5:
            IGGameActionMenu();
            break;

        case 3:
            if (PracticeGroundsFlag == 1) {
                if (Football_SubstitutionsAllowed != 0) {
                    IGSwapMenu();
                } else {
                    Football_MenuOption = 1;
                }
            } else {
                IG_P_PauseMenu();
            }
            break;
        }
    }

    PM_EndSetOfMenus();

    if (PS22001ScannerQWatch == 1) {
        ReinitWatch(1);
    } else if (PS22001ScannerQWatch == 2) {
        ReinitWatch(1);
    } else {
        ReinitScanner();
    }
}

/*
================
InGamePauseMenus

Opens the in-game pause menu without allowing substitutions. Selects the away side if it is human-managed, otherwise the home side.
================
*/
void InGamePauseMenus(void)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();
    if (Info->TeamInfo[1].HumanManaged != OFF) {
        FootballTeam = 1;
    } else {
        FootballTeam = 0;
    }

    Football_MenuOption = 3;
    Football_SubstitutionsAllowed = 0;
    InGameMenusLoop();
}

/*
================
InGameSubstitutionMenus

Opens the in-game substitution menu for Team, starting on the player-swap screen in practice mode and on the tactics screen in a match
================
*/
void InGameSubstitutionMenus(short Team)
{
    FootballTeam = Team;
    if (PracticeGroundsFlag == 1) {
        Football_MenuOption = 3;
    } else {
        Football_MenuOption = 1;
    }

    Football_SubstitutionsAllowed = 1;
    InGameMenusLoop();
}

/*
================
InGamePerformanceMenu

Opens the in-game player performance menu without allowing substitutions. Selects the away side if it is human-managed, otherwise the home side.
================
*/
void InGamePerformanceMenu(void)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();
    if (Info->TeamInfo[1].HumanManaged != OFF) {
        FootballTeam = 1;
    } else {
        FootballTeam = 0;
    }

    Football_MenuOption = 2;
    Football_SubstitutionsAllowed = 0;
    InGameMenusLoop();
}

/*
================
InGameShootoutMenu

Runs the penalty shootout taker selection screen for both sides and restores the match display
================
*/
void InGameShootoutMenu(void)
{
    if (MenuSystemOperational == 0) {
        InitSetOfMenus();
        PM_Init(0);
    }

    PM_StartSetOfMenus();

    FootballTeam = 0;
    IGShootoutMenu();
    FootballTeam = 1;
    IGShootoutMenu();

    PM_EndSetOfMenus();

    if (PS22001ScannerQWatch == 1) {
        ReinitWatch(1);
    } else if (PS22001ScannerQWatch == 2) {
        ReinitWatch(1);
    } else {
        ReinitScanner();
    }
}
