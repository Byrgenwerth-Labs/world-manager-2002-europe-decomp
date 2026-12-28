// scanner.c -- the match seen from above, with the score, the events of both teams and the speed

#include "common.h"

static void ResetSpeedyStuff(void);
static void LoveBarDrawing(short *stat, short ypos);
static void HoldYourHorses(void);
static void ScannerInput(void);
static void FindNearestPlayers2(void);
static void Display2DScannerTraceLines(void);
static short Speeds[7] = { 25, 50, 100, 200, 400, 800, 1600 };
static short GoodLogicNs[7] = { 1, 1, 1, 1, 1, 1, 150 };
static char *SpeedText[7] = { "x1/2", "x1", "x2", "x4", "x8", "x16", "x32" };
static long HorsesHeldUntil = -1;
static const short Language2GoalMessageToUse[8] = { 240, 2792, 2791, 2793, 240, 240, 240, 240 };
static EnterGameInfoT *Enter;
static ExitGameInfoT *Exxit;
static short HumanTeam;
static KitBallColoursT Cols[2][2];
static short TextCols[2];
static short current_goals[2];
static long InterruptCounterLastInput;
static short ScannerSpeed;
static short BottomPanelMessageNum;
static short YourMentalUmbrellaEatsTooMuchFish;
static long StartInterruptCounter;
static long LogicCounter;
static long DisplayCounter;
static short LogicN;
static short ButtonDown;
static short Tracey;
static short ScannerKitTextCols[2][2];
static short SexoPorElAno;
static short LaOscuridadMeDaCosa;
static short I_Ball1W;
static short I_Ball1H;
static short GoalMessageToUse;
static short NearestPlayers[3];

/*
================
ResetSpeedyStuff

Resets the scanner's timing counters and sets the logic step count for the current speed
================
*/
static void ResetSpeedyStuff(void)
{
    StartInterruptCounter = InterruptCounter;
    DisplayCounter = 0;
    LogicCounter = 0;
    LogicN = GoodLogicNs[ScannerSpeed];
}

/*
================
ReinitScanner

Draws the scanner's static backdrop, labels and team header bars, and resets the score and input state
================
*/
void ReinitScanner(void)
{
    if (!MenuSystemOperational) {
        InitSetOfMenus();
        PM_Init(0);
    }

    DoBackground(B_Scanner);
    DoFont(2);
    DoColour(1, FCOL_White);
    DoText(38, 232, 85, ALIGN_LEFT);
    DoText(38, 258, 86, ALIGN_LEFT);
    DoText(38, 284, 471, ALIGN_LEFT);
    DoText(38, 310, 626, ALIGN_LEFT);
    DoText(38, 336, 813, ALIGN_LEFT);
    DoText(38, 362, 812, ALIGN_LEFT);
    DoText(131, 421, 829, ALIGN_RIGHT);

    DoShadedFill(36, 10, 251, 26,
            Cols[0][1].r, Cols[0][1].g, Cols[0][1].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b);
    DoShadedFill(352, 10, 251, 26,
            Cols[1][1].r, Cols[1][1].g, Cols[1][1].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b);
    BGComplete();
    FinishedDrawing();

    current_goals[0] = gamegoals[0];
    current_goals[1] = gamegoals[1];
    BottomPanelMessageNum = -1;
    HorsesHeldUntil = -1;
    InterruptCounterLastInput = InterruptCounter - 1;
    YourMentalUmbrellaEatsTooMuchFish = 0;
    ButtonDown = 1;
    ResetSpeedyStuff();
}

/*
================
InitScanner

Sets up team colours, text colours, default playback settings and goal banner metrics for the 2D scanner
================
*/
void InitScanner(void)
{
    Enter = GetEnterInfo();
    Exxit = GetExitInfo();

    if (Enter->TeamInfo[0].HumanManaged != OFF) {
        HumanTeam = 0;
    } else {
        HumanTeam = 1;
    }

    Cols[0][0] = Enter->TeamInfo[0].PrimaryShirtCols[0];
    Cols[0][1] = Enter->TeamInfo[0].PrimaryShirtCols[1];
    Cols[1][0] = Enter->TeamInfo[1].PrimaryShirtCols[0];
    Cols[1][1] = Enter->TeamInfo[1].PrimaryShirtCols[1];

    if (HumanTeam == 0) {
        TextCols[0] = FCOL_Highlight;
        TextCols[1] = FCOL_White;
    } else {
        TextCols[0] = FCOL_White;
        TextCols[1] = FCOL_Highlight;
    }

    ScannerSpeed = 5;
    YourMentalUmbrellaEatsTooMuchFish = 0;
    Tracey = 1;
    ResetSpeedyStuff();

    if (IsKitMainlyWhite(Enter->TeamInfo[0].KitInfoNumber)) {
        ScannerKitTextCols[0][0] = FCOL_Black_Outline;
    } else {
        ScannerKitTextCols[0][0] = FCOL_White_Outline;
    }
    ScannerKitTextCols[0][1] = FCOL_White_Outline;

    if (IsKitMainlyWhite(Enter->TeamInfo[1].KitInfoNumber)) {
        ScannerKitTextCols[1][0] = FCOL_Black_Outline;
    } else {
        ScannerKitTextCols[1][0] = FCOL_White_Outline;
    }
    ScannerKitTextCols[1][1] = FCOL_White_Outline;

    GoalMessageToUse = Language2GoalMessageToUse[Language];
    RetGraphicSize(GoalMessageToUse, NULL, &SexoPorElAno);
    RetGraphicSize(I_Ball1_1, &I_Ball1W, &I_Ball1H);
}

/*
================
LoveBarDrawing

Draws a two-team comparison bar and both teams' figures at ypos. When both figures are zero, the bar splits in half.
================
*/
static void LoveBarDrawing(short *stat, short ypos)
{
    short width;

    DoColour(1, TextCols[0]);
    DoNumber(54, ypos + 4, stat[0], ALIGN_TOPRIGHT);
    DoColour(1, TextCols[1]);
    DoNumber(166, ypos + 4, stat[1], ALIGN_TOPLEFT);

    if (stat[0] + stat[1] != 0) {
        width = stat[0] * 104 / (stat[0] + stat[1]);
    } else {
        width = 52;
    }

    DoShadedFill(162, ypos + 2, width - 104, 16,
            Cols[1][1].r, Cols[1][1].g, Cols[1][1].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b,
            Cols[1][0].r, Cols[1][0].g, Cols[1][0].b);
    DoShadedFill(58, ypos + 2, width, 16,
            Cols[0][1].r, Cols[0][1].g, Cols[0][1].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b,
            Cols[0][0].r, Cols[0][0].g, Cols[0][0].b);
}

/*
================
HoldYourHorses

Keeps the choices at the bottom of the screen for two and a half more seconds
================
*/
static void HoldYourHorses(void)
{
    HorsesHeldUntil = InterruptCounter + 125;
}

/*
================
ScannerInput

Reads controller input for the 2D scanner: speed, trace lines, highlight mode, replay, pause and tactics.
A held button counts once until released.
================
*/
static void ScannerInput(void)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    long AllMouseButtons;

    InterruptCounterLastInput = InterruptCounter;
    MenuSystemButtons = 0;
    if (DoMouse(&MouseX, &MouseY, &MouseButtons)) {
        ResetSpeedyStuff();
    }

    MenuSystemButtons = 1;
    AllMouseButtons = DoAllMouseButtons();

    if (AllMouseButtons & BUTTON_LEFT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum == 2) {
                if (--ScannerSpeed < 0) {
                    ScannerSpeed = 6;
                }
                ResetSpeedyStuff();
            } else if (BottomPanelMessageNum == 1) {
                if (--Tracey < 0) {
                    Tracey = 2;
                }
            } else if (BottomPanelMessageNum == 4) {
                PreviousHighlightOption();
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_RIGHT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum == 2) {
                ScannerSpeed = (ScannerSpeed + 1) % 7;
                ResetSpeedyStuff();
            } else if (BottomPanelMessageNum == 1) {
                Tracey = (Tracey + 1) % 3;
            } else if (BottomPanelMessageNum == 4) {
                NextHighlightOption();
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_TRIANGLE) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (match_portion < 4) {
                if (BottomPanelMessageNum == 2) {
                    ScannerSpeed = (ScannerSpeed + 1) % 7;
                    ResetSpeedyStuff();
                } else {
                    BottomPanelMessageNum = 2;
                }
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_SQUARE) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum == 1) {
                Tracey = (Tracey + 1) % 3;
            } else {
                BottomPanelMessageNum = 1;
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_L1) {
        if (!ButtonDown) {
            ButtonDown = 1;
            StartReplay = 1;
        }
    } else if (AllMouseButtons & BUTTON_L2) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum == 4) {
                NextHighlightOption();
            } else {
                BottomPanelMessageNum = 4;
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_START) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (match_portion < 4) {
                InGamePauseMenus();
            }
        }
    } else if (AllMouseButtons & BUTTON_SELECT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            DoSubTacOnSelBut();
        }
    } else {
        ButtonDown = 0;
    }
}

/*
================
FindNearestPlayers2

Lists the three active players nearest the ball by adding distances along and across the pitch.
At least three players must have an active animation.
================
*/
static void FindNearestPlayers2(void)
{
    long Player;
    static short BallDistance[32];
    short SoFar;
    short DistanceSoFar;
    short i;

    for (Player = 0; Player < 32; Player++) {
        if (sprite[Player].MotionNum != -1) {
            BallDistance[Player] = abs(sprite[Player].xpos - sprite[35].xpos)
                    + abs(sprite[Player].ypos - sprite[35].ypos);
        }
    }

    for (i = 0; i < 3; i++) {
        DistanceSoFar = 0x7FFE;
        SoFar = -1;

        for (Player = 0; Player < 32; Player++) {
            if (sprite[Player].MotionNum != -1 && BallDistance[Player] < DistanceSoFar) {
                DistanceSoFar = BallDistance[Player];
                SoFar = Player;
            }
        }

        BallDistance[SoFar] = 0x7FFF;
        NearestPlayers[i] = SoFar;
    }
}

/*
================
Display2DScannerTraceLines

Draws the ball's recent path on the 2D scanner as a fading green ribbon and, when full traces are enabled,
the paths of the three players nearest the ball in grey
================
*/
static void Display2DScannerTraceLines(void)
{
    short xpos;
    short ypos;
    short xpos1;
    short ypos1;
    short first;
    short LastFrame;
    short i;
    short loop;
    short tassels;
    short looking;
    short xpos1a;
    short ypos1a;
    short xpos1b;
    short ypos1b;
    float alpha;

    if (!Tracey || !ReplayHeader.OnceThrough) {
        return;
    }

    DoColour(2, 0x00C600);
    LastFrame = (ReplayHeader.CurrentFrame + 399) % 400;

    if (ReplayHeader.CurrentFrame >= ReplayHeader.OnceThrough) {
        if (ReplayHeader.CurrentFrame < 200) {
            i = 0;
        } else {
            i = ReplayHeader.CurrentFrame - 200;
        }
    } else {
        i = (ReplayHeader.CurrentFrame + 200) % ReplayHeader.OnceThrough;
    }

    if (i == LastFrame) {
        return;
    }

    first = 0;
    loop = i;
    alpha = 0.0f;

    while (loop != LastFrame) {
        alpha += 0.635f;
        xpos = (Replay[loop].BallSpriteReplay.ypos - GOALLINE_TOP) * 384 / PITCH_LENGTH + 208;
        ypos = (Replay[loop].BallSpriteReplay.xpos - TOUCHLINE_LEFT) * -258 / PITCH_WIDTH + 428;

        if ((xpos > xpos1) == (ypos > ypos1)) {
            if (first) {
                DoAlphaPoly(xpos1a, ypos1a, xpos1b, ypos1b, xpos, ypos + 3, xpos + 3, ypos, alpha);
            }
            xpos1a = xpos;
            ypos1a = ypos + 3;
            xpos1b = xpos + 3;
            ypos1b = ypos;
        } else {
            if (first) {
                DoAlphaPoly(xpos1a, ypos1a, xpos1b, ypos1b, xpos + 3, ypos + 3, xpos, ypos, alpha);
            }
            xpos1a = xpos + 3;
            ypos1a = ypos + 3;
            xpos1b = xpos;
            ypos1b = ypos;
        }

        xpos1 = xpos;
        ypos1 = ypos;
        first = 1;
        if (loop == LastFrame) {
            break;
        }
        loop = (loop + 1) % 400;
    }

    if (Tracey < 2) {
        return;
    }

    DoColour(2, 0xC6C6C6);
    FindNearestPlayers2();

    for (tassels = 0; tassels < 3; tassels++) {
        for (looking = 0; looking < 23; looking++) {
            if (Replay[i].PeopleSpriteReplay[looking].SpriteNum == NearestPlayers[tassels]) {
                break;
            }
        }

        if (looking < 23) {
            first = 0;
            loop = i;
            while (loop != LastFrame) {
                xpos = (Replay[loop].PeopleSpriteReplay[looking].ypos - GOALLINE_TOP) * 384 / PITCH_LENGTH + 208;
                ypos = (Replay[loop].PeopleSpriteReplay[looking].xpos - TOUCHLINE_LEFT) * -258 / PITCH_WIDTH + 428;
                if (first) {
                    DoLine(xpos1, ypos1, xpos - xpos1, ypos - ypos1);
                }
                xpos1 = xpos;
                ypos1 = ypos;
                first = 1;
                if (loop == LastFrame) {
                    break;
                }
                loop = (loop + 1) % 400;
            }
        }
    }
}

/*
================
UpdateScannerDisplay

Draws one frame of the 2D match scanner: traces, ball, clock, score, goal banner, rotating stats bar,
team event summaries and the bottom option strip. Also polls controller input and paces match logic to the chosen speed.
================
*/
void UpdateScannerDisplay(void)
{
    short team;
    short player;
    char TimeText[5];
    static short OnceUponATimeThereWasALittleEggcupCalledFerdinand;
    char Num[12];
    static long LastSecondInterruptCounter;
    static long last_5s_interrupt_counter;
    short num_scorers;
    short num_knocks;
    short num_injuries;
    short num_reds;
    short num_yellows;
    short i;
    short j;
    short event;
    short bathtub;
    short underflow;
    short line;
    static const short num_events_displayed[2] = { 5, 5 };
    short YPos;
    char scorers[32];
    char GoalMinutesText[56];
    static short Count = 0;
    long I;
    short option;
    short panelx;
    static int which_love_bar = 0;
    short nominated_keepers[2];
    unsigned long nasty;
    int framen;
    short xpos;    // our name
    short ypos;    // our name
    short p;    // our name

    if (match_portion == 4 && ScannerSpeed != 3) {
        ScannerSpeed = 3;
        ResetSpeedyStuff();
    }

    if (InterruptCounter != InterruptCounterLastInput) {
        ScannerInput();
    }

    GenerateIGEvents = SoundsOkay = Speeds[ScannerSpeed] <= 50;
    LogicCounter += 50 * 256 / Speeds[ScannerSpeed];

    if (++Count < LogicN) {
        return;
    }
    Count = 0;

    if (HorsesHeldUntil >= 0 && InterruptCounter > HorsesHeldUntil) {
        BottomPanelMessageNum = -1;
        HorsesHeldUntil = -1;
    }

    DoBGRestore(0, 0, 640, 480, ALIGN_TOPLEFT);

    Display2DScannerTraceLines();
    DoFont(2);

    nominated_keepers[0] = Football_GetPlayerInPosition(0, 0);
    nominated_keepers[1] = Football_GetPlayerInPosition(1, 0) + 16;

    for (team = 0; team < 2; team++) {
        for (player = 0; player < 16; player++) {
            p = team * 16 + player;
            if (sprite[p].MotionNum != -1) {
                // nothing reads these two. guess: the players' numbers were once drawn there, in the colour that is set below
                xpos = (sprite[p].ypos - GOALLINE_TOP) * 384 / PITCH_LENGTH + 208;
                ypos = (sprite[p].xpos - TOUCHLINE_LEFT) * -258 / PITCH_WIDTH + 428;
                if (p == nominated_keepers[team]) {
                    DoColour(1, ScannerKitTextCols[team][1]);
                } else {
                    DoColour(1, ScannerKitTextCols[team][0]);
                }
            }
        }
    }

    xpos = (sprite[35].ypos - GOALLINE_TOP) * 384 / PITCH_LENGTH + 208;
    ypos = (sprite[35].xpos - TOUCHLINE_LEFT) * -258 / PITCH_WIDTH + 428;
    DoGraphic(xpos, ypos, I_ScanBall, ALIGN_CENTRE);

    DoColour(1, FCOL_White);
    DoFont(1);
    GetMinutesText(TimeText);
    DoTextAddr(320, 24, TimeText, ALIGN_CENTRE);

    if (match_portion == 4) {
        current_goals[0] = pen_gamegoals[0];
        current_goals[1] = pen_gamegoals[1];
    } else {
        if (current_goals[0] < gamegoals[0]) {
            OnceUponATimeThereWasALittleEggcupCalledFerdinand = 0;
            YourMentalUmbrellaEatsTooMuchFish = 6;
            LastSecondInterruptCounter = InterruptCounter;
            LaOscuridadMeDaCosa = goal_scorer;
            StopStevesLogic = 1;
        } else if (current_goals[1] < gamegoals[1]) {
            OnceUponATimeThereWasALittleEggcupCalledFerdinand = 1;
            YourMentalUmbrellaEatsTooMuchFish = 6;
            LastSecondInterruptCounter = InterruptCounter;
            LaOscuridadMeDaCosa = goal_scorer;
            StopStevesLogic = 1;
        }

        current_goals[0] = gamegoals[0];
        current_goals[1] = gamegoals[1];

        if (Enter->PlayOptions.AwayGoalsRule != OFF) {
            DoColour(1, FCOL_Mid_Blue);
            sprintf(Num, "(%d)", Enter->TeamInfo[0].OldGoals + gamegoals[0]);
            DoTextAddr(212, 10, Num, ALIGN_TOPLEFT);
            sprintf(Num, "(%d)", Enter->TeamInfo[1].OldGoals + gamegoals[1]);
            DoTextAddr(423, 10, Num, ALIGN_TOPRIGHT);
            DoColour(1, FCOL_White);
        }
    }

    DoNumber(242, 10, current_goals[0], ALIGN_TOPLEFT);
    DoNumber(393, 10, current_goals[1], ALIGN_TOPRIGHT);

    if (InterruptCounter >= last_5s_interrupt_counter + 250) {
        which_love_bar = (which_love_bar + 1) % 3;
        last_5s_interrupt_counter = InterruptCounter;
    }

    nasty = InterruptCounter;

    if (YourMentalUmbrellaEatsTooMuchFish && nasty >= LastSecondInterruptCounter + 25) {
        YourMentalUmbrellaEatsTooMuchFish--;
        LastSecondInterruptCounter = nasty;

        if (YourMentalUmbrellaEatsTooMuchFish == 0) {
            StopStevesLogic = 0;
            ResetSpeedyStuff();
        }
    }

    if (YourMentalUmbrellaEatsTooMuchFish) {
        DoGraphic(400, 299, GoalMessageToUse, ALIGN_CENTRE);
        DoColour(2, Cols[OnceUponATimeThereWasALittleEggcupCalledFerdinand][0].r
                + (Cols[OnceUponATimeThereWasALittleEggcupCalledFerdinand][0].g << 8)
                + (Cols[OnceUponATimeThereWasALittleEggcupCalledFerdinand][0].b << 16));

        if (YourMentalUmbrellaEatsTooMuchFish == 6
                && (framen = (nasty - LastSecondInterruptCounter) * 10 / 18) < 10) {
            DoGraphic(400, 299 + SexoPorElAno / 2, I_Ball1_1 + framen, ALIGN_TOP);
            DoTransFill(400 - I_Ball1W / 2, 299 + SexoPorElAno / 2, I_Ball1W, I_Ball1H, 75);
        } else {
            DoGraphic(400, 299 + SexoPorElAno / 2, I_Ball1_10, ALIGN_TOP);
            DoTransFill(400 - I_Ball1W / 2, 299 + SexoPorElAno / 2, I_Ball1W, I_Ball1H, 75);
            DoColour(1, FCOL_Black);
            DoTextAddr(400, 297 + SexoPorElAno / 2,
                    Enter->TeamInfo[LaOscuridadMeDaCosa / 16].PlayerInfo[LaOscuridadMeDaCosa % 16].Name,
                    ALIGN_TOP);
            DoColour(1, FCOL_White);
        }
    }

    if (!(YourMentalUmbrellaEatsTooMuchFish & 1)
            || OnceUponATimeThereWasALittleEggcupCalledFerdinand != 0) {
        DoColour(1, TextCols[0]);
        DoTextAddr(42, 10, Enter->TeamInfo[0].Name, ALIGN_TOPLEFT);
    }

    if (!(YourMentalUmbrellaEatsTooMuchFish & 1)
            || OnceUponATimeThereWasALittleEggcupCalledFerdinand == 0) {
        DoColour(1, TextCols[1]);
        DoTextAddr(593, 10, Enter->TeamInfo[1].Name, ALIGN_TOPRIGHT);
    }

    DoFont(2);

    switch (which_love_bar) {
    case 0:
        DoText(110, 166, 1838, ALIGN_TOP);
        LoveBarDrawing(shots_team, 184);
        break;
    case 1:
        DoText(110, 166, 922, ALIGN_TOP);
        LoveBarDrawing(GoodShots, 184);
        break;
    case 2:
        DoText(110, 166, 1429, ALIGN_TOP);
        LoveBarDrawing(offsides_team, 184);
        break;
    }

    DoColour(1, FCOL_White);
    DoTextAddr(135, 421, SpeedText[ScannerSpeed], ALIGN_LEFT);

    team = 0;

    for (i = 0; i < 2; i++) {
        if (team == 0) {
            panelx = 32;
        } else {
            panelx = 320;
        }

        num_scorers = 0;
        num_knocks = 0;
        num_injuries = 0;
        num_reds = 0;
        num_yellows = 0;

        for (event = 0; event < RecordGameEvent; event++) {
            if (Exxit->GameEvents[event].Team == team) {
                if (Exxit->GameEvents[event].EventType == GAME_EVENT_GOAL) {
                    for (j = 0; j < num_scorers; j++) {
                        if (scorers[j] == Exxit->GameEvents[event].Player) {
                            break;
                        }
                    }
                    if (j >= num_scorers) {
                        scorers[num_scorers++] = Exxit->GameEvents[event].Player;
                    }
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_HEAVY_KNOCK) {
                    if (Football_IsPlayerOnPitch(Exxit->GameEvents[event].Player / 16,
                            Exxit->GameEvents[event].Player % 16)) {
                        num_knocks++;
                    }
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_INJURY) {
                    num_injuries++;
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_RED_CARD) {
                    num_reds++;
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_YELLOW_CARD) {
                    num_yellows++;
                }
            }
        }

        if (num_scorers + num_knocks > num_events_displayed[i]) {
            bathtub = 0;
            underflow = num_events_displayed[i] - num_scorers;
        } else if (num_scorers + num_knocks + num_injuries > num_events_displayed[i]) {
            bathtub = 1;
            underflow = num_events_displayed[i] - (num_scorers + num_knocks);
        } else if (num_scorers + num_knocks + num_injuries + num_reds > num_events_displayed[i]) {
            bathtub = 2;
            underflow = num_events_displayed[i] - (num_scorers + num_knocks + num_injuries);
        } else if (num_scorers + num_knocks + num_injuries + num_reds + num_yellows > num_events_displayed[i]) {
            bathtub = 3;
            underflow = num_events_displayed[i] - (num_scorers + num_knocks + num_injuries + num_reds);
        } else {
            bathtub = 4;
            underflow = num_events_displayed[i];
        }

        if (num_scorers > num_events_displayed[i]) {
            num_scorers = num_events_displayed[i];
        }

        for (line = 0; line < num_scorers; line++) {
            YPos = line * 20 + 44;
            DoTextAddr(panelx + 10, YPos,
                    Enter->TeamInfo[scorers[line] / 16].PlayerInfo[scorers[line] % 16].Name,
                    ALIGN_TOPLEFT);

            GoalMinutesText[0] = '\0';
            if ((team == 0 && scorers[line] >= 16) || (team == 1 && scorers[line] < 16)) {
                strcpy(GoalMinutesText, (char *) GetTextAddr(698));
            }

            for (event = 0; event < RecordGameEvent; event++) {
                if (Exxit->GameEvents[event].Team == team
                        && Exxit->GameEvents[event].EventType == GAME_EVENT_GOAL
                        && scorers[line] == Exxit->GameEvents[event].Player) {
                    sprintf(Num, "%d, ", Exxit->GameEvents[event].Time);
                    strcat(GoalMinutesText, Num);
                }
            }

            GoalMinutesText[strlen(GoalMinutesText) - 2] = '\0';
            DoTextAddr(panelx + 130, YPos, GoalMinutesText, ALIGN_TOPLEFT);
        }

        for (event = 0; event < RecordGameEvent; event++) {
            if (Exxit->GameEvents[event].Team == team) {
                if (Exxit->GameEvents[event].EventType == GAME_EVENT_HEAVY_KNOCK) {
                    if (Football_IsPlayerOnPitch(Exxit->GameEvents[event].Player / 16,
                            Exxit->GameEvents[event].Player % 16)) {
                        if (bathtub > 0 || --underflow >= 0) {
                            YPos = line * 20 + 44;
                            line++;
                            DoTextAddr(panelx + 10, YPos,
                                    Enter->TeamInfo[Exxit->GameEvents[event].Player / 16]
                                            .PlayerInfo[Exxit->GameEvents[event].Player % 16].Name,
                                    ALIGN_TOPLEFT);
                            DoGraphic(panelx + 130, YPos, I_Sick, ALIGN_TOPLEFT);
                        }
                    }
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_INJURY) {
                    if (bathtub > 1 || (bathtub == 1 && --underflow >= 0)) {
                        YPos = line * 20 + 44;
                        line++;
                        DoTextAddr(panelx + 10, YPos,
                                Enter->TeamInfo[Exxit->GameEvents[event].Player / 16]
                                        .PlayerInfo[Exxit->GameEvents[event].Player % 16].Name,
                                ALIGN_TOPLEFT);
                        DoGraphic(panelx + 130, YPos, I_Injury, ALIGN_TOPLEFT);
                    }
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_RED_CARD) {
                    if (bathtub > 2 || (bathtub == 2 && --underflow >= 0)) {
                        YPos = line * 20 + 44;
                        line++;
                        DoTextAddr(panelx + 10, YPos,
                                Enter->TeamInfo[Exxit->GameEvents[event].Player / 16]
                                        .PlayerInfo[Exxit->GameEvents[event].Player % 16].Name,
                                ALIGN_TOPLEFT);
                        DoGraphic(panelx + 130, YPos + 4, I_RedCard, ALIGN_TOPLEFT);
                    }
                } else if (Exxit->GameEvents[event].EventType == GAME_EVENT_YELLOW_CARD) {
                    if (bathtub > 3 || (bathtub == 3 && --underflow >= 0)) {
                        YPos = line * 20 + 44;
                        line++;
                        DoTextAddr(panelx + 10, YPos,
                                Enter->TeamInfo[Exxit->GameEvents[event].Player / 16]
                                        .PlayerInfo[Exxit->GameEvents[event].Player % 16].Name,
                                ALIGN_TOPLEFT);
                        DoGraphic(panelx + 130, YPos + 4, I_YellowCard, ALIGN_TOPLEFT);
                    }
                }
            }
        }

        team = 1;
    }

    switch (BottomPanelMessageNum) {
    default:
        if (PM2001BottomPanelActive) {
            DoTextAddr(319, 463, PM2001BottomPanelStr, ALIGN_CENTRE);
        }
        break;
    case 1:
        DoText(40, 463, 548, ALIGN_LEFT);
        if (Tracey == 1) {
            DoColour(1, FCOL_Highlight);
        }
        DoText(234, 463, 588, ALIGN_LEFT);
        if (Tracey == 2) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoText(349, 463, 589, ALIGN_LEFT);
        if (Tracey == 0) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoText(554, 463, 544, ALIGN_LEFT);
        DoColour(1, FCOL_White);
        break;
    case 2:
        DoText(40, 463, 829, ALIGN_LEFT);
        if (ScannerSpeed == 0) {
            DoColour(1, FCOL_Highlight);
        }
        DoTextAddr(194, 463, "x1/2", ALIGN_LEFT);
        if (ScannerSpeed == 1) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(244, 463, "x1", ALIGN_LEFT);
        if (ScannerSpeed == 2) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(284, 463, "x2", ALIGN_LEFT);
        if (ScannerSpeed == 3) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(324, 463, "x4", ALIGN_LEFT);
        if (ScannerSpeed == 4) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(364, 463, "x8", ALIGN_LEFT);
        if (ScannerSpeed == 5) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(404, 463, "x16", ALIGN_LEFT);
        if (ScannerSpeed == 6) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoTextAddr(444, 463, "x32", ALIGN_LEFT);
        DoColour(1, FCOL_White);
        break;
    case 4:
        option = WhichHighlightOption();
        DoText(40, 463, 550, ALIGN_LEFT);
        if (option == 1) {
            DoColour(1, FCOL_Highlight);
        }
        DoText(194, 463, 1393, ALIGN_LEFT);
        if (option == 2) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoText(334, 463, 627, ALIGN_LEFT);
        if (option == 0) {
            DoColour(1, FCOL_Highlight);
        } else {
            DoColour(1, FCOL_White);
        }
        DoText(474, 463, 544, ALIGN_LEFT);
        DoColour(1, FCOL_White);
        break;
    }

    FinishedDrawing();

    DisplayCounter += 5 * 256;
    I = InterruptCounter - StartInterruptCounter;

    if (DisplayCounter < I * 256) {
        if (LogicN > 1) {
            LogicN--;
        }
        LogicCounter = I * 256;
        return;
    }

    if (I > LogicCounter / 256) {
        if (LogicN < GoodLogicNs[ScannerSpeed]) {
            LogicN++;
            LogicCounter = I * 256;
        }
    } else if (I < (LogicCounter + 255) / 256) {
        if (LogicN > 1 && !StopStevesLogic) {
            LogicN--;
        }
        while ((InterruptCounter - StartInterruptCounter) * 256 < LogicCounter) {
            if (InterruptCounter != InterruptCounterLastInput) {
                ScannerInput();
            }
        }
    }

    DisplayCounter = (InterruptCounter - StartInterruptCounter) * 256;
}
