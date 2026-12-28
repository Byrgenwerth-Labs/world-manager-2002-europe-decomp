// s_mn0.c -- the tactics, duties and substitutions menu during a pause in a match

#include "common.h"

void PM_DrawSemiTransGraphic(int XPos, int YPos, PMAlignT Align, int IconNo);
extern long ReturnPlayerType(long type);
extern short Func_Perf(PM_HotspotInfoT *HSInfo);
extern short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
extern short Func_Done(PM_HotspotInfoT *HSInfo);
static short CheckForKeeper(void);
static short CaptainIsOnThePitch(void);
static short PenaltyTakerIsOnThePitch(void);
static short DirectFreeKickTakerIsOnThePitch(void);
static short CornerTakerIsOnThePitch(void);
static short Func_Nothing(PM_HotspotInfoT *HSInfo);
static short Func_ChangeFrk(PM_HotspotInfoT *HSInfo);
static void SwapPlayers(short player1, short player2);
static void PositionPlayer(short player, short new_col, short new_row);
static short Func_SelectFormation(PM_HotspotInfoT *HSInfo);
static short Func_OverlayTactics(PM_HotspotInfoT *HSInfo);
static short Func_SelectStyle(PM_HotspotInfoT *HSInfo);
static short Func_ChangeInstructionsViewing(PM_HotspotInfoT *HSInfo);
static short Func_Confirm(PM_HotspotInfoT *HSInfo);
static short Func_Cancel(PM_HotspotInfoT *HSInfo);
static short Func_SelectPlayer(PM_HotspotInfoT *HSInfo);
static short Func_SelectSub(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCapt(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCnr(PM_HotspotInfoT *HSInfo);
static short Func_ChangePen(PM_HotspotInfoT *HSInfo);
static short Func_AlterTactic(PM_HotspotInfoT *HSInfo);
static void OverlayYourTacticsOnPitch(short X, short Y, short W, short H);
static void S_MN0PlacePlayersOnPitch(short X, short Y, short W, short H);
static void DrawShadedLines(void);
static short Func_WarmUpTheSubs(PM_HotspotInfoT *HSInfo);

SMN0_FlagsT Check;
static char TitleString[200];
static short OverlayTactics;
static short OverlayTeam;
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;
static short CurrentStyle;
static PlayerTacticsT *TacticCreation;
static short PlayerOn;
static short PlayerOff;
static short MakeASub;
static short ChangeCap;
static short ChangeCnr;
static short ChangePen;
static short ChangeFrk;
static short Display;
static short PlayerClickedOnNumber;
static short PressedCol;
static short PressedRow;
static short Button;
static short ResetSelectedPlayer;
static short JustChangedThePlayer;
static short YourTeam;
static short PlayerPositions[15][18];
static short OverlayPositions[15][18];

/*
================
CheckForKeeper

Whether the player's team has a goalkeeper on the pitch; always 1 when looking at the other team
================
*/
static short CheckForKeeper(void)
{
    short player;    // our name

    if (!YourTeam) {
        return TRUE;
    }

    player = Football_GetPlayerInPosition(FootballTeam, 0);
    return Football_IsPlayerOnPitch(FootballTeam, player);
}

/*
================
CaptainIsOnThePitch

Whether the captain of the player's team is on the pitch; always 1 when looking at the other team
================
*/
static short CaptainIsOnThePitch(void)
{
    short i;
    short player;    // our name

    if (!YourTeam) {
        return TRUE;
    }

    for (i = 0; i < 11; i++) {
        player = Football_GetPlayerInPosition(FootballTeam, i);
        if (Football_IsPlayerOnPitch(FootballTeam, player) && Football_IsPlayerCaptain(FootballTeam, player)) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
PenaltyTakerIsOnThePitch

Whether an outfield penalty taker of the player's team is on the pitch; always 1 when looking at the other team
================
*/
static short PenaltyTakerIsOnThePitch(void)
{
    short i;
    short player;    // our name

    if (!YourTeam) {
        return TRUE;
    }

    for (i = 1; i < 11; i++) {
        player = Football_GetPlayerInPosition(FootballTeam, i);
        if (Football_IsPlayerOnPitch(FootballTeam, player) && Football_IsPlayerPenaltyTaker(FootballTeam, player)) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
DirectFreeKickTakerIsOnThePitch

Whether an outfield free-kick taker of the player's team is on the pitch; always 1 when looking at the other team
================
*/
static short DirectFreeKickTakerIsOnThePitch(void)
{
    short i;
    short player;    // our name

    if (!YourTeam) {
        return TRUE;
    }

    for (i = 1; i < 11; i++) {
        player = Football_GetPlayerInPosition(FootballTeam, i);
        if (Football_IsPlayerOnPitch(FootballTeam, player) && Football_IsPlayerDirectFreeKickTaker(FootballTeam, player)) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
CornerTakerIsOnThePitch

Whether an outfield corner taker of the player's team is on the pitch; always 1 when looking at the other team
================
*/
static short CornerTakerIsOnThePitch(void)
{
    short i;
    short player;    // our name

    if (!YourTeam) {
        return TRUE;
    }

    for (i = 1; i < 11; i++) {
        player = Football_GetPlayerInPosition(FootballTeam, i);
        if (Football_IsPlayerOnPitch(FootballTeam, player) && Football_IsPlayerCornerTaker(FootballTeam, player)) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
CheckForFullTeam

Checks that the team has a captain, set-piece takers, a goalkeeper and no unreplaced injured player while substitutions are left. Skips the checks in
a training match, and records the first problem in Check so the menu can warn the player.
================
*/
short CheckForFullTeam(void)
{
    short CrockedPlayers;
    short i;
    short player;    // our name

    GameInfo = GetEnterInfo();

    if (GameInfo->PlayOptions.WindCondition == 1) {
        return TRUE;
    }

    if (!CaptainIsOnThePitch()) {
        Check.Captain = FALSE;
        return FALSE;
    }

    if (!PenaltyTakerIsOnThePitch()) {
        Check.PenTaker = FALSE;
        return FALSE;
    }

    if (!DirectFreeKickTakerIsOnThePitch()) {
        Check.FrkTaker = FALSE;
        return FALSE;
    }

    if (!CornerTakerIsOnThePitch()) {
        Check.CornTaker = FALSE;
        return FALSE;
    }

    if (!CheckForKeeper()) {
        Check.Keeper = FALSE;
        return FALSE;
    }

    CrockedPlayers = 0;
    for (i = 0; i < 11; i++) {
        player = Football_GetPlayerInPosition(FootballTeam, i);
        if (Football_HasPlayerBeenStretcheredOff(FootballTeam, player)) {
            CrockedPlayers++;
        }
    }

    if (CrockedPlayers > 0) {
        if (Football_SubsUsed(FootballTeam) < GameInfo->PlayOptions.NumSubstitutionsAllowed) {
            Check.FullTeam = FALSE;
            return FALSE;
        }
    }

    return TRUE;
}

/*
================
Func_Nothing

Clears the team-check warnings without leaving the menu
================
*/
static short Func_Nothing(PM_HotspotInfoT *HSInfo)
{
    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;
    return PMR_NOEXIT;
}

/*
================
Func_SelectFormation

Steps the team through the eight standard formations and, if the team has one, its custom formation, then applies the new tactic
================
*/
static short Func_SelectFormation(PM_HotspotInfoT *HSInfo)
{
    short Formation;

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    Formation = GameInfo->TeamInfo[FootballTeam].TacticNumber / 5 + 1;
    if (Formation > 8) {
        Formation = 0;
    }

    if (Formation == 8) {
        if (GameInfo->TeamInfo[FootballTeam].TeamTactics[0][1].HoldX == 0 &&
                GameInfo->TeamInfo[FootballTeam].TeamTactics[0][2].HoldX == 0) {
            Formation = 0;
        } else {
            GameInfo->TeamInfo[FootballTeam].TacticNumber = 40;
            Football_SetupTacticData(FootballTeam);
            return PMR_REDRAW;
        }
    }

    GameInfo->TeamInfo[FootballTeam].TacticNumber = CurrentStyle + Formation * 5;
    Football_SetupTacticData(FootballTeam);
    return PMR_REDRAW;
}

/*
================
Func_OverlayTactics

Toggles the overlay of the player's own team on the opponent's pitch diagram
================
*/
static short Func_OverlayTactics(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    OverlayTactics ^= 1;
    return PMR_REDRAW;
}

/*
================
Func_SelectStyle

Steps a standard formation through its five styles, or a custom formation through up to three saved ones, and applies the new tactic
================
*/
static short Func_SelectStyle(PM_HotspotInfoT *HSInfo)
{
    short CustomNum;

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (GameInfo->TeamInfo[FootballTeam].TacticNumber < 40) {
        CurrentStyle++;
        if (CurrentStyle > 4) {
            CurrentStyle = 0;
        }
        GameInfo->TeamInfo[FootballTeam].TacticNumber = CurrentStyle + GameInfo->TeamInfo[FootballTeam].TacticNumber / 5 * 5;
    } else {
        CustomNum = GameInfo->TeamInfo[FootballTeam].TacticNumber - 39;
        if (CustomNum > 2 || (GameInfo->TeamInfo[FootballTeam].TeamTactics[CustomNum][1].HoldX == 0 &&
                GameInfo->TeamInfo[FootballTeam].TeamTactics[CustomNum][2].HoldX == 0)) {
            CustomNum = 0;
        }
        GameInfo->TeamInfo[FootballTeam].TacticNumber = CustomNum + 40;
    }

    Football_SetupTacticData(FootballTeam);
    return PMR_REDRAW;
}

/*
================
Func_ChangeInstructionsViewing

Switches the right-hand player columns between tactical instructions and match figures, except in a training match
================
*/
static short Func_ChangeInstructionsViewing(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (GameInfo->PlayOptions.WindCondition == 1) {
        return PMR_REDRAW;
    }

    if (Display == 2) {
        Display = 0;
    } else {
        Display = 2;
    }

    return PMR_REDRAW;
}

/*
================
Func_Confirm

Carries out the pending substitution and moves the pointer back to the bottom of the screen. Disabled while no substitution is waiting.
================
*/
static short Func_Confirm(PM_HotspotInfoT *HSInfo)
{
    switch (HSInfo->Status) {
    case PMHS_ASK:
        if (MakeASub) {
            return PMR_NOEXIT;
        }
        return PMR_NOHOTSPOT;
    case PMHS_RELEASE:
        if (MakeASub) {
            Football_EffectSubstitution(FootballTeam, PlayerOn, PlayerOff);
            PlayerOff = -1;
            PlayerOn = -1;
            MakeASub = FALSE;
            PM_SetPointerPosition(220, 460);
            return PMR_REDRAW;
        }
        break;
    }

    return PMR_NOEXIT;
}

/*
================
Func_Cancel

Cancels the pending substitution and moves the pointer back to the bottom of the screen. Disabled while no substitution is waiting.
================
*/
static short Func_Cancel(PM_HotspotInfoT *HSInfo)
{
    switch (HSInfo->Status) {
    case PMHS_ASK:
        if (MakeASub) {
            return PMR_NOEXIT;
        }
        return PMR_NOHOTSPOT;
    case PMHS_RELEASE:
        if (MakeASub) {
            PlayerOff = -1;
            PlayerOn = -1;
            MakeASub = FALSE;
            PM_SetPointerPosition(220, 460);
            return PMR_REDRAW;
        }
        break;
    }

    return PMR_NOEXIT;
}

/*
================
Func_SelectPlayer

Swaps two selected starting players, or pairs a player with a chosen substitute for confirmation if he is on the pitch or injured
================
*/
static short Func_SelectPlayer(PM_HotspotInfoT *HSInfo)
{
    short PlayerNumber;

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    PlayerNumber = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
    if (PlayerOff != -1) {
        if (PlayerNumber != PlayerOff) {
            Football_SwapPlayerPositions(FootballTeam, PlayerNumber, PlayerOff);
        }
        PlayerOff = -1;
    } else {
        PlayerOff = PlayerNumber;
        if (PlayerOn != -1) {
            if (Football_IsPlayerOnPitch(FootballTeam, PlayerNumber) || Football_IsPlayerInjured(FootballTeam, PlayerNumber)) {
                MakeASub = TRUE;
                PM_SetPointerPosition(420, 414);
                return PMR_REDRAW;
            } else {
                MakeASub = FALSE;
                PlayerOn = -1;
                PlayerOff = -1;
            }
        } else {
            MakeASub = FALSE;
        }
    }

    return PMR_REDRAW;
}

/*
================
Func_SelectSub

Selects an unused substitute from the bench and, if a player on the pitch or an injured player is already picked, asks to confirm the substitution
================
*/
static short Func_SelectSub(PM_HotspotInfoT *HSInfo)
{
    short PlayerNumber;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (!Football_SubstitutionsAllowed) {
        return PMR_NOEXIT;
    }

    if (HSInfo->ID < GameInfo->PlayOptions.NumAvailableSubs + 11) {
        PlayerNumber = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        if (Football_SubsUsed(FootballTeam) < GameInfo->PlayOptions.NumSubstitutionsAllowed) {
            if (Football_IsPlayerOnBench(FootballTeam, PlayerNumber)) {
                PlayerOn = PlayerNumber;
                if (PlayerOff != -1) {
                    if (Football_IsPlayerOnPitch(FootballTeam, PlayerOff) || Football_IsPlayerInjured(FootballTeam, PlayerOff)) {
                        MakeASub = TRUE;
                        PM_SetPointerPosition(420, 414);
                    } else {
                        MakeASub = FALSE;
                        PlayerOn = -1;
                        PlayerOff = -1;
                    }
                } else {
                    MakeASub = FALSE;
                }
            }
            return PMR_REDRAW;
        }
    }

    return PMR_NOEXIT;
}

/*
================
Func_ChangeCapt

Cycles a player's crossing instruction when viewing instructions, or makes him captain when viewing duties
================
*/
static short Func_ChangeCapt(PM_HotspotInfoT *HSInfo)
{
    short player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (Display == 0) {
        if (TacticCreation[HSInfo->ID].Cross == 0) {
            TacticCreation[HSInfo->ID].Cross = 1;
        } else if (TacticCreation[HSInfo->ID].Cross == 1) {
            TacticCreation[HSInfo->ID].Cross = 2;
        } else {
            TacticCreation[HSInfo->ID].Cross = 0;
        }
    } else if (Display == 1) {
        player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        ChangeCap = FALSE;
        Football_AssignCaptain(FootballTeam, player);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeCnr

Cycles a player's shooting instruction when viewing instructions, or makes him corner taker when viewing duties
================
*/
static short Func_ChangeCnr(PM_HotspotInfoT *HSInfo)
{
    short player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (Display == 0) {
        if (TacticCreation[HSInfo->ID].ShootOnSight == 0) {
            TacticCreation[HSInfo->ID].ShootOnSight = 1;
        } else if (TacticCreation[HSInfo->ID].ShootOnSight == 1) {
            TacticCreation[HSInfo->ID].ShootOnSight = 2;
        } else {
            TacticCreation[HSInfo->ID].ShootOnSight = 0;
        }
    } else if (Display == 1) {
        player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        ChangeCnr = FALSE;
        Football_AssignCornerTaker(FootballTeam, player);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangePen

Toggles a player's long-ball instruction when viewing instructions, or makes him penalty taker when viewing duties
================
*/
static short Func_ChangePen(PM_HotspotInfoT *HSInfo)
{
    short player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (Display == 0) {
        if (TacticCreation[HSInfo->ID].LongBall == 0) {
            TacticCreation[HSInfo->ID].LongBall = 1;
        } else {
            TacticCreation[HSInfo->ID].LongBall = 0;
        }
    } else if (Display == 1) {
        player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        ChangePen = FALSE;
        Football_AssignPenaltyTaker(FootballTeam, player);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeFrk

Clears a player's passing target when viewing instructions, or makes him free-kick taker when viewing duties
================
*/
static short Func_ChangeFrk(PM_HotspotInfoT *HSInfo)
{
    short player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (Display == 0) {
        if (TacticCreation[HSInfo->ID].PlayerToFeed >= 0 || TacticCreation[HSInfo->ID].FeedAreaX >= 0) {
            TacticCreation[HSInfo->ID].PlayerToFeed = -1;
            TacticCreation[HSInfo->ID].FeedAreaX = -1;
            TacticCreation[HSInfo->ID].FeedAreaY = -1;
        }
    } else if (Display == 1) {
        player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        ChangeFrk = FALSE;
        Football_AssignDirectFreeKickTaker(FootballTeam, player);
        Football_AssignFreeKickTaker(FootballTeam, player);
    }

    return PMR_REDRAW;
}

/*
================
SwapPlayers

Swaps two players' places on the pitch grid and exchanges their tactical instructions
================
*/
static void SwapPlayers(short player1, short player2)
{
    short i;
    short j;
    short shirt;
    short shirt2;
    short row_plr1;
    short col_plr1;
    short row_plr2;
    short col_plr2;
    PlayerTacticsT Temp;

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player1) {
                row_plr1 = j;
                col_plr1 = i;
                break;
            }
        }
    }

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player2) {
                row_plr2 = j;
                col_plr2 = i;
                break;
            }
        }
    }

    shirt = Football_GetPlayersPosition(FootballTeam, player1);
    shirt2 = Football_GetPlayersPosition(FootballTeam, player2);

    PlayerPositions[col_plr1][row_plr1] = player2;
    PlayerPositions[col_plr2][row_plr2] = player1;
    Temp = TacticCreation[shirt];
    TacticCreation[shirt] = TacticCreation[shirt2];
    TacticCreation[shirt2] = Temp;

    if (TacticCreation[shirt].PlayerToFeed == shirt) {
        // BUG: clears shirt2's target instead of shirt's, so a swapped player can still be set to feed himself
        TacticCreation[shirt2].PlayerToFeed = -1;
    }
    if (TacticCreation[shirt].PlayerToFeed == shirt2) {
        // BUG: tests shirt's target instead of shirt2's
        TacticCreation[shirt2].PlayerToFeed = -1;
    }
}

/*
================
PositionPlayer

Moves a player on the pitch grid to a new square and updates his tactical holding position
================
*/
static void PositionPlayer(short player, short new_col, short new_row)
{
    short i;
    short j;
    short old_row;
    short old_col;

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player) {
                old_row = j;
                old_col = i;
                break;
            }
        }
    }

    PlayerPositions[new_col][new_row] = player;
    PlayerPositions[old_col][old_row] = -1;

    i = Football_GetPlayersPosition(FootballTeam, player);
    if (i < 1 || i > 11) {
        ExitPrintf("Dodgy position %d in s_mn0:PositionPlayer()\n", i);
    }

    TacticCreation[i].HoldX = new_col;
    TacticCreation[i].HoldY = new_row;
}

/*
================
Func_AlterTactic

Handles clicks and drags on the pitch grid to move or swap players, set or clear their attacking and defensive runs,
and assign or clear passing targets
================
*/
static short Func_AlterTactic(PM_HotspotInfoT *HSInfo)
{
    int16 X;
    int16 Y;
    short CurrentCol;
    short CurrentRow;
    short player;
    short target;    // our name

    if (HSInfo->Status < PMHS_PRESS) {
        return PMR_NOEXIT;
    }

    switch (HSInfo->Status) {
    case PMHS_PRESS:
    case PMHS_RELEASE:
        Check.Captain = TRUE;
        Check.PenTaker = TRUE;
        Check.FrkTaker = TRUE;
        Check.CornTaker = TRUE;
        Check.FullTeam = TRUE;
        Check.Keeper = TRUE;

        if (!YourTeam) {
            return PMR_NOEXIT;
        }

        PM_GetPointerPosition(&X, &Y);

        CurrentCol = (X - 410) / 14;
        CurrentRow = 17 - (Y - 64) / 16;

        if (HSInfo->Status == PMHS_PRESS) {
            PressedCol = CurrentCol;
            PressedRow = CurrentRow;
            Button = PM_GetButtons();
        }

        if (Button == 1) {
            if (PressedCol == CurrentCol && PressedRow == CurrentRow) {
                if (PlayerClickedOnNumber == -1) {
                    if (PlayerPositions[CurrentCol][CurrentRow] != -1 && JustChangedThePlayer != TRUE) {
                        PlayerClickedOnNumber = PlayerPositions[CurrentCol][CurrentRow];
                        ResetSelectedPlayer = FALSE;
                        JustChangedThePlayer = FALSE;
                        return PMR_REDRAW;
                    } else {
                        JustChangedThePlayer = FALSE;
                        for (player = 1; player < 11; player++) {
                            if (TacticCreation[player].RunToX == PressedCol && TacticCreation[player].RunToY == PressedRow) {
                                TacticCreation[player].RunToX = -1;
                                TacticCreation[player].RunToY = -1;
                            }
                            if (TacticCreation[player].DefRunToX == PressedCol && TacticCreation[player].DefRunToY == PressedRow) {
                                TacticCreation[player].DefRunToX = -1;
                                TacticCreation[player].DefRunToY = -1;
                            }
                        }
                        PlayerClickedOnNumber = -1;
                        return PMR_REDRAW;
                    }
                } else {
                    target = PlayerPositions[CurrentCol][CurrentRow];
                    if (ResetSelectedPlayer == TRUE) {
                        if (target == -1) {
                            PositionPlayer(PlayerClickedOnNumber, CurrentCol, CurrentRow);
                        } else {
                            SwapPlayers(PlayerClickedOnNumber, PlayerPositions[CurrentCol][CurrentRow]);
                        }
                        PlayerClickedOnNumber = -1;
                        JustChangedThePlayer = TRUE;
                    } else {
                        ResetSelectedPlayer = TRUE;
                    }
                    return PMR_REDRAW;
                }
            } else {
                if (PlayerPositions[PressedCol][PressedRow] != -1) {
                    if (PressedRow >= CurrentRow) {
                        player = Football_GetPlayersPosition(FootballTeam, PlayerPositions[PressedCol][PressedRow]);
                        TacticCreation[player].RunToX = CurrentCol;
                        TacticCreation[player].RunToY = CurrentRow;
                        PlayerClickedOnNumber = -1;
                    } else {
                        player = Football_GetPlayersPosition(FootballTeam, PlayerPositions[PressedCol][PressedRow]);
                        TacticCreation[player].DefRunToX = CurrentCol;
                        TacticCreation[player].DefRunToY = CurrentRow;
                        PlayerClickedOnNumber = -1;
                    }
                    return PMR_REDRAW;
                }
            }
        } else {
            if (Button == 2) {
                if (PressedCol != -1 && (PressedCol != CurrentCol || PressedRow != CurrentRow) &&
                        PlayerPositions[PressedCol][PressedRow] != -1) {
                    player = Football_GetPlayersPosition(FootballTeam, PlayerPositions[PressedCol][PressedRow]);
                    if (PlayerPositions[CurrentCol][CurrentRow] == -1) {
                        TacticCreation[player].FeedAreaX = CurrentCol;
                        TacticCreation[player].FeedAreaY = CurrentRow;
                    } else {
                        TacticCreation[player].PlayerToFeed = Football_GetPlayersPosition(FootballTeam,
                                PlayerPositions[CurrentCol][CurrentRow]);
                    }
                    return PMR_REDRAW;
                } else {
                    if (PressedRow == CurrentRow && PressedCol == CurrentCol &&
                            PlayerPositions[PressedCol][PressedRow] != -1) {
                        player = Football_GetPlayersPosition(FootballTeam, PlayerPositions[PressedCol][PressedRow]);
                        TacticCreation[player].PlayerToFeed = -1;
                        TacticCreation[player].FeedAreaX = -1;
                        TacticCreation[player].FeedAreaY = -1;
                        return PMR_REDRAW;
                    }
                }
            }
        }
        break;
    }

    return PMR_NOEXIT;
}

/*
================
OverlayYourTacticsOnPitch

Draws the overlaid team's players and shirt numbers semi-transparently on the pitch diagram when the overlay is switched on
================
*/
static void OverlayYourTacticsOnPitch(short X, short Y, short W, short H)
{
    short col;
    short row;
    short IconX;    // our name
    short IconY;    // our name
    short type;    // our name

    if (OverlayTactics == TRUE) {
        for (col = 0; col < 15; col++) {
            for (row = 0; row < 18; row++) {
                if (OverlayPositions[col][row] != -1) {
                    IconX = col * 14 + 417;
                    IconY = row * 16 + 77;

                    type = GameInfo->TeamInfo[FootballTeam].PlayerInfo[OverlayPositions[col][row]].PlayerType;    // nothing reads it

                    PM_DrawSemiTransGraphic(IconX, IconY, PM_CENTRE | PM_MIDDLE, 22);
                    PM_SetFontColour(2);
                    PM_DrawNumber(IconX, IconY, PM_CENTRE | PM_MIDDLE,
                            GameInfo->TeamInfo[FootballTeam].PlayerInfo[OverlayPositions[col][row]].Stats.Shirt);
                    PM_SetFontColour(0);
                }
            }
        }
    }
}

/*
================
S_MN0PlacePlayersOnPitch

Draws the team's players, shirt numbers and, for the player's own team, their run and passing arrows on the pitch diagram
================
*/
static void S_MN0PlacePlayersOnPitch(short X, short Y, short W, short H)
{
    short col;
    short row;
    short IconX;
    short IconY;
    short icon;
    short TacticalPosition;
    short PassToX;
    short PassToY;
    short BallX;
    short BallY;
    short type;    // our name
    short RunToX;    // our name
    short RunToY;    // our name
    short DefRunToX;    // our name
    short DefRunToY;    // our name

    for (col = 0; col < 15; col++) {
        for (row = 0; row < 18; row++) {
            if (PlayerPositions[col][row] != -1) {
                IconX = col * 14 + 417;
                IconY = (17 - row) * 16 + 72;

                type = GameInfo->TeamInfo[FootballTeam].PlayerInfo[PlayerPositions[col][row]].PlayerType;

                switch (ReturnPlayerType(type)) {
                case PTYPE_KPR:
                    icon = 18;
                    break;
                case PTYPE_DEF:
                    icon = 19;
                    break;
                case PTYPE_MID:
                    icon = 20;
                    break;
                case PTYPE_FWD:
                    icon = 21;
                    break;
                default:
                    icon = 0;
                    break;
                }

                if (YourTeam) {
                    TacticalPosition = Football_GetPlayersPosition(FootballTeam, PlayerPositions[col][row]);

                    RunToX = TacticCreation[TacticalPosition].RunToX;
                    RunToY = TacticCreation[TacticalPosition].RunToY;
                    if (RunToX != -1) {
                        RunToX = RunToX * 14 + 417;
                        RunToY = (17 - RunToY) * 16 + 72;
                        DoArrow(IconX, IconY, RunToX - IconX, RunToY - IconY, 0);
                    }

                    DefRunToX = TacticCreation[TacticalPosition].DefRunToX;
                    DefRunToY = TacticCreation[TacticalPosition].DefRunToY;
                    if (DefRunToX != -1) {
                        DefRunToX = DefRunToX * 14 + 417;
                        DefRunToY = (17 - DefRunToY) * 16 + 72;
                        DoArrow(IconX, IconY, DefRunToX - IconX, DefRunToY - IconY, 0);
                    }

                    if (TacticCreation[TacticalPosition].PlayerToFeed >= 0 && Football_IsPlayerOnPitch(FootballTeam,
                            Football_GetPlayerInPosition(FootballTeam, TacticCreation[TacticalPosition].PlayerToFeed))) {
                        PassToX = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldX;
                        PassToY = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldY;
                        PassToX = PassToX * 14 + 417;
                        PassToY = (17 - PassToY) * 16 + 72;
                        BallX = PassToX + (IconX - PassToX) / 2;
                        BallY = PassToY + (IconY - PassToY) / 2;
                        DoArrow(IconX, IconY, PassToX - IconX, PassToY - IconY, 0);
                        PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 1);
                        if (GameInfo->PlayOptions.WindCondition != 1) {
                            PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 17);
                        }
                    } else if (TacticCreation[TacticalPosition].FeedAreaX >= 0) {
                        PassToY = TacticCreation[TacticalPosition].FeedAreaY;
                        PassToX = TacticCreation[TacticalPosition].FeedAreaX * 14 + 417;
                        PassToY = (17 - PassToY) * 16 + 72;
                        BallX = PassToX + (IconX - PassToX) / 2;
                        BallY = PassToY + (IconY - PassToY) / 2;
                        DoArrow(IconX, IconY, PassToX - IconX, PassToY - IconY, 0);
                        PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 1);
                        if (GameInfo->PlayOptions.WindCondition != 1) {
                            PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 17);
                        }
                    }
                }

                PM_DrawGraphic(IconX, IconY, PM_CENTRE | PM_MIDDLE, icon);
                PM_SetFontColour(2);
                if (PlayerPositions[col][row] == PlayerClickedOnNumber) {
                    PM_SetFontColour(8);
                }
                PM_DrawNumber(IconX, IconY, PM_CENTRE | PM_MIDDLE,
                        GameInfo->TeamInfo[FootballTeam].PlayerInfo[PlayerPositions[col][row]].Stats.Shirt);
                PM_SetFontColour(0);
            }
        }
    }
}

/*
================
DrawShadedLines

Draws alternating shaded bars behind the middle columns of the player list
================
*/
static void DrawShadedLines(void)
{
    short i;
    short style = PM_BTN_BLACK50PANEL;

    GameInfo = GetEnterInfo();

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        if ((!Football_SubstitutionsAllowed && i >= 11 && YourTeam) || (GameInfo->PlayOptions.WindCondition == 1 && i >= 11)) {
            break;
        }

        PM_DrawButton(172, i * 20 + 90, 100, 20, style);
        if (style == PM_BTN_BLACK50PANEL) {
            style = PM_BTN_TRANSPARENT;
        } else {
            style = PM_BTN_BLACK50PANEL;
        }
    }
}

/*
================
Func_WarmUpTheSubs

Queues a substitution request for the player's team and leaves the menu when the team is valid and substitutions are not yet open
================
*/
static short Func_WarmUpTheSubs(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Check.Captain = TRUE;
    Check.PenTaker = TRUE;
    Check.FrkTaker = TRUE;
    Check.CornTaker = TRUE;
    Check.FullTeam = TRUE;
    Check.Keeper = TRUE;

    if (HSInfo->Status != PMHS_RELEASE || Football_SubstitutionsAllowed || !YourTeam || !CheckForFullTeam()) {
        return PMR_NOEXIT;
    }

    Football_AwaitingSubstitution[FootballTeam] = TRUE;
    Football_MenuOption = -1;
    return PMR_EXIT;
}

PM_MenuItemT MenuS_MN0[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var26[2], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 20, 330, 367, 20, &Var1[13], Func_WarmUpTheSubs },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawShadedLines, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var13, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, Var27, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 90, 150, 20, Var2, Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 90, 20, 20, Var3, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 90, 110, 20, PCVar1, NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 90, 1, 1, Var4, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 90, 20, 20, Var5, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 90, 20, 20, PCVar2, NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 90, 6, 10, Var6, NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 90, 6, 10, Var7, NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[16], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 90, 42, 20, Var18, Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 90, 42, 20, Var19, Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 90, 42, 20, Var20, Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[1], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[1], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 110, 150, 20, &Var2[1], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 110, 20, 20, &Var3[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 110, 110, 20, &PCVar1[1], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 110, 1, 1, &Var4[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 110, 20, 20, &Var5[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 110, 20, 20, &PCVar2[1], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 110, 6, 10, &Var6[1], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 110, 6, 10, &Var7[1], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[17], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 110, 42, 20, &Var18[1], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 110, 42, 20, &Var19[1], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 110, 42, 20, &Var20[1], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[2], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[2], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 130, 150, 20, &Var2[2], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 130, 20, 20, &Var3[2], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 130, 110, 20, &PCVar1[2], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 130, 1, 1, &Var4[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 130, 20, 20, &Var5[2], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 130, 20, 20, &PCVar2[2], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 130, 6, 10, &Var6[2], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 130, 6, 10, &Var7[2], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[18], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 130, 42, 20, &Var18[2], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 130, 42, 20, &Var19[2], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 130, 42, 20, &Var20[2], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[3], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[3], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 150, 150, 20, &Var2[3], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 150, 20, 20, &Var3[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 150, 110, 20, &PCVar1[3], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 150, 1, 1, &Var4[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 150, 20, 20, &Var5[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 150, 20, 20, &PCVar2[3], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 150, 6, 10, &Var6[3], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 150, 6, 10, &Var7[3], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[19], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 150, 42, 20, &Var18[3], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 150, 42, 20, &Var19[3], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 150, 42, 20, &Var20[3], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[4], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[4], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 170, 150, 20, &Var2[4], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 170, 20, 20, &Var3[4], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 170, 110, 20, &PCVar1[4], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 170, 1, 1, &Var4[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 170, 20, 20, &Var5[4], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 170, 20, 20, &PCVar2[4], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 170, 6, 10, &Var6[4], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 170, 6, 10, &Var7[4], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[20], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 170, 42, 20, &Var18[4], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 170, 42, 20, &Var19[4], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 170, 42, 20, &Var20[4], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[5], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[5], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 190, 150, 20, &Var2[5], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 190, 20, 20, &Var3[5], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 190, 110, 20, &PCVar1[5], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 190, 1, 1, &Var4[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 190, 20, 20, &Var5[5], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 190, 20, 20, &PCVar2[5], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 190, 6, 10, &Var6[5], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 190, 6, 10, &Var7[5], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[21], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 190, 42, 20, &Var18[5], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 190, 42, 20, &Var19[5], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 190, 42, 20, &Var20[5], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[6], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[6], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 210, 150, 20, &Var2[6], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 210, 20, 20, &Var3[6], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 210, 110, 20, &PCVar1[6], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 210, 1, 1, &Var4[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 210, 20, 20, &Var5[6], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 210, 20, 20, &PCVar2[6], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 210, 6, 10, &Var6[6], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 210, 6, 10, &Var7[6], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[22], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 210, 42, 20, &Var18[6], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 210, 42, 20, &Var19[6], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 210, 42, 20, &Var20[6], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[7], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[7], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 230, 150, 20, &Var2[7], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 230, 20, 20, &Var3[7], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 230, 110, 20, &PCVar1[7], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 230, 1, 1, &Var4[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 230, 20, 20, &Var5[7], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 230, 20, 20, &PCVar2[7], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 230, 6, 10, &Var6[7], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 230, 6, 10, &Var7[7], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[23], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 230, 42, 20, &Var18[7], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 230, 42, 20, &Var19[7], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 230, 42, 20, &Var20[7], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[8], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[8], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 250, 150, 20, &Var2[8], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 250, 20, 20, &Var3[8], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 250, 110, 20, &PCVar1[8], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 250, 1, 1, &Var4[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 250, 20, 20, &Var5[8], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 250, 20, 20, &PCVar2[8], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 250, 6, 10, &Var6[8], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 250, 6, 10, &Var7[8], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[24], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 250, 42, 20, &Var18[8], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 250, 42, 20, &Var19[8], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 250, 42, 20, &Var20[8], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[9], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[9], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 270, 150, 20, &Var2[9], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 270, 20, 20, &Var3[9], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 270, 110, 20, &PCVar1[9], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 270, 1, 1, &Var4[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 270, 20, 20, &Var5[9], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 270, 20, 20, &PCVar2[9], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 270, 6, 10, &Var6[9], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 270, 6, 10, &Var7[9], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[25], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 270, 42, 20, &Var18[9], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 270, 42, 20, &Var19[9], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 270, 42, 20, &Var20[9], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[10], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[10], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 290, 150, 20, &Var2[10], Func_SelectPlayer },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 290, 20, 20, &Var3[10], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 290, 110, 20, &PCVar1[10], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 290, 1, 1, &Var4[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 290, 20, 20, &Var5[10], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 290, 20, 20, &PCVar2[10], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 290, 6, 10, &Var6[10], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 290, 6, 10, &Var7[10], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[26], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 290, 42, 20, &Var18[10], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 290, 42, 20, &Var19[10], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 290, 42, 20, &Var20[10], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[11], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[11], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 310, 150, 20, &Var2[11], Func_SelectSub },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 310, 20, 20, &Var3[11], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 310, 110, 20, &PCVar1[11], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 310, 1, 1, &Var4[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 310, 20, 20, &Var5[11], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 310, 20, 20, &PCVar2[11], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 310, 6, 10, &Var6[11], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 310, 6, 10, &Var7[11], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[27], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 310, 42, 20, &Var18[11], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 310, 42, 20, &Var19[11], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 310, 42, 20, &Var20[11], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[12], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[12], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 330, 150, 20, &Var2[12], Func_SelectSub },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 330, 20, 20, &Var3[12], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 330, 110, 20, &PCVar1[12], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 330, 1, 1, &Var4[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 330, 20, 20, &Var5[12], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 330, 20, 20, &PCVar2[12], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 330, 6, 10, &Var6[12], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 330, 6, 10, &Var7[12], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[28], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 330, 42, 20, &Var18[12], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 330, 42, 20, &Var19[12], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 330, 42, 20, &Var20[12], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[13], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[13], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 350, 150, 20, &Var2[13], Func_SelectSub },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 350, 20, 20, &Var3[13], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 350, 110, 20, &PCVar1[13], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 350, 1, 1, &Var4[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 350, 20, 20, &Var5[13], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 350, 20, 20, &PCVar2[13], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 350, 6, 10, &Var6[13], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 350, 6, 10, &Var7[13], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[29], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 350, 42, 20, &Var18[13], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 350, 42, 20, &Var19[13], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 350, 42, 20, &Var20[13], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[14], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[14], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 370, 150, 20, &Var2[14], Func_SelectSub },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 370, 20, 20, &Var3[14], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 370, 110, 20, &PCVar1[14], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 370, 1, 1, &Var4[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 370, 20, 20, &Var5[14], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 370, 20, 20, &PCVar2[14], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 370, 6, 10, &Var6[14], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 370, 6, 10, &Var7[14], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[30], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 370, 42, 20, &Var18[14], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 370, 42, 20, &Var19[14], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 370, 42, 20, &Var20[14], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var13[15], NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[15], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 20, 390, 150, 20, &Var2[15], Func_SelectSub },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 24, 390, 20, 20, &Var3[15], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 390, 110, 20, &PCVar1[15], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 176, 390, 1, 1, &Var4[15], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 208, 390, 20, 20, &Var5[15], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 238, 390, 20, 20, &PCVar2[15], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 256, 390, 6, 10, &Var6[15], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 259, 390, 6, 10, &Var7[15], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var27[31], NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 271, 390, 42, 20, &Var18[15], Func_ChangeCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 313, 390, 42, 20, &Var19[15], Func_ChangeCnr },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 355, 390, 42, 20, &Var20[15], Func_ChangePen },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_TOP), NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var27[11], NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 271, 90, 42, 20, Var22, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 110, 42, 20, &Var22[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 130, 42, 20, &Var22[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 150, 42, 20, &Var22[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 170, 42, 20, &Var22[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 190, 42, 20, &Var22[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 210, 42, 20, &Var22[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 230, 42, 20, &Var22[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 250, 42, 20, &Var22[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 270, 42, 20, &Var22[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 290, 42, 20, &Var22[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 310, 42, 20, &Var22[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 330, 42, 20, &Var22[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 350, 42, 20, &Var22[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 370, 42, 20, &Var22[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 271, 390, 42, 20, &Var22[15], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 313, 90, 42, 20, Var23, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 110, 42, 20, &Var23[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 130, 42, 20, &Var23[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 150, 42, 20, &Var23[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 170, 42, 20, &Var23[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 190, 42, 20, &Var23[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 210, 42, 20, &Var23[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 230, 42, 20, &Var23[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 250, 42, 20, &Var23[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 270, 42, 20, &Var23[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 290, 42, 20, &Var23[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 310, 42, 20, &Var23[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 330, 42, 20, &Var23[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 350, 42, 20, &Var23[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 370, 42, 20, &Var23[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 313, 390, 42, 20, &Var23[15], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 355, 90, 42, 20, Var24, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 110, 42, 20, &Var24[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 130, 42, 20, &Var24[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 150, 42, 20, &Var24[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 170, 42, 20, &Var24[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 190, 42, 20, &Var24[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 210, 42, 20, &Var24[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 230, 42, 20, &Var24[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 250, 42, 20, &Var24[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 270, 42, 20, &Var24[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 290, 42, 20, &Var24[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 310, 42, 20, &Var24[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 330, 42, 20, &Var24[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 350, 42, 20, &Var24[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 370, 42, 20, &Var24[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 355, 390, 42, 20, &Var24[15], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 410, 64, 200, 300, S_MN0PlacePlayersOnPitch, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 410, 64, 200, 300, OverlayYourTacticsOnPitch, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, Var27, NULL },
    { 8, PMD_NONE, 15, 410, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 64, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 80, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 96, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 112, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 128, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 144, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 160, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 176, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 192, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 208, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 224, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 240, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 256, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 272, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 288, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 304, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 320, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 410, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 424, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 438, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 452, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 466, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 480, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 494, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 508, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 522, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 536, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 550, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 564, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 578, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 592, 336, 14, 16, NULL, Func_AlterTactic },
    { 8, PMD_NONE, 15, 606, 336, 14, 16, NULL, Func_AlterTactic },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var26[3], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[15], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 410, 364, 100, 20, &Var1[4], Func_SelectFormation },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 514, 364, 100, 20, &Var1[6], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[9], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 514, 364, 100, 20, &Var1[5], Func_SelectStyle },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 269, 64, 128, 20, &Var1[7], Func_ChangeInstructionsViewing },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var1, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 70, 404, 300, 20, PCVar3, NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 410, 404, 100, 20, &Var1[1], Func_Confirm },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 514, 404, 100, 20, &Var1[2], Func_Cancel },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[11], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 100, 404, 400, 20, &Var1[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 18, 1, 1, &PCVar3[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 44, 72, 1, 1, &PCVar3[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, &Var1[24], NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[25], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 410, 364, 210, 20, &Var1[26], Func_OverlayTactics },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_SOLID, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[18], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 20, 420, 200, 20, &Var1[49], Func_HomeTactics },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[19], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 420, 200, 20, (void *) 1836, Func_GameAction },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[20], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 420, 420, 200, 20, &Var1[48], Func_AwayTactics },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 440, 200, 20, (void *) 1205, Func_PlayerStats },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[21], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 440, 200, 20, (void *) 2509, Func_Overview },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[22], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 420, 440, 200, 20, (void *) 1490, Func_Perf },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[23], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 460, 600, 20, (void *) 75, Func_Done },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};
