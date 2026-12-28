// s_mn6.c -- the pause menu for tactics, duties, marking and match data

#include "common.h"

static void ChangeCapt(short Index);
static void ChangeCorn(short Index);
static void ChangePenalty(short Index);
static void ChangeFreekick(short Index);
static void SelectPlayerForMarking(short Player);
static void SelectPlayerToBeMarked(short Player);
static void SwapPlayers(short player1, short player2);
static void PositionPlayer(short player, short new_col, short new_row);
static short Func_AlterTactic(PM_HotspotInfoT *HSInfo);
static short Func_ChangeToMarking(PM_HotspotInfoT *HSInfo);
static short Func_ChangeToTactics(PM_HotspotInfoT *HSInfo);
static short Func_ChangeDisplayToData(PM_HotspotInfoT *HSInfo);
static short Func_ChangeDisplayToDuties(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCapt1(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCorn1(PM_HotspotInfoT *HSInfo);
static short Func_ChangePenalty1(PM_HotspotInfoT *HSInfo);
static short Func_ChangeFreekick1(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCapt2(PM_HotspotInfoT *HSInfo);
static short Func_ChangeCorn2(PM_HotspotInfoT *HSInfo);
static short Func_ChangePenalty2(PM_HotspotInfoT *HSInfo);
static short Func_ChangeFreekick2(PM_HotspotInfoT *HSInfo);
static short Func_FindHomeName(PM_HotspotInfoT *HSInfo);
static short Func_FindAwayName(PM_HotspotInfoT *HSInfo);
static short Func_Done(PM_HotspotInfoT *HSInfo);
static short Func_HomeTacticsOnOff(PM_HotspotInfoT *HSInfo);
static short Func_AwayTacticsOnOff(PM_HotspotInfoT *HSInfo);
static void S_MN6PlacePlayersOnPitch(short X, short Y, short W, short H);

static short PlayerClickedOnNumber;
static short PressedCol;
static short PressedRow;
static short Button;
static short JustChangedThePlayer;
static short ResetSelectedPlayer;
static short PlayerMarking;
static short PlayerToMark;
static short PlayerPositions[15][18];
static short PlayerPositions2[15][18];
static EnterGameInfoT *GameInfo;
static PlayerTacticsT *TacticCreation;
static short ThereTeam;
static short YourTeam;
static short ShowHomeTeam;
static short ShowAwayTeam;
static short ShowHomeName;
static short ShowAwayName;
static short Display;

/*
================
Func_ChangeToMarking

Switches the menu to the man-to-man marking view
================
*/
static short Func_ChangeToMarking(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Display = 2;
    return PMR_REDRAW;
}

/*
================
Func_ChangeToTactics

Switches the menu to the tactics view
================
*/
static short Func_ChangeToTactics(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Display = 0;
    return PMR_REDRAW;
}

/*
================
Func_ChangeDisplayToData

Switches the menu to the match data view
================
*/
static short Func_ChangeDisplayToData(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Display = 3;
    return PMR_REDRAW;
}

/*
================
Func_ChangeDisplayToDuties

Switches the menu to the duties view
================
*/
static short Func_ChangeDisplayToDuties(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Display = 1;
    return PMR_REDRAW;
}

/*
================
ChangeCapt

In the tactics view, cycles the player's crossing instruction between off, cross and byline cross. In the duties view, makes the player at this
place in the line-up the captain.
================
*/
static void ChangeCapt(short Index)
{
    short Player;    // our name

    switch (Display) {
    case 0:
        if (TacticCreation[Index].Cross == 0) {
            TacticCreation[Index].Cross = 1;
        } else if (TacticCreation[Index].Cross == 1) {
            TacticCreation[Index].Cross = 2;
        } else {
            TacticCreation[Index].Cross = 0;
        }
        break;
    case 1:
        Player = Football_GetPlayerInPosition(YourTeam, Index);
        Football_AssignCaptain(YourTeam, Player);
        break;
    case 2:
        break;
    }
}

/*
================
ChangeCorn

In the tactics view, cycles the player's attacking instruction between off, shoot on sight and take them on. In the duties view, makes him the
corner taker; in the marking view, clears his man-to-man marking.
================
*/
static void ChangeCorn(short Index)
{
    short Player;    // our name

    switch (Display) {
    case 0:
        if (TacticCreation[Index].ShootOnSight == 0) {
            TacticCreation[Index].ShootOnSight = 1;
        } else if (TacticCreation[Index].ShootOnSight == 1) {
            TacticCreation[Index].ShootOnSight = 2;
        } else {
            TacticCreation[Index].ShootOnSight = 0;
        }
        break;
    case 1:
        Player = Football_GetPlayerInPosition(YourTeam, Index);
        Football_AssignCornerTaker(YourTeam, Player);
        break;
    case 2:
        TacticCreation[Index].ManToMan = 0;
        break;
    }
}

/*
================
ChangePenalty

In the tactics view, turns the player's long-ball instruction on or off. In the duties view, makes the player at this place in the line-up the
penalty taker.
================
*/
static void ChangePenalty(short Index)
{
    short Player;    // our name

    switch (Display) {
    case 0:
        if (TacticCreation[Index].LongBall == 0) {
            TacticCreation[Index].LongBall = 1;
        } else {
            TacticCreation[Index].LongBall = 0;
        }
        break;
    case 1:
        Player = Football_GetPlayerInPosition(YourTeam, Index);
        Football_AssignPenaltyTaker(YourTeam, Player);
        break;
    case 2:
        break;
    }
}

/*
================
ChangeFreekick

In the tactics view, clears any player or pitch area that this player is set to feed. In the duties view, makes him the free-kick taker.
================
*/
static void ChangeFreekick(short Index)
{
    short Player;    // our name

    switch (Display) {
    case 0:
        if (TacticCreation[Index].PlayerToFeed >= 0 || TacticCreation[Index].FeedAreaX >= 0) {
            TacticCreation[Index].PlayerToFeed = -1;
            TacticCreation[Index].FeedAreaX = -1;
            TacticCreation[Index].FeedAreaY = -1;
        }
        break;
    case 1:
        Player = Football_GetPlayerInPosition(YourTeam, Index);
        Football_AssignDirectFreeKickTaker(YourTeam, Player);
        Football_AssignFreeKickTaker(YourTeam, Player);
        break;
    case 2:
        break;
    }
}

/*
================
Func_ChangeCapt1

Changes the crossing instruction or captaincy for a home player when the home side is the player's team
================
*/
static short Func_ChangeCapt1(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 0) {
        ChangeCapt(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeCorn1

Changes the attacking instruction, corner duty or marking for a home player when the home side is the player's team
================
*/
static short Func_ChangeCorn1(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 0) {
        ChangeCorn(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangePenalty1

Changes the long-ball instruction or penalty duty for a home player when the home side is the player's team
================
*/
static short Func_ChangePenalty1(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 0) {
        ChangePenalty(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeFreekick1

Clears the feed instruction or assigns free kicks for a home player when the home side is the player's team
================
*/
static short Func_ChangeFreekick1(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 0) {
        ChangeFreekick(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeCapt2

Changes the crossing instruction or captaincy for an away player when the away side is the player's team
================
*/
static short Func_ChangeCapt2(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 1) {
        ChangeCapt(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeCorn2

Changes the attacking instruction, corner duty or marking for an away player when the away side is the player's team
================
*/
static short Func_ChangeCorn2(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 1) {
        ChangeCorn(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangePenalty2

Changes the long-ball instruction or penalty duty for an away player when the away side is the player's team
================
*/
static short Func_ChangePenalty2(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 1) {
        ChangePenalty(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
Func_ChangeFreekick2

Clears the feed instruction or assigns free kicks for an away player when the away side is the player's team
================
*/
static short Func_ChangeFreekick2(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == 1) {
        ChangeFreekick(HSInfo->ID);
    }

    return PMR_REDRAW;
}

/*
================
SelectPlayerForMarking

Selects one of the user's players to mark an opponent, or pairs him with the opponent already selected. Choosing the same player again clears the
selection.
================
*/
static void SelectPlayerForMarking(short Player)
{
    if (PlayerToMark != -1) {
        TacticCreation[Player].ManToMan = PlayerToMark + 1;
        PlayerMarking = -1;
        PlayerToMark = -1;
    } else if (PlayerMarking == Player) {
        PlayerMarking = -1;
    } else {
        PlayerMarking = Player;
    }
}

/*
================
SelectPlayerToBeMarked

Selects an opponent to be marked, or assigns the already selected marker to him. Choosing the same opponent again clears the selection.
================
*/
static void SelectPlayerToBeMarked(short Player)
{
    if (PlayerMarking != -1) {
        TacticCreation[PlayerMarking].ManToMan = Player + 1;
        PlayerMarking = -1;
        PlayerToMark = -1;
    } else if (PlayerToMark == Player) {
        PlayerToMark = -1;
    } else {
        PlayerToMark = Player;
    }
}

/*
================
Func_FindHomeName

Tracks which home player's number the pointer is over so his name can be shown. In the marking view, releasing on it selects him as a marker or a
target.
================
*/
static short Func_FindHomeName(PM_HotspotInfoT *HSInfo)
{
    switch (HSInfo->Status) {
    case PMHS_ENTER:
        if (ShowHomeName == -1) {
            ShowHomeName = HSInfo->ID;
        } else {
            ShowHomeName = -1;
        }
        return PMR_REDRAW;
    case PMHS_LEAVE:
        ShowHomeName = -1;
        return PMR_REDRAW;
    case PMHS_RELEASE:
        if (Display == 2) {
            if (YourTeam == 0) {
                SelectPlayerForMarking(HSInfo->ID);
            } else {
                SelectPlayerToBeMarked(HSInfo->ID);
            }
        }
        return PMR_REDRAW;
    }

    return PMR_NOEXIT;
}

/*
================
Func_FindAwayName

Tracks which away player's number the pointer is over so his name can be shown. In the marking view, releasing on it selects him as a marker or a
target.
================
*/
static short Func_FindAwayName(PM_HotspotInfoT *HSInfo)
{
    switch (HSInfo->Status) {
    case PMHS_ENTER:
        ShowAwayName = HSInfo->ID;
        return PMR_REDRAW;
    case PMHS_LEAVE:
        ShowAwayName = -1;
        return PMR_REDRAW;
    case PMHS_RELEASE:
        if (Display == 2) {
            if (YourTeam == 1) {
                SelectPlayerForMarking(HSInfo->ID);
            } else {
                SelectPlayerToBeMarked(HSInfo->ID);
            }
        }
        return PMR_REDRAW;
    }

    return PMR_NOEXIT;
}

/*
================
Func_Done

Leaves the tactics menu
================
*/
static short Func_Done(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    Football_MenuOption = 3;
    return PMR_EXIT;
}

/*
================
Func_HomeTacticsOnOff

Turns the home team's players on the pitch diagram on or off
================
*/
static short Func_HomeTacticsOnOff(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (ShowHomeTeam == TRUE) {
        ShowHomeTeam = FALSE;
    } else {
        ShowHomeTeam = TRUE;
    }

    return PMR_REDRAW;
}

/*
================
Func_AwayTacticsOnOff

Turns the away team's players on the pitch diagram on or off
================
*/
static short Func_AwayTacticsOnOff(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (ShowAwayTeam == TRUE) {
        ShowAwayTeam = FALSE;
    } else {
        ShowAwayTeam = TRUE;
    }

    return PMR_REDRAW;
}

/*
================
SwapPlayers

Swaps two players on the pitch diagram together with their tactical instructions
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

    // BUG: tests TacticCreation[shirt] in both checks and clears TacticCreation[shirt2] in both, instead of clearing each player's self-feed
    if (TacticCreation[shirt].PlayerToFeed == shirt) {
        TacticCreation[shirt2].PlayerToFeed = -1;
    }
    if (TacticCreation[shirt].PlayerToFeed == shirt2) {
        TacticCreation[shirt2].PlayerToFeed = -1;
    }
}

/*
================
PositionPlayer

Moves a player to a new square on the pitch diagram and updates his tactical holding position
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

Handles pointer input on the pitch diagram: clicking selects, moves or swaps players and clears run arrows, dragging with button 1 sets attacking or
defensive run targets, and dragging with button 2 sets a feed target or area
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

    PM_GetPointerPosition(&X, &Y);

    CurrentCol = (X - 220) / 13;
    CurrentRow = 17 - (Y - 40) / 16;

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
                    player = Football_GetPlayersPosition(YourTeam, PlayerPositions[PressedCol][PressedRow]);
                    TacticCreation[player].RunToX = CurrentCol;
                    TacticCreation[player].RunToY = CurrentRow;
                    PlayerClickedOnNumber = -1;
                } else {
                    player = Football_GetPlayersPosition(YourTeam, PlayerPositions[PressedCol][PressedRow]);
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
                player = Football_GetPlayersPosition(YourTeam, PlayerPositions[PressedCol][PressedRow]);

                if (PlayerPositions[CurrentCol][CurrentRow] == -1) {
                    TacticCreation[player].FeedAreaX = CurrentCol;
                    TacticCreation[player].FeedAreaY = CurrentRow;
                } else {
                    TacticCreation[player].PlayerToFeed = Football_GetPlayersPosition(YourTeam, PlayerPositions[CurrentCol][CurrentRow]);
                }
                return PMR_REDRAW;
            }
        }
    }

    return PMR_NOEXIT;
}

/*
================
S_MN6PlacePlayersOnPitch

Draws the visible teams on the pitch diagram with their shirt numbers, plus the user's run and pass arrows
================
*/
static void S_MN6PlacePlayersOnPitch(short X, short Y, short W, short H)
{
    short col;
    short row;
    short IconX;
    short IconY;
    short icon;
    short type;
    short TacticalPosition;
    short PassToX;
    short PassToY;
    short BallX;
    short BallY;
    short RunToX;    // our name
    short RunToY;    // our name
    short DefRunToX;    // our name
    short DefRunToY;    // our name
    short MirrorCol;    // our name

    for (col = 0; col < 15; col++) {
        for (row = 0; row < 18; row++) {
            if (PlayerPositions[col][row] != -1) {
                if ((YourTeam == 0 && ShowHomeTeam) || (YourTeam == 1 && ShowAwayTeam)) {
                    IconY = 17 - row;

                    type = GameInfo->TeamInfo[YourTeam].PlayerInfo[PlayerPositions[col][row]].PlayerType;

                    IconX = col * 13 + 226;
                    IconY = IconY * 16 + 48;

                    TacticalPosition = Football_GetPlayersPosition(YourTeam, PlayerPositions[col][row]);

                    RunToX = TacticCreation[TacticalPosition].RunToX;
                    RunToY = TacticCreation[TacticalPosition].RunToY;

                    if (RunToX != -1) {
                        RunToX = RunToX * 13 + 226;
                        RunToY = (17 - RunToY) * 16 + 48;
                        DoArrow(IconX, IconY, RunToX - IconX, RunToY - IconY, 0);
                    }

                    DefRunToX = TacticCreation[TacticalPosition].DefRunToX;
                    DefRunToY = TacticCreation[TacticalPosition].DefRunToY;

                    if (DefRunToX != -1) {
                        DefRunToX = DefRunToX * 13 + 226;
                        DefRunToY = (17 - DefRunToY) * 16 + 48;
                        DoArrow(IconX, IconY, DefRunToX - IconX, DefRunToY - IconY, 0);
                    }

                    if (TacticCreation[TacticalPosition].PlayerToFeed >= 0 &&
                            Football_IsPlayerOnPitch(YourTeam,
                            Football_GetPlayerInPosition(FootballTeam, TacticCreation[TacticalPosition].PlayerToFeed))) {
                        PassToX = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldX;
                        PassToY = TacticCreation[TacticCreation[TacticalPosition].PlayerToFeed].HoldY;
                        PassToX = PassToX * 13 + 226;
                        PassToY = (17 - PassToY) * 16 + 48;
                        BallX = PassToX + (IconX - PassToX) / 2;
                        BallY = PassToY + (IconY - PassToY) / 2;

                        DoArrow(IconX, IconY, PassToX - IconX, PassToY - IconY, 0);
                        PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 17);
                    } else if (TacticCreation[TacticalPosition].FeedAreaX >= 0) {
                        PassToX = TacticCreation[TacticalPosition].FeedAreaX;
                        PassToY = TacticCreation[TacticalPosition].FeedAreaY;
                        PassToX = PassToX * 13 + 226;
                        PassToY = (17 - PassToY) * 16 + 48;
                        BallX = PassToX + (IconX - PassToX) / 2;
                        BallY = PassToY + (IconY - PassToY) / 2;

                        DoArrow(IconX, IconY, PassToX - IconX, PassToY - IconY, 0);
                        PM_DrawGraphic(BallX, BallY, PM_CENTRE | PM_MIDDLE, 17);
                    }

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

                    PM_DrawGraphic(IconX, IconY, PM_CENTRE | PM_MIDDLE, icon);
                    PM_SetFontColour(2);
                    if (PlayerPositions[col][row] == PlayerClickedOnNumber) {
                        PM_SetFontColour(8);
                    }
                    PM_DrawNumber(IconX, IconY, PM_CENTRE | PM_MIDDLE,
                            GameInfo->TeamInfo[0].PlayerInfo[PlayerPositions[col][row]].Stats.Shirt);
                    PM_SetFontColour(0);
                }
            }

            if (PlayerPositions2[col][row] != -1) {
                if ((ThereTeam == 0 && ShowHomeTeam) || (ThereTeam == 1 && ShowAwayTeam)) {
                    MirrorCol = 14 - col;
                    IconX = MirrorCol * 13 + 231;
                    IconY = row * 16 + 53;

                    PM_DrawGraphic(IconX, IconY, PM_CENTRE | PM_MIDDLE, 27);
                    PM_SetFontColour(2);
                    PM_DrawNumber(IconX, IconY, PM_CENTRE | PM_MIDDLE,
                            GameInfo->TeamInfo[1].PlayerInfo[PlayerPositions2[col][row]].Stats.Shirt);
                    PM_SetFontColour(0);
                }
            }
        }
    }
}

PM_MenuItemT MenuS_MN6[] = {
    { 17, 1, 1, 0, 0, 0, 0, (void *) 0x7, NULL },
    { 5, 0, 15, 0, 0, 0, 0, NULL, NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 7, 1, 2, 0, 0, 0, 0, (void *) 0x55, NULL },
    { 1, 6, 2, 10, 32, 200, 20, PCVar1, Func_HomeTacticsOnOff },
    { 1, 6, 2, 430, 32, 200, 20, &PCVar1[1], Func_AwayTacticsOnOff },
    { 7, 1, 2, 0, 0, 0, 0, (void *) 0x55, NULL },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 1, 4, 2, 60, 50, 30, 20, &Var1[6], NULL },
    { 1, 4, 2, 90, 50, 30, 20, &Var1[7], NULL },
    { 1, 4, 2, 120, 50, 30, 20, &Var1[8], NULL },
    { 1, 4, 2, 150, 50, 30, 20, &Var1[9], NULL },
    { 1, 4, 2, 470, 50, 30, 20, &Var1[10], NULL },
    { 1, 4, 2, 500, 50, 30, 20, &Var1[11], NULL },
    { 1, 4, 2, 530, 50, 30, 20, &Var1[12], NULL },
    { 1, 4, 2, 560, 50, 30, 20, &Var1[13], NULL },
    { 6, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 14, 2, 2, 30, 70, 100, 20, Var3, NULL },
    { 14, 2, 2, 30, 90, 100, 20, &Var3[1], NULL },
    { 14, 2, 2, 30, 110, 100, 20, &Var3[2], NULL },
    { 14, 2, 2, 30, 130, 100, 20, &Var3[3], NULL },
    { 14, 2, 2, 30, 150, 100, 20, &Var3[4], NULL },
    { 14, 2, 2, 30, 170, 100, 20, &Var3[5], NULL },
    { 14, 2, 2, 30, 190, 100, 20, &Var3[6], NULL },
    { 14, 2, 2, 30, 210, 100, 20, &Var3[7], NULL },
    { 14, 2, 2, 30, 230, 100, 20, &Var3[8], NULL },
    { 14, 2, 2, 30, 250, 100, 20, &Var3[9], NULL },
    { 14, 2, 2, 30, 270, 100, 20, &Var3[10], NULL },
    { 2, 2, 2, 30, 70, 20, 20, Var2, Func_FindHomeName },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 70, 30, 20, Var6, Func_ChangeCapt1 },
    { 3, 2, 2, 90, 70, 30, 20, Var7, Func_ChangeCorn1 },
    { 3, 2, 2, 120, 70, 30, 20, Var8, Func_ChangePenalty1 },
    { 3, 2, 2, 150, 70, 30, 20, Var9, Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 70, 30, 20, Var10, NULL },
    { 2, 2, 2, 90, 70, 30, 20, Var11, NULL },
    { 2, 2, 2, 120, 70, 30, 20, Var12, NULL },
    { 2, 2, 2, 150, 70, 30, 20, Var13, NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 90, 20, 20, &Var2[1], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 90, 30, 20, &Var6[1], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 90, 30, 20, &Var7[1], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 90, 30, 20, &Var8[1], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 90, 30, 20, &Var9[1], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 90, 30, 20, &Var10[1], NULL },
    { 2, 2, 2, 90, 90, 30, 20, &Var11[1], NULL },
    { 2, 2, 2, 120, 90, 30, 20, &Var12[1], NULL },
    { 2, 2, 2, 150, 90, 30, 20, &Var13[1], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x2, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 110, 20, 20, &Var2[2], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 110, 30, 20, &Var6[2], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 110, 30, 20, &Var7[2], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 110, 30, 20, &Var8[2], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 110, 30, 20, &Var9[2], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 110, 30, 20, &Var10[2], NULL },
    { 2, 2, 2, 90, 110, 30, 20, &Var11[2], NULL },
    { 2, 2, 2, 120, 110, 30, 20, &Var12[2], NULL },
    { 2, 2, 2, 150, 110, 30, 20, &Var13[2], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x3, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 130, 20, 20, &Var2[3], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 130, 30, 20, &Var6[3], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 130, 30, 20, &Var7[3], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 130, 30, 20, &Var8[3], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 130, 30, 20, &Var9[3], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 130, 30, 20, &Var10[3], NULL },
    { 2, 2, 2, 90, 130, 30, 20, &Var11[3], NULL },
    { 2, 2, 2, 120, 130, 30, 20, &Var12[3], NULL },
    { 2, 2, 2, 150, 130, 30, 20, &Var13[3], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x4, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 150, 20, 20, &Var2[4], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 150, 30, 20, &Var6[4], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 150, 30, 20, &Var7[4], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 150, 30, 20, &Var8[4], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 150, 30, 20, &Var9[4], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 150, 30, 20, &Var10[4], NULL },
    { 2, 2, 2, 90, 150, 30, 20, &Var11[4], NULL },
    { 2, 2, 2, 120, 150, 30, 20, &Var12[4], NULL },
    { 2, 2, 2, 150, 150, 30, 20, &Var13[4], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x5, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 170, 20, 20, &Var2[5], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 170, 30, 20, &Var6[5], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 170, 30, 20, &Var7[5], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 170, 30, 20, &Var8[5], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 170, 30, 20, &Var9[5], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 170, 30, 20, &Var10[5], NULL },
    { 2, 2, 2, 90, 170, 30, 20, &Var11[5], NULL },
    { 2, 2, 2, 120, 170, 30, 20, &Var12[5], NULL },
    { 2, 2, 2, 150, 170, 30, 20, &Var13[5], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x6, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 190, 20, 20, &Var2[6], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 190, 30, 20, &Var6[6], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 190, 30, 20, &Var7[6], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 190, 30, 20, &Var8[6], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 190, 30, 20, &Var9[6], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 190, 30, 20, &Var10[6], NULL },
    { 2, 2, 2, 90, 190, 30, 20, &Var11[6], NULL },
    { 2, 2, 2, 120, 190, 30, 20, &Var12[6], NULL },
    { 2, 2, 2, 150, 190, 30, 20, &Var13[6], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x7, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 210, 20, 20, &Var2[7], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 210, 30, 20, &Var6[7], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 210, 30, 20, &Var7[7], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 210, 30, 20, &Var8[7], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 210, 30, 20, &Var9[7], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 210, 30, 20, &Var10[7], NULL },
    { 2, 2, 2, 90, 210, 30, 20, &Var11[7], NULL },
    { 2, 2, 2, 120, 210, 30, 20, &Var12[7], NULL },
    { 2, 2, 2, 150, 210, 30, 20, &Var13[7], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x8, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 230, 20, 20, &Var2[8], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 230, 30, 20, &Var6[8], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 230, 30, 20, &Var7[8], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 230, 30, 20, &Var8[8], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 230, 30, 20, &Var9[8], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 230, 30, 20, &Var10[8], NULL },
    { 2, 2, 2, 90, 230, 30, 20, &Var11[8], NULL },
    { 2, 2, 2, 120, 230, 30, 20, &Var12[8], NULL },
    { 2, 2, 2, 150, 230, 30, 20, &Var13[8], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x9, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 250, 20, 20, &Var2[9], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 250, 30, 20, &Var6[9], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 250, 30, 20, &Var7[9], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 250, 30, 20, &Var8[9], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 250, 30, 20, &Var9[9], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 250, 30, 20, &Var10[9], NULL },
    { 2, 2, 2, 90, 250, 30, 20, &Var11[9], NULL },
    { 2, 2, 2, 120, 250, 30, 20, &Var12[9], NULL },
    { 2, 2, 2, 150, 250, 30, 20, &Var13[9], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0xA, NULL },
    { 18, 2, 15, 0, 0, 0, 0, Var22, NULL },
    { 2, 2, 2, 30, 270, 20, 20, &Var2[10], Func_FindHomeName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 60, 270, 30, 20, &Var6[10], Func_ChangeCapt1 },
    { 3, 2, 2, 90, 270, 30, 20, &Var7[10], Func_ChangeCorn1 },
    { 3, 2, 2, 120, 270, 30, 20, &Var8[10], Func_ChangePenalty1 },
    { 3, 2, 2, 150, 270, 30, 20, &Var9[10], Func_ChangeFreekick1 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 60, 270, 30, 20, &Var10[10], NULL },
    { 2, 2, 2, 90, 270, 30, 20, &Var11[10], NULL },
    { 2, 2, 2, 120, 270, 30, 20, &Var12[10], NULL },
    { 2, 2, 2, 150, 270, 30, 20, &Var13[10], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 15, 2, 2, 620, 70, 100, 20, Var4, NULL },
    { 15, 2, 2, 620, 90, 100, 20, &Var4[1], NULL },
    { 15, 2, 2, 620, 110, 100, 20, &Var4[2], NULL },
    { 15, 2, 2, 620, 130, 100, 20, &Var4[3], NULL },
    { 15, 2, 2, 620, 150, 100, 20, &Var4[4], NULL },
    { 15, 2, 2, 620, 170, 100, 20, &Var4[5], NULL },
    { 15, 2, 2, 620, 190, 100, 20, &Var4[6], NULL },
    { 15, 2, 2, 620, 210, 100, 20, &Var4[7], NULL },
    { 15, 2, 2, 620, 230, 100, 20, &Var4[8], NULL },
    { 15, 2, 2, 620, 250, 100, 20, &Var4[9], NULL },
    { 15, 2, 2, 620, 270, 100, 20, &Var4[10], NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 70, 20, 20, Var5, Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 70, 30, 20, Var14, Func_ChangeCapt2 },
    { 3, 2, 2, 500, 70, 30, 20, Var15, Func_ChangeCorn2 },
    { 3, 2, 2, 530, 70, 30, 20, Var16, Func_ChangePenalty2 },
    { 3, 2, 2, 560, 70, 30, 20, Var17, Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[3], NULL },
    { 2, 2, 2, 470, 70, 30, 20, Var18, NULL },
    { 2, 2, 2, 500, 70, 30, 20, Var19, NULL },
    { 2, 2, 2, 530, 70, 30, 20, Var20, NULL },
    { 2, 2, 2, 560, 70, 30, 20, Var21, NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 90, 20, 20, &Var5[1], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 90, 30, 20, &Var14[1], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 90, 30, 20, &Var15[1], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 90, 30, 20, &Var16[1], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 90, 30, 20, &Var17[1], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 90, 30, 20, &Var18[1], NULL },
    { 2, 2, 2, 500, 90, 30, 20, &Var19[1], NULL },
    { 2, 2, 2, 530, 90, 30, 20, &Var20[1], NULL },
    { 2, 2, 2, 560, 90, 30, 20, &Var21[1], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x2, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 110, 20, 20, &Var5[2], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 110, 30, 20, &Var14[2], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 110, 30, 20, &Var15[2], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 110, 30, 20, &Var16[2], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 110, 30, 20, &Var17[2], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 110, 30, 20, &Var18[2], NULL },
    { 2, 2, 2, 500, 110, 30, 20, &Var19[2], NULL },
    { 2, 2, 2, 530, 110, 30, 20, &Var20[2], NULL },
    { 2, 2, 2, 560, 110, 30, 20, &Var21[2], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x3, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 130, 20, 20, &Var5[3], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 130, 30, 20, &Var14[3], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 130, 30, 20, &Var15[3], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 130, 30, 20, &Var16[3], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 130, 30, 20, &Var17[3], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 130, 30, 20, &Var18[3], NULL },
    { 2, 2, 2, 500, 130, 30, 20, &Var19[3], NULL },
    { 2, 2, 2, 530, 130, 30, 20, &Var20[3], NULL },
    { 2, 2, 2, 560, 130, 30, 20, &Var21[3], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x4, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 150, 20, 20, &Var5[4], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 150, 30, 20, &Var14[4], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 150, 30, 20, &Var15[4], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 150, 30, 20, &Var16[4], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 150, 30, 20, &Var17[4], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 150, 30, 20, &Var18[4], NULL },
    { 2, 2, 2, 500, 150, 30, 20, &Var19[4], NULL },
    { 2, 2, 2, 530, 150, 30, 20, &Var20[4], NULL },
    { 2, 2, 2, 560, 150, 30, 20, &Var21[4], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x5, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 170, 20, 20, &Var5[5], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 170, 30, 20, &Var14[5], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 170, 30, 20, &Var15[5], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 170, 30, 20, &Var16[5], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 170, 30, 20, &Var17[5], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 170, 30, 20, &Var18[5], NULL },
    { 2, 2, 2, 500, 170, 30, 20, &Var19[5], NULL },
    { 2, 2, 2, 530, 170, 30, 20, &Var20[5], NULL },
    { 2, 2, 2, 560, 170, 30, 20, &Var21[5], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x6, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 190, 20, 20, &Var5[6], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 190, 30, 20, &Var14[6], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 190, 30, 20, &Var15[6], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 190, 30, 20, &Var16[6], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 190, 30, 20, &Var17[6], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 190, 30, 20, &Var18[6], NULL },
    { 2, 2, 2, 500, 190, 30, 20, &Var19[6], NULL },
    { 2, 2, 2, 530, 190, 30, 20, &Var20[6], NULL },
    { 2, 2, 2, 560, 190, 30, 20, &Var21[6], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x7, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 210, 20, 20, &Var5[7], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 210, 30, 20, &Var14[7], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 210, 30, 20, &Var15[7], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 210, 30, 20, &Var16[7], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 210, 30, 20, &Var17[7], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 210, 30, 20, &Var18[7], NULL },
    { 2, 2, 2, 500, 210, 30, 20, &Var19[7], NULL },
    { 2, 2, 2, 530, 210, 30, 20, &Var20[7], NULL },
    { 2, 2, 2, 560, 210, 30, 20, &Var21[7], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x8, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 230, 20, 20, &Var5[8], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 230, 30, 20, &Var14[8], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 230, 30, 20, &Var15[8], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 230, 30, 20, &Var16[8], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 230, 30, 20, &Var17[8], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 230, 30, 20, &Var18[8], NULL },
    { 2, 2, 2, 500, 230, 30, 20, &Var19[8], NULL },
    { 2, 2, 2, 530, 230, 30, 20, &Var20[8], NULL },
    { 2, 2, 2, 560, 230, 30, 20, &Var21[8], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0x9, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 250, 20, 20, &Var5[9], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 250, 30, 20, &Var14[9], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 250, 30, 20, &Var15[9], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 250, 30, 20, &Var16[9], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 250, 30, 20, &Var17[9], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 250, 30, 20, &Var18[9], NULL },
    { 2, 2, 2, 500, 250, 30, 20, &Var19[9], NULL },
    { 2, 2, 2, 530, 250, 30, 20, &Var20[9], NULL },
    { 2, 2, 2, 560, 250, 30, 20, &Var21[9], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 6, 1, 15, 0, 0, 0, 0, (void *) 0xA, NULL },
    { 18, 2, 15, 0, 0, 0, 0, &Var22[1], NULL },
    { 2, 2, 2, 600, 270, 20, 20, &Var5[10], Func_FindAwayName },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 3, 2, 2, 470, 270, 30, 20, &Var14[10], Func_ChangeCapt2 },
    { 3, 2, 2, 500, 270, 30, 20, &Var15[10], Func_ChangeCorn2 },
    { 3, 2, 2, 530, 270, 30, 20, &Var16[10], Func_ChangePenalty2 },
    { 3, 2, 2, 560, 270, 30, 20, &Var17[10], Func_ChangeFreekick2 },
    { 11, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 10, 2, 2, 0, 0, 0, 0, &Var22[4], NULL },
    { 2, 2, 2, 470, 270, 30, 20, &Var18[10], NULL },
    { 2, 2, 2, 500, 270, 30, 20, &Var19[10], NULL },
    { 2, 2, 2, 530, 270, 30, 20, &Var20[10], NULL },
    { 2, 2, 2, 560, 270, 30, 20, &Var21[10], NULL },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 18, 1, 15, 0, 0, 0, 0, NULL, NULL },
    { 9, 7, 2, 220, 40, 200, 300, S_MN6PlacePlayersOnPitch, NULL },
    { 1, 6, 2, 220, 350, 200, 20, &PCVar1[2], NULL },
    { 1, 4, 2, 220, 370, 200, 20, &Var1[4], NULL },
    { 1, 6, 2, 220, 390, 200, 20, &PCVar1[4], NULL },
    { 1, 6, 2, 220, 350, 200, 20, &PCVar1[3], NULL },
    { 1, 4, 2, 220, 370, 200, 20, &Var1[5], NULL },
    { 1, 6, 2, 220, 390, 200, 20, &PCVar1[5], NULL },
    { 11, 1, 2, 0, 0, 0, 0, (void *) 0x1, NULL },
    { 10, 2, 2, 0, 0, 0, 0, Var1, NULL },
    { 1, 3, 2, 20, 350, 200, 20, (void *) 0x54, Func_ChangeToMarking },
    { 10, 2, 2, 0, 0, 0, 0, &Var1[1], NULL },
    { 1, 3, 2, 20, 370, 200, 20, (void *) 0x716, Func_ChangeToTactics },
    { 10, 2, 2, 0, 0, 0, 0, &Var1[2], NULL },
    { 1, 3, 2, 420, 350, 200, 20, (void *) 0x218, Func_ChangeDisplayToData },
    { 10, 2, 2, 0, 0, 0, 0, &Var1[3], NULL },
    { 1, 3, 2, 420, 370, 200, 20, (void *) 0x717, Func_ChangeDisplayToDuties },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 1, 3, 2, 220, 480, 200, 20, (void *) 0x4B, Func_Done },
    { 10, 1, 2, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
IGMarkingMenu

Runs the pause menu for tactics, duties, man-to-man marking and match data until the player leaves it
================
*/
void IGMarkingMenu(void)
{
    short i;
    short j;
    short PlayerNumber;
    short row;
    short col;
    short pos;
    Football_PlayerMatchRecordT Record;

    GameInfo = GetEnterInfo();

    if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
        Var22[0] = 0;
    } else {
        Var22[0] = 1;
    }

    if (GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var22[1] = 0;
    } else {
        Var22[1] = 1;
    }

    PM_MenuInit(MenuS_MN6);

    ShowHomeTeam = TRUE;
    ShowAwayTeam = TRUE;
    ShowHomeName = -1;
    ShowAwayName = -1;
    Display = 0;
    PlayerClickedOnNumber = -1;
    PlayerMarking = -1;
    PlayerToMark = -1;

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        ThereTeam = 1;
        YourTeam = 0;
        Var1[16] = 1557;
        Var1[17] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        ThereTeam = 0;
        YourTeam = 1;
        Var1[16] = 261;
        Var1[17] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        ThereTeam = 1;
        YourTeam = 0;
        Var1[16] = 261;
        Var1[17] = 261;
    }

    do {
        for (i = 0; i < 11; i++) {
            Var2[i] = -32768;
            Var3[i] = -1;
            Var4[i] = -1;
            Var5[i] = -32768;
            Var6[i] = 0;
            Var7[i] = 0;
            Var8[i] = 0;
            Var9[i] = 0;
            Var10[i] = -32768;
            Var11[i] = -32768;
            Var12[i] = -32768;
            Var13[i] = -32768;
            Var14[i] = 0;
            Var15[i] = 0;
            Var16[i] = 0;
            Var17[i] = 0;
            Var18[i] = -32768;
            Var19[i] = -32768;
            Var20[i] = -32768;
            Var21[i] = -32768;
        }

        if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
            Var22[3] = 0;
            if (Display == 2) {
                Var22[3] = 2;
            }
            Var22[4] = 0;
        }

        if (GameInfo->TeamInfo[1].HumanManaged != OFF) {
            Var22[4] = 0;
            if (Display == 2) {
                Var22[4] = 2;
            }
            Var22[3] = 0;
        }

        for (i = 0; i < 15; i++) {
            for (j = 0; j < 18; j++) {
                PlayerPositions[i][j] = -1;
                PlayerPositions2[i][j] = -1;
            }
        }

        TacticCreation = Football_GetTacticData(YourTeam);
        for (pos = 1; pos < 11; pos++) {
            col = TacticCreation[pos].HoldX;
            row = TacticCreation[pos].HoldY;

            PlayerNumber = Football_GetPlayerInPosition(YourTeam, pos);
            if (Football_IsPlayerOnPitch(YourTeam, PlayerNumber)) {
                PlayerPositions[col][row] = PlayerNumber;
            }
        }

        TacticCreation = Football_GetTacticData(ThereTeam);
        for (pos = 1; pos < 11; pos++) {
            col = TacticCreation[pos].HoldX;
            row = TacticCreation[pos].HoldY;

            PlayerNumber = Football_GetPlayerInPosition(ThereTeam, pos);
            if (Football_IsPlayerOnPitch(ThereTeam, PlayerNumber)) {
                PlayerPositions2[col][row] = PlayerNumber;
            }
        }

        TacticCreation = Football_GetTacticData(YourTeam);
        for (i = 0; i < 11; i++) {
            PlayerNumber = Football_GetPlayerInPosition(0, i);
            Football_GetPlayerMatchRecord(&Record, 0, PlayerNumber);
            Var2[i] = GameInfo->TeamInfo[0].PlayerInfo[PlayerNumber].Stats.Shirt;
            Var3[i] = GameInfo->TeamInfo[0].PlayerInfo[PlayerNumber].PlayerType;

            if (Display == 0 && YourTeam == 0) {
                Var1[6] = -1;
                Var1[7] = -1;
                Var1[8] = -1;
                Var1[9] = -1;

                if (TacticCreation[i].Cross == 1) {
                    Var6[i] = 6;
                } else if (TacticCreation[i].Cross == 2) {
                    Var6[i] = 12;
                } else {
                    Var6[i] = 0;
                }

                if (TacticCreation[i].ShootOnSight == 1) {
                    Var7[i] = 7;
                } else if (TacticCreation[i].ShootOnSight == 2) {
                    Var7[i] = 13;
                } else {
                    Var7[i] = 0;
                }

                if (TacticCreation[i].LongBall) {
                    Var8[i] = 8;
                } else {
                    Var8[i] = 0;
                }

                if (TacticCreation[i].PlayerToFeed >= 0) {
                    Var9[i] = 14;
                } else if (TacticCreation[i].FeedAreaX >= 0) {
                    Var9[i] = 9;
                } else {
                    Var9[i] = 0;
                }
            } else if (Display == 1 && YourTeam == 0) {
                Var1[6] = -1;
                Var1[7] = -1;
                Var1[8] = -1;
                Var1[9] = -1;

                if (Football_IsPlayerCaptain(0, PlayerNumber)) {
                    Var6[i] = 10;
                } else {
                    Var6[i] = 0;
                }

                if (Football_IsPlayerCornerTaker(YourTeam, PlayerNumber)) {
                    Var7[i] = 11;
                } else {
                    Var7[i] = 0;
                }

                if (Football_IsPlayerPenaltyTaker(YourTeam, PlayerNumber)) {
                    Var8[i] = 16;
                } else {
                    Var8[i] = 0;
                }

                if (Football_IsPlayerDirectFreeKickTaker(YourTeam, PlayerNumber)) {
                    Var9[i] = 15;
                } else {
                    Var9[i] = 0;
                }
            } else if (Display == 2 && YourTeam == 0) {
                Var1[6] = -1;
                Var1[7] = -1;
                Var1[8] = -1;
                Var1[9] = -1;

                if (TacticCreation[i].ManToMan > 0) {
                    Var7[i] = 27;
                    Var11[i] = TacticCreation[i].ManToMan;
                } else {
                    Var7[i] = 0;
                    Var11[i] = -32768;
                }
            } else {
                Var1[6] = 1600;
                Var1[7] = 689;
                Var1[8] = 688;
                Var1[9] = 684;

                if (Football_PlayerHasPlayed(0, PlayerNumber)) {
                    Var10[i] = Record.Condition;
                    Var11[i] = Record.Involvement;
                    Var12[i] = Record.WorkRate;
                    Var13[i] = Record.TimeOff - Record.TimeOn;
                } else {
                    Var10[i] = -32768;
                    Var11[i] = -32768;
                    Var12[i] = -32768;
                    Var13[i] = -32768;
                }
            }

            PlayerNumber = Football_GetPlayerInPosition(1, i);
            Football_GetPlayerMatchRecord(&Record, 1, PlayerNumber);
            Var5[i] = GameInfo->TeamInfo[1].PlayerInfo[PlayerNumber].Stats.Shirt;
            Var4[i] = GameInfo->TeamInfo[1].PlayerInfo[PlayerNumber].PlayerType;

            if (Display == 0 && YourTeam == 1) {
                Var1[10] = -1;
                Var1[11] = -1;
                Var1[12] = -1;
                Var1[13] = -1;

                if (TacticCreation[i].Cross == 1) {
                    Var14[i] = 6;
                } else if (TacticCreation[i].Cross == 2) {
                    Var14[i] = 12;
                } else {
                    Var14[i] = 0;
                }

                if (TacticCreation[i].ShootOnSight == 1) {
                    Var15[i] = 7;
                } else if (TacticCreation[i].ShootOnSight == 2) {
                    Var15[i] = 13;
                } else {
                    Var15[i] = 0;
                }

                if (TacticCreation[i].LongBall) {
                    Var16[i] = 8;
                } else {
                    Var16[i] = 0;
                }

                if (TacticCreation[i].PlayerToFeed >= 0) {
                    Var17[i] = 14;
                } else if (TacticCreation[i].FeedAreaX >= 0) {
                    Var17[i] = 9;
                } else {
                    Var17[i] = 0;
                }
            } else if (Display == 1 && YourTeam == 1) {
                Var1[10] = -1;
                Var1[11] = -1;
                Var1[12] = -1;
                Var1[13] = -1;

                if (Football_IsPlayerCaptain(1, PlayerNumber)) {
                    Var14[i] = 10;
                } else {
                    Var14[i] = 0;
                }

                if (Football_IsPlayerCornerTaker(YourTeam, PlayerNumber)) {
                    Var15[i] = 11;
                } else {
                    Var15[i] = 0;
                }

                if (Football_IsPlayerPenaltyTaker(YourTeam, PlayerNumber)) {
                    Var16[i] = 16;
                } else {
                    Var16[i] = 0;
                }

                if (Football_IsPlayerDirectFreeKickTaker(YourTeam, PlayerNumber)) {
                    Var17[i] = 15;
                } else {
                    Var17[i] = 0;
                }
            } else if (Display == 2 && YourTeam == 1) {
                Var1[10] = -1;
                Var1[11] = -1;
                Var1[12] = -1;
                Var1[13] = -1;

                if (TacticCreation[i].ManToMan > 0) {
                    Var15[i] = 27;
                    Var19[i] = TacticCreation[i].ManToMan;
                } else {
                    Var15[i] = 0;
                    Var19[i] = -32768;
                }
            } else {
                Var1[10] = 1600;
                Var1[11] = 689;
                Var1[12] = 688;
                Var1[13] = 684;

                if (Football_PlayerHasPlayed(1, PlayerNumber)) {
                    Var18[i] = Record.Condition;
                    Var19[i] = Record.Involvement;
                    Var20[i] = Record.WorkRate;
                    Var21[i] = Record.TimeOff - Record.TimeOn;
                } else {
                    Var18[i] = -32768;
                    Var19[i] = -32768;
                    Var20[i] = -32768;
                    Var21[i] = -32768;
                }
            }

            if (Display == 2) {
                Var1[0] = 8;
                Var1[1] = 0;
                Var1[2] = 0;
                Var1[3] = 0;
            } else if (Display == 0) {
                Var1[0] = 0;
                Var1[1] = 8;
                Var1[2] = 0;
                Var1[3] = 0;
            } else if (Display == 3) {
                Var1[0] = 0;
                Var1[1] = 0;
                Var1[2] = 8;
                Var1[3] = 0;
            } else {
                Var1[0] = 0;
                Var1[1] = 0;
                Var1[2] = 0;
                Var1[3] = 8;
            }

            Var1[4] = -1;
            PCVar1[4] = "";
            if (ShowHomeName != -1) {
                PCVar1[2] = Football_PlayerSurname(0, ShowHomeName);
                if (YourTeam == 0) {
                    if (TacticCreation[ShowHomeName].ManToMan > 0) {
                        Var1[4] = 84;
                        PCVar1[4] = Football_PlayerSurname(1, TacticCreation[ShowHomeName].ManToMan - 1);
                    }
                }
            } else {
                PCVar1[2] = GetTextAddr(-1);
            }

            Var1[5] = -1;
            PCVar1[5] = "";
            if (ShowAwayName != -1) {
                PCVar1[3] = Football_PlayerSurname(1, ShowAwayName);
                if (YourTeam == 1) {
                    if (TacticCreation[ShowAwayName].ManToMan > 0) {
                        Var1[5] = 84;
                        PCVar1[5] = Football_PlayerSurname(0, TacticCreation[ShowAwayName].ManToMan - 1);
                    }
                }
            } else {
                PCVar1[3] = GetTextAddr(-1);
            }
        }

        PCVar1[0] = GameInfo->TeamInfo[0].Name;
        PCVar1[1] = GameInfo->TeamInfo[1].Name;

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
