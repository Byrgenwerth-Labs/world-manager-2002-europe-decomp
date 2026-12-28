// a_mn2.c -- the practice match: two training teams with their tactics, whose players can be exchanged and moved

#include "common.h"

static void Feeds(short MouseColX, short MouseRowY, short player_instructed);
static void PositionPlayer(short player, short new_col, short new_row);
static void SwapPlayers(short player1, short player2);
static void PitchSquare2ScreenCoords(short *X, short *Y);
static void InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(short X, short Y, short x2, short y2, short CurveDirection);
static short Func_SelectPlayer1(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectPlayer2(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectPlayer1Sub(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectPlayer2Sub(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamATactics(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamBTactics(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTactic(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_PracticeMatch(HOTSPOT_ITEM *HS_Ptr);
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow);
static void TacticsPitch(short Startx, short Starty, short Width, short Height, short FrameNum);
static void DrawHotspotSpecial(short x, short y, short w, short h, short tabrow);
static void DrawTactics(short x, short y, short w, short h, short tabrow);
static short Func_PopUpTactic(DROP_MENU_HEADER *DMHPtr);
static void Func_ByeA_MN2(void);

static short DisplayMousePointer;
static short SelectedPlayer;
static short SelectedPitchPlayer;
static short MouseColXSelected;
static short MouseRowYSelected;
static long PreviousMouseButtons;
static short PlayerPositions[15][18];
static PlayerTacticsT *TacticCreation;
static short TeamViewing;

/*
================
Init_A_MN2

Picks the two training teams when the screen comes up, and fills their lists: the player that was chosen in a list is yellow, the one that was chosen on the pitch red
================
*/
void Init_A_MN2(void)
{
    short i;

    EmployButton(BUTTON_TRIANGLE, Func_Done);
    GetNewTeamFormation();
    if (IsItNewMenu()) {
        PickTrainingTeams();
        SelectedPlayer = -1;
        SelectedPitchPlayer = -1;
        DisplayMousePointer = FALSE;
        PreviousMouseButtons = 0;
        GetNewTeamFormation();
        TeamViewing = 0;
    }

    for (i = 0; i < 16; i++) {
        if (TrainingTeamA[i] == SelectedPlayer) {
            Var4[i] = FCOL_Yellow;
        } else if (TrainingTeamA[i] == SelectedPitchPlayer) {
            Var4[i] = FCOL_Red;
        } else {
            Var4[i] = FCOL_White;
        }
        Var1[i] = TrainingTeamA[i];

        if (TrainingTeamB[i] == SelectedPlayer) {
            Var5[i] = FCOL_Yellow;
        } else if (TrainingTeamB[i] == SelectedPitchPlayer) {
            Var5[i] = FCOL_Red;
        } else {
            Var5[i] = FCOL_White;
        }
        Var2[i] = TrainingTeamB[i];
        Var3[i] = i + 1;
    }

    if (TeamViewing == 0) {
        Var6[0] = FCOL_Yellow;
        Var6[1] = FCOL_White;
    } else {
        Var6[0] = FCOL_White;
        Var6[1] = FCOL_Yellow;
    }
}

/*
================
GetNewTeamFormation

Takes the tactics of the team that is shown, and puts its ten outfield players on their squares of the pitch
================
*/
void GetNewTeamFormation(void)
{
    short i;
    short j;
    short pos;

    TacticCreation = PMW_GetTrainingTeamTactics(TeamViewing);
    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            PlayerPositions[i][j] = -1;
        }
    }

    for (pos = 0; pos < 10; pos++) {
        i = TacticCreation[pos + 1].HoldX;
        j = TacticCreation[pos + 1].HoldY;
        PlayerPositions[i][j] = PMW_GetPlayerFromTrainingShirtNo(pos + 1, TeamViewing);
    }
}

/*
================
Func_SelectPlayer1

Chooses a player of team A, or exchanges him with the one who was chosen before
================
*/
static short Func_SelectPlayer1(HOTSPOT_ITEM *HS_Ptr)
{
    short player;    // our name

    if (SelectedPlayer == -1) {
        SelectedPlayer = TrainingTeamA[HS_Ptr->HS_TabRowNum];
        SelectedPitchPlayer = -1;
    } else {
        player = TrainingTeamA[HS_Ptr->HS_TabRowNum];
        PMW_SwapPlayerTraining(player, SelectedPlayer);
        SelectedPlayer = -1;
    }
    TeamViewing = 0;
    return MENU_REDRAW;
}

/*
================
Func_SelectPlayer2

Chooses a player of team B, or exchanges him with the one who was chosen before
================
*/
static short Func_SelectPlayer2(HOTSPOT_ITEM *HS_Ptr)
{
    short player;    // our name

    if (SelectedPlayer == -1) {
        SelectedPlayer = TrainingTeamB[HS_Ptr->HS_TabRowNum];
        SelectedPitchPlayer = -1;
    } else {
        player = TrainingTeamB[HS_Ptr->HS_TabRowNum];
        PMW_SwapPlayerTraining(player, SelectedPlayer);
        SelectedPlayer = -1;
    }
    TeamViewing = 1;
    return MENU_REDRAW;
}

/*
================
Func_SelectPlayer1Sub

The same as Func_SelectPlayer1() for the five substitutes of team A
================
*/
static short Func_SelectPlayer1Sub(HOTSPOT_ITEM *HS_Ptr)
{
    short player;    // our name

    if (SelectedPlayer == -1) {
        SelectedPlayer = TrainingTeamA[HS_Ptr->HS_TabRowNum + 11];
        SelectedPitchPlayer = -1;
    } else {
        player = TrainingTeamA[HS_Ptr->HS_TabRowNum + 11];
        PMW_SwapPlayerTraining(player, SelectedPlayer);
        SelectedPlayer = -1;
    }
    TeamViewing = 0;
    return MENU_REDRAW;
}

/*
================
Func_SelectPlayer2Sub

The same as Func_SelectPlayer2() for the five substitutes of team B
================
*/
static short Func_SelectPlayer2Sub(HOTSPOT_ITEM *HS_Ptr)
{
    short player;    // our name

    if (SelectedPlayer == -1) {
        SelectedPlayer = TrainingTeamB[HS_Ptr->HS_TabRowNum + 11];
        SelectedPitchPlayer = -1;
    } else {
        player = TrainingTeamB[HS_Ptr->HS_TabRowNum + 11];
        PMW_SwapPlayerTraining(player, SelectedPlayer);
        SelectedPlayer = -1;
    }
    TeamViewing = 1;
    return MENU_REDRAW;
}

/*
================
Func_TeamATactics

Shows the tactics of team A
================
*/
static short Func_TeamATactics(HOTSPOT_ITEM *HS_Ptr)
{
    TeamViewing = 0;
    GetNewTeamFormation();
    return MENU_REDRAW;
}

/*
================
Func_TeamBTactics

Shows the tactics of team B
================
*/
static short Func_TeamBTactics(HOTSPOT_ITEM *HS_Ptr)
{
    TeamViewing = 1;
    GetNewTeamFormation();
    return MENU_REDRAW;
}

/*
================
Func_ChangeTactic

The button over which the menu of the ready-made tactics opens
================
*/
static short Func_ChangeTactic(HOTSPOT_ITEM *HS_Ptr)
{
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
Func_PracticeMatch

Starts the practice match
================
*/
static short Func_PracticeMatch(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = 81;
    return MENU_EXIT;
}

/*
================
DrawBackground_Special

The dark red button behind a player's position
================
*/
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x7F3333);
    DoButton(x, y, w, h);
}

/*
================
Feeds

Takes away whom a player passes to. In the screen for the real tactics (j_mn2.c) the same function sets it; nothing calls this one.
================
*/
static void Feeds(short MouseColX, short MouseRowY, short player_instructed)
{
    short feed_to;    // our name

    if (player_instructed < 1 || player_instructed > 11) {
        ExitPrintf("Dodgy shirt no  in j_mn2:LogicalInfusion():Case 2\nWhereDidYouPickHerUpX = \nWhereDidYouPickHerUpY=\n");
    }

    if (PlayerPositions[MouseColX][MouseRowY] == -1) {
        TacticCreation[player_instructed - 1].PlayerToFeed = -1;
        TacticCreation[player_instructed - 1].FeedAreaX = -1;
        TacticCreation[player_instructed - 1].FeedAreaY = -1;
    } else {
        feed_to = PMW_GetTrainingShirtNo(PlayerPositions[MouseColX][MouseRowY], TeamViewing) - 1;
        if (player_instructed - 1 == feed_to) {
            printf("Feed cancelled\n");
            TacticCreation[player_instructed - 1].PlayerToFeed = -1;
        } else {
            printf("Feed OK\n");
            TacticCreation[player_instructed - 1].PlayerToFeed = -1;
        }
        TacticCreation[player_instructed - 1].FeedAreaX = -1;
        TacticCreation[player_instructed - 1].FeedAreaY = -1;
    }
}

/*
================
PositionPlayer

Moves a player to another square of the pitch, and makes it the place that he holds in the tactics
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

    i = PMW_GetTrainingShirtNo(player, TeamViewing);
    if (i < 1 || i > 11) {
        ExitPrintf("Dodgy shirt no %d in j_mn2:PositionPlayer()\n", i);
    }
    TacticCreation[i].HoldX = new_col;
    TacticCreation[i].HoldY = new_row;
}

/*
================
SwapPlayers

Exchanges the places of two players on the pitch and their tactics
================
*/
static void SwapPlayers(short player1, short player2)
{
    short i;
    short j;
    short shirt;    // our name: other functions call it shirt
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

    shirt = PMW_GetTrainingShirtNo(player1, TeamViewing);
    shirt2 = PMW_GetTrainingShirtNo(player2, TeamViewing);

    PlayerPositions[col_plr1][row_plr1] = player2;
    PlayerPositions[col_plr2][row_plr2] = player1;
    Temp = TacticCreation[shirt];
    TacticCreation[shirt] = TacticCreation[shirt2];
    TacticCreation[shirt2] = Temp;

    if (TacticCreation[shirt].PlayerToFeed == shirt) {
        TacticCreation[shirt].PlayerToFeed = -1;
    }
    if (TacticCreation[shirt2].PlayerToFeed == shirt2) {
        TacticCreation[shirt2].PlayerToFeed = -1;
    }
}

/*
================
TacticsPitch

Follows the mouse on the pitch, of 15 squares by 18. A press and a release on one square choose the player there; the next ones move him to an empty square,
where he loses his runs, or exchange him with the player on it. A press on the square of a run takes the run away.
================
*/
static void TacticsPitch(short Startx, short Starty, short Width, short Height, short FrameNum)
{
    short MouseX;
    short MouseY;
    short MouseColX;
    short MouseRowY;
    long MouseButtons;
    short RunCancelled;
    short player_instructed;

    DoMouseCoords(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons() & (BUTTON_CIRCLE | BUTTON_CROSS | BUTTON_SQUARE);

    if (MouseX >= 229 && MouseX < 409 && MouseY >= 70 && MouseY < 322) {
        if (!DisplayMousePointer) {
            DisplayPointerUnconditionally();
        }
        DisplayMousePointer = TRUE;

        MouseColX = (MouseX - 229) / 12;
        MouseRowY = (MouseY - 70) / 14;
        MouseRowY = 17 - MouseRowY;

        if (MouseButtons != PreviousMouseButtons) {
            if ((MouseButtons & (BUTTON_CROSS | BUTTON_SQUARE)) && SelectedPitchPlayer == -1) {
                MouseColXSelected = MouseColX;
                MouseRowYSelected = MouseRowY;
            } else if (MouseButtons == 0 && (PreviousMouseButtons & BUTTON_CROSS)) {
                SelectedPlayer = -1;
                if (MouseColXSelected == MouseColX && MouseRowYSelected == MouseRowY) {
                    if (SelectedPitchPlayer == -1) {
                        SelectedPitchPlayer = PlayerPositions[MouseColX][MouseRowY];
                        SelectedPlayer = -1;
                        ForceReturnValue(MENU_REDRAW);
                    } else {
                        RunCancelled = FALSE;
                        for (player_instructed = 1; player_instructed < 11; player_instructed++) {
                            if (TacticCreation[player_instructed].RunToX == MouseColX &&
                                    TacticCreation[player_instructed].RunToY == MouseRowY) {
                                TacticCreation[player_instructed].RunToX = -1;
                                TacticCreation[player_instructed].RunToY = -1;
                                RunCancelled = TRUE;
                            } else if (TacticCreation[player_instructed].DefRunToX == MouseColX &&
                                    TacticCreation[player_instructed].DefRunToY == MouseRowY) {
                                TacticCreation[player_instructed].DefRunToX = -1;
                                TacticCreation[player_instructed].DefRunToY = -1;
                                RunCancelled = TRUE;
                            }
                        }

                        if (RunCancelled) {
                            SelectedPitchPlayer = -1;
                            MouseColXSelected = -1;
                            ForceReturnValue(MENU_REDRAW);
                        }
                        SelectedPitchPlayer = -1;
                    }
                } else {
                    if (SelectedPitchPlayer != -1) {
                        player_instructed = PMW_GetTrainingShirtNo(SelectedPitchPlayer, TeamViewing);
                        if (PlayerPositions[MouseColX][MouseRowY] == -1) {
                            PositionPlayer(SelectedPitchPlayer, MouseColX, MouseRowY);
                            TacticCreation[player_instructed].RunToX = -1;
                            TacticCreation[player_instructed].RunToY = -1;
                            TacticCreation[player_instructed].DefRunToX = -1;
                            TacticCreation[player_instructed].DefRunToY = -1;
                            // guess: these four lines are those of j_mn2.c; the run is gone already
                            if (TacticCreation[player_instructed].DefRunToY >= MouseRowY) {
                                TacticCreation[player_instructed].DefRunToX = -1;
                                TacticCreation[player_instructed].DefRunToY = -1;
                            }
                            if (TacticCreation[player_instructed].RunToY < MouseRowY) {
                                TacticCreation[player_instructed].RunToX = -1;
                                TacticCreation[player_instructed].RunToY = -1;
                            }
                        } else {
                            SwapPlayers(SelectedPitchPlayer, PlayerPositions[MouseColX][MouseRowY]);
                        }
                    }
                    SelectedPitchPlayer = -1;
                    MouseColXSelected = -1;
                    ForceReturnValue(MENU_REDRAW);
                }
            }
        }
    } else {
        if (DisplayMousePointer) {
            DisplayPointerConditionally();
        }
        DisplayMousePointer = FALSE;
    }

    PreviousMouseButtons = MouseButtons;
}

/*
================
PitchSquare2ScreenCoords

Makes the place on the screen out of a square of the pitch. Row 0 is at the bottom.
================
*/
static void PitchSquare2ScreenCoords(short *X, short *Y)
{
    *X = *X * 12 + 235;
    *Y = 315 - *Y * 14;
}

/*
================
DrawHotspotSpecial

A square of the pitch that the pointer can go to and that does nothing by itself
================
*/
static void DrawHotspotSpecial(short x, short y, short w, short h, short tabrow)
{
    AddHotspot(x, y, w, h, -1, ALIGN_TOPLEFT, 0, 0, 0, 0L, 0L, 0, 0);
}

/*
================
InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction

Does nothing
================
*/
static void InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(short X, short Y, short x2, short y2, short CurveDirection)
{
}

/*
================
DrawTactics

The players on the pitch: a shirt in the colour of the position, with the number in black, or in red for the player who is chosen here
================
*/
static void DrawTactics(short x, short y, short w, short h, short tabrow)
{
    short i;
    short j;
    short X;
    short Y;
    short RunToX;
    short RunToY;
    short DefRunToX;
    short DefRunToY;
    short icon;
    short TacticalPosition;    // our name: the same function of j_mn2.c calls it so

    DoColour(2, 0xCCCCCC);
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 18; j++) {
            if (PlayerPositions[i][j] != -1) {
                X = i;
                Y = j;
                PitchSquare2ScreenCoords(&X, &Y);
                DoColour(1, FCOL_White);
                TacticalPosition = PMW_GetTrainingShirtNo(PlayerPositions[i][j], TeamViewing);
                // guess: the lines for a run and a defensive run are those of j_mn2.c, which takes them from the tactics; with -1 nothing is left of the calls
                RunToX = -1;
                RunToY = -1;
                if (RunToX >= 0) {
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                }

                DefRunToX = -1;
                DefRunToY = -1;
                if (DefRunToX >= 0) {
                    PitchSquare2ScreenCoords(&DefRunToX, &DefRunToY);
                }

                if (TacticCreation[TacticalPosition].PlayerToFeed >= 0) {
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                } else if (TacticCreation[TacticalPosition].FeedAreaX >= 0) {
                    RunToX = -1;
                    RunToY = -1;
                    PitchSquare2ScreenCoords(&RunToX, &RunToY);
                }

                switch (PMW_GetPositionType(PlayerPositions[i][j])) {
                case PTYPE_KPR:
                    icon = I_GreenPos;
                    break;
                case PTYPE_DEF:
                    icon = I_BluePos;
                    break;
                case PTYPE_MID:
                    icon = I_YellowPos;
                    break;
                case PTYPE_FWD:
                    icon = I_RedPos;
                    break;
                default:
                    icon = I_RedPos;
                    break;
                }
                DoGraphic(X, Y, icon, ALIGN_CENTRE);

                // BUG: the next test sets the colour again, so the player chosen in the list never gets his yellow
                if (PlayerPositions[i][j] == SelectedPlayer) {
                    DoColour(1, FCOL_Yellow);
                } else {
                    DoColour(1, FCOL_Black);
                }
                if (PlayerPositions[i][j] == SelectedPitchPlayer) {
                    DoColour(1, FCOL_Red);
                } else {
                    DoColour(1, FCOL_Black);
                }
                DoNumber(X, Y, PMW_GetTrainingShirtNo(PlayerPositions[i][j], TeamViewing) + 1, ALIGN_CENTRE);
                DoColour(1, FCOL_Black);
            }
        }
    }
    DoColour(1, FCOL_White);
}

/*
================
Func_PopUpTactic

Gives the team that is shown one of the eight ready-made tactics
================
*/
static short Func_PopUpTactic(DROP_MENU_HEADER *DMHPtr)
{
    short Row;

    Row = DMHPtr->ItemID;
    if (Row < 8) {
        if (TeamViewing == 0) {
            GetComputerTactics(TrainingTeamATactics, Row * 5);
        } else {
            GetComputerTactics(TrainingTeamBTactics, Row * 5);
        }
    }
    return MENU_REDRAW;
}

static SPECIAL_ANIMATION TacticsPitchSpecial = { 1, 1, TacticsPitch };

/*
================
Func_ByeA_MN2

Makes the pointer an ordinary one again when the screen is left
================
*/
static void Func_ByeA_MN2(void)
{
    DisplayPointerConditionally();
}

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 182, 0, 30, 20 } }, DrawBackground_Special, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var4, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 20, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_SelectPlayer1 },
    { M_SPECIAL, { { 186, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 22, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_SPECIAL, { { 582, 0, 30, 20 } }, DrawBackground_Special, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var5, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_SPECIAL, { { 420, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_SelectPlayer2 },
    { M_SPECIAL, { { 586, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 422, 10, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab3[] = {
    { M_SPECIAL, { { 182, 0, 30, 20 } }, DrawBackground_Special, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var4[11], NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, &Var1[11], NULL },
    { M_SPECIAL, { { 20, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_SelectPlayer1Sub },
    { M_SPECIAL, { { 186, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 22, 10, ALIGN_LEFT, 2 } }, &Var3[11], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab4[] = {
    { M_SPECIAL, { { 582, 0, 30, 20 } }, DrawBackground_Special, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var5[11], NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, &Var2[11], NULL },
    { M_SPECIAL, { { 420, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_SelectPlayer2Sub },
    { M_SPECIAL, { { 586, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBER_SPTR, { { 422, 10, ALIGN_LEFT, 2 } }, &Var3[11], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab5[] = {
    { M_SPECIAL, { { 229, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 241, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 253, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 265, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 277, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 289, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 301, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 313, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 325, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 337, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 349, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 361, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 373, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 385, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_SPECIAL, { { 397, 0, ALIGN_BOTTOMLEFT, 14 } }, DrawHotspotSpecial, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static DROP_MENU_ITEM TacticsBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 267, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 268, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 269, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 270, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 271, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 272, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 583, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 584, Func_PopUpTactic, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Menu_A_MN2[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN2, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_PracT, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 461, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawHotspotSpecial, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &TacticsPitchSpecial, NULL },
    { M_TABLE, { { 0, 70, 18, 14 } }, Menu_Tab5, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawTactics, NULL },
    { M_TABLE, { { 0, 61, 11, 20 } }, Menu_Tab1, NULL },
    { M_TABLE, { { 0, 60, 11, 20 } }, Menu_Tab2, NULL },
    { M_TABLE, { { 0, 300, 5, 20 } }, Menu_Tab3, NULL },
    { M_TABLE, { { 0, 300, 5, 20 } }, Menu_Tab4, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var6, NULL },
    { EXMTP_BUTTON_IMM, { { 229, 360, 86, 20 } }, (void *) 740, Func_TeamATactics },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var6[1], NULL },
    { EXMTP_BUTTON_IMM, { { 323, 360, 86, 20 } }, (void *) 741, Func_TeamBTactics },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 229, 390, 180, 20 } }, (void *) 805, Func_ChangeTactic },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, TacticsBar, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 625, Func_PracticeMatch },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_ByeA_MN2, Func_NoExit }
};
