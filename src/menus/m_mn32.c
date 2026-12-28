// m_mn32.c -- the time line of the last match: who had the ball minute by minute, with the goals, substitutions and red cards

#include "common.h"

static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_PitchAction(HOTSPOT_ITEM *HS_Ptr);
static short Func_Anal(HOTSPOT_ITEM *HS_Ptr);

static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;
static TeamReturnT *team_info;
static PlayerRetInfoT *plr_stats;
static short MatchLength;
static float WidthPerMin;
static float PixPerPos;
static short PossesionPerMin[120];
static char String2[400];

/*
================
Init_M_MN32

Takes the result of the match, looks up how long it lasted and writes the heading with the score. Then works out the curve of the possession: each minute goes
only a fifth of the way from the value before to its own.
================
*/
void Init_M_MN32(void)
{
    short i;
    short diff;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();
    team_info = ExitInfo->TeamReturn;
    if (IsItNewMenu()) {
        MatchLength = 0;
        for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
            plr_stats = &team_info->PlayerRetInfo[i];
            if (MatchLength < plr_stats->MatchRecord.TimeOff) {
                MatchLength = plr_stats->MatchRecord.TimeOff;
            }
        }
        sprintf(String2, "%s %d - %d %s", GameInfo->TeamInfo[0].NameWithAllAccents, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                FixtureInfo[LastHumanMatchSlotNo].AwayScore, GameInfo->TeamInfo[1].NameWithAllAccents);
        PCVar2[0] = String2;
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    for (i = 0; i < 120; i++) {
        if (ExitInfo->TimeLine[i] != -1) {
            if (i != 0) {
                diff = PossesionPerMin[i - 1] - ExitInfo->TimeLine[i];
                if (diff < 0) {
                    PossesionPerMin[i] = PossesionPerMin[i - 1] + -diff / 5;
                } else {
                    PossesionPerMin[i] = PossesionPerMin[i - 1] - diff / 5;
                }
            } else {
                PossesionPerMin[i] = ExitInfo->TimeLine[i];
            }
        } else {
            PossesionPerMin[i] = 50;
        }
    }
}

/*
================
GetLocalPlayerNameNo

The name of a player of the match, 0 to 15 for the home team and 16 to 31 for the visitors. A wrong number is reported and has no name.
================
*/
char *GetLocalPlayerNameNo(short Player)
{
    short Team;
    EnterGameInfoT *Enter;

    Enter = GetEnterInfo();
    if (Player > 15) {
        Team = 1;
        Player -= 16;
    } else {
        Team = 0;
    }

    printf("%d \n", Player);
    if (Player < 0 || Player > 16) {
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        printf("* Player = %d!!!! *\n", Player);
        printf("* Player = %d!!!! *\n", Player);
        printf("* Player = %d!!!! *\n", Player);
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        printf("***********************************\n");
        return "";
    }
    return Enter->TeamInfo[Team].PlayerInfo[Player].Name;
}

/*
================
GetStringOffset

Where a text has to begin so that it doesn't run over the right edge: at XStart, or further to the left
================
*/
short GetStringOffset(char *Str, short XStart)
{
    short Offset;
    short Size;

    Size = 0;
    while (*Str != '\0') {
        Size += RetCharSize(*Str, NULL, NULL);
        Str++;
    }
    if (Size + XStart > 608) {
        Offset = 608 - Size;
    } else {
        Offset = XStart;
    }
    return Offset;
}

/*
================
Draw_TheBox

The dark box behind the time line
================
*/
void Draw_TheBox(short x, short y, short w, short h, short tabrows)
{
    DrawShadedBar(32, 70, 576, 220, 50);
}

/*
================
Draw_TheTimeLine

Draws the axes with their numbers, the possession as columns, red above the curve and blue below it, and a line with a text for each event but the yellow cards:
those of team 1 above the diagram, the others below. The texts take turns on several lines, so that they don't cover each other. At the end the axes are
drawn once more, over the columns.
================
*/
void Draw_TheTimeLine(short x, short y, short w, short h, short tabrows)
{
    short XLength;
    short Before;
    short i;
    short j;
    float Step;
    float YLength;
    float YLength2;
    float HomeStepY;
    float AwayStepY;
    short HomeStep;
    short AwayStep;
    short Counter;
    short Event;
    char String1[30][300];
    short CurveY;    // our name
    short Blue;    // our name

    WidthPerMin = 500 / MatchLength;
    PixPerPos = 2.0f;
    XLength = WidthPerMin * MatchLength;

    DoColour(2, 0xCCCCCC);
    DoLine(100, 350, 0, 350 - 100 * PixPerPos - 350);
    DoNumber(98, 350 - 100 * PixPerPos, 100, ALIGN_RIGHT);
    DoNumber(98, 350 - 75 * PixPerPos, 75, ALIGN_RIGHT);
    DoNumber(98, 350 - 50 * PixPerPos, 50, ALIGN_RIGHT);
    DoNumber(98, 350 - 25 * PixPerPos, 25, ALIGN_RIGHT);
    DoNumber(98, 350 - 0 * PixPerPos, 0, ALIGN_RIGHT);

    DoLine(100, 350, XLength, 0);
    DoNumber(100 + 0 * WidthPerMin, 352, 0, ALIGN_TOP);
    DoNumber(100 + 15 * WidthPerMin, 352, 15, ALIGN_TOP);
    DoNumber(100 + 30 * WidthPerMin, 352, 30, ALIGN_TOP);
    DoNumber(100 + 45 * WidthPerMin, 352, 45, ALIGN_TOP);
    DoNumber(100 + 60 * WidthPerMin, 352, 60, ALIGN_TOP);
    DoNumber(100 + 75 * WidthPerMin, 352, 75, ALIGN_TOP);
    DoNumber(100 + 90 * WidthPerMin, 352, 90, ALIGN_TOP);
    if (MatchLength > 90) {
        DoNumber(100 + 105 * WidthPerMin, 352, 105, ALIGN_TOP);
        DoNumber(100 + 120 * WidthPerMin, 352, 120, ALIGN_TOP);
    }

    for (i = 0; i < MatchLength; i++) {
        if (i == 0) {
            Before = PossesionPerMin[0];
        } else {
            Before = PossesionPerMin[i - 1];
        }
        Step = (PossesionPerMin[i] - Before) / WidthPerMin;
        for (j = 0; j < WidthPerMin; j++) {
            x = 100 + i * WidthPerMin + j + 1;
            y = 350 - 100 * PixPerPos;
            YLength = 350 - (PossesionPerMin[i] - Step * (WidthPerMin + 1 - j)) * PixPerPos - y;
            DoColour(2, 0x0000FF);
            DoShadedFill(x, y, 1, YLength, 100, 0, 0, 100, 0, 0, 100, PossesionPerMin[i], PossesionPerMin[i], 100, PossesionPerMin[i], PossesionPerMin[i]);

            CurveY = 350 - (PossesionPerMin[i] - Step * (WidthPerMin + 1 - j)) * PixPerPos;
            YLength2 = 350 - CurveY;
            DoColour(2, 0xFF0000);
            Blue = abs(PossesionPerMin[i] - 100);
            DoShadedFill(x, CurveY, 1, YLength2, Blue, Blue, 100, Blue, Blue, 100, 0, 0, 100, 0, 0, 100);
        }
    }

    HomeStep = 4;
    AwayStep = 4;
    DoColour(2, 0x595959);
    for (i = 0, Counter = 0; i < 200; i++) {
        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_NULL) {
            break;
        }
        if (ExitInfo->GameEvents[i].EventType != GAME_EVENT_YELLOW_CARD && Counter < 30) {
            if (ExitInfo->GameEvents[i].Team == 1) {
                HomeStepY = 350 - (HomeStep * 10 + 100) * PixPerPos;
                DoLine(100 + ExitInfo->GameEvents[i].Time * WidthPerMin, 350 - 100 * PixPerPos, 0, HomeStepY - (350 - 100 * PixPerPos));
                HomeStep--;
                if (HomeStep < 0) {
                    HomeStep = 4;
                }
            } else {
                AwayStepY = 350 + AwayStep * 10 * PixPerPos;
                DoLine(100 + ExitInfo->GameEvents[i].Time * WidthPerMin, 350 - 0 * PixPerPos, 0, AwayStepY - 350);
                AwayStep--;
                if (AwayStep <= 0) {
                    AwayStep = 4;
                }
            }
            Counter++;
        }
    }

    HomeStep = 4;
    AwayStep = 4;
    DoColour(2, 0xCCCCCC);
    for (i = 0, Counter = 0; i < 200; i++) {
        if (ExitInfo->GameEvents[i].EventType == GAME_EVENT_NULL) {
            break;
        }
        if (ExitInfo->GameEvents[i].EventType != GAME_EVENT_YELLOW_CARD && Counter < 30) {
            switch (ExitInfo->GameEvents[i].EventType) {
            case GAME_EVENT_GOAL:
                Event = 633;
                break;
            case GAME_EVENT_SUB:
                Event = 1839;
                break;
            case GAME_EVENT_RED_CARD:
                Event = 1647;
                break;
            case GAME_EVENT_MISSED_PEN:
                Event = 631;
                break;
            }

            if (ExitInfo->GameEvents[i].Team == 1) {
                HomeStepY = 350 - (HomeStep * 10 + 100) * PixPerPos;
                PCVar3[Counter] = GetLocalPlayerNameNo(ExitInfo->GameEvents[i].Player);
                if (Event == 633) {
                    sprintf(String1[Counter], " %s", PCVar3[Counter]);
                } else {
                    sprintf(String1[Counter], " %s %s", GetTextAddr(Event), PCVar3[Counter]);
                }
                PCVar1[Counter] = String1[Counter];
                DoTextAddr(GetStringOffset(PCVar1[Counter], 100 + ExitInfo->GameEvents[i].Time * WidthPerMin), HomeStepY, PCVar1[Counter], ALIGN_LEFT);
                HomeStep--;
                if (HomeStep < 0) {
                    HomeStep = 4;
                }
            } else {
                AwayStepY = 350 + AwayStep * 10 * PixPerPos;
                PCVar3[Counter] = GetLocalPlayerNameNo(ExitInfo->GameEvents[i].Player);
                if (Event == 633) {
                    sprintf(String1[Counter], " %s", PCVar3[Counter]);
                } else {
                    sprintf(String1[Counter], " %s %s", GetTextAddr(Event), PCVar3[Counter]);
                }
                PCVar1[Counter] = String1[Counter];
                DoTextAddr(GetStringOffset(PCVar1[Counter], 100 + ExitInfo->GameEvents[i].Time * WidthPerMin), AwayStepY, PCVar1[Counter], ALIGN_LEFT);
                AwayStep--;
                if (AwayStep <= 0) {
                    AwayStep = 4;
                }
            }
            Counter++;
        }
    }

    DoColour(2, 0xCCCCCC);
    DoLine(100, 350, 0, 350 - 100 * PixPerPos - 350);
    DoNumber(98, 350 - 100 * PixPerPos, 100, ALIGN_RIGHT);
    DoNumber(98, 350 - 75 * PixPerPos, 75, ALIGN_RIGHT);
    DoNumber(98, 350 - 50 * PixPerPos, 50, ALIGN_RIGHT);
    DoNumber(98, 350 - 25 * PixPerPos, 25, ALIGN_RIGHT);
    DoNumber(98, 350 - 0 * PixPerPos, 0, ALIGN_RIGHT);

    DoLine(100, 350, XLength, 0);
    DoNumber(100 + 0 * WidthPerMin, 352, 0, ALIGN_TOP);
    DoNumber(100 + 15 * WidthPerMin, 352, 15, ALIGN_TOP);
    DoNumber(100 + 30 * WidthPerMin, 352, 30, ALIGN_TOP);
    DoNumber(100 + 45 * WidthPerMin, 352, 45, ALIGN_TOP);
    DoNumber(100 + 60 * WidthPerMin, 352, 60, ALIGN_TOP);
    DoNumber(100 + 75 * WidthPerMin, 352, 75, ALIGN_TOP);
    DoNumber(100 + 90 * WidthPerMin, 352, 90, ALIGN_TOP);
}

/*
================
Debug_Shit

Lists the names of the 32 players of the match, one team beside the other. Nothing calls it.
================
*/
void Debug_Shit(short x, short y, short w, short h, short tabrows)
{
    short i;

    for (i = 0; i < 16; i++) {
        PCVar3[i] = GetLocalPlayerNameNo(i);
        PCVar3[i + 16] = GetLocalPlayerNameNo(i + 16);
        DoTextAddr(50, i * 20 + 100, PCVar3[i], ALIGN_LEFT);
        DoTextAddr(300, i * 20 + 100, PCVar3[i + 16], ALIGN_LEFT);
    }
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
Func_PitchAction

On to Menu_M_MN18, which PlayDay() shows for the 3 in ShowGraphs
================
*/
static short Func_PitchAction(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 3;
    return MENU_EXIT;
}

/*
================
Func_Anal

On to Menu_M_MN31, which PlayDay() shows for the 0 in ShowGraphs
================
*/
static short Func_Anal(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 0;
    return MENU_EXIT;
}

MENU_ITEM Menu_M_MN32[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN32, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 36, ALIGN_CENTRE, 0 } }, PCVar2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheBox, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheTimeLine, NULL },
    { EXMTP_BUTTON_IMM, { { 60, 440, 244, 30 } }, (void *) 1684, Func_Anal },
    { EXMTP_BUTTON_IMM, { { 304, 440, 244, 30 } }, (void *) 1836, Func_PitchAction },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_Triangle, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
