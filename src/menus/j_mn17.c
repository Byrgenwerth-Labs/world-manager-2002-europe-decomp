// j_mn17.c -- the main screen in front of a match: the two teams with their flags and players

#include "common.h"

static void DoMatchdayMenuCompetitionText(void);
static void DoMatchdayMenuFixtureText(void);
static void DoMatchdayMenuTeamSheets(void);
static void DoShadedBackground(void);

NonMenuSysHotspotT J_mn17_Hotspots[] = {
    { 501, 65, 457, 507, 20, ALIGN_CENTRE, (void *) 1018, 2, Var1, MATCHDAY_GOTO_GAME },
    { 0, 0, 0, 0, 0, 0, NULL, 0, NULL, 0 }
};

/*
================
DrawMenu_J_MN17

Draws the main screen in front of a match. When everything is ready for the match, the choice of how to follow it takes the place of the button that
goes on.
================
*/
void DrawMenu_J_MN17(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;

    ReplaceCursorAt(67, 459);

    if (Language == 0) {
        DoBackground(B_Flags);
    } else if (Language == 1) {
        DoBackground(B_FreFlags);
    } else if (Language == 5) {
        DoBackground(B_PorFlags);
    } else {
        DoBackground(B_Flags);
    }

    DoGraphic(2, 66, MatchdayInfo.team[0] + I_LFLAG0000, ALIGN_TOPLEFT);
    DoGraphic(322, 66, MatchdayInfo.team[1] + I_RFLAG0000, ALIGN_TOPLEFT);
    DoGraphic(65, 449, I_SvenBot, ALIGN_TOPLEFT);

    BGComplete();
    DoShadedBackground();
    DoMatchdayMenuCompetitionText();
    DoMatchdayMenuFixtureText();
    DoMatchdayMenuTeamSheets();

    Var1[0] = 0;
    if (GlobalFlags2000.FinishedHumanCompFixtures && GlobalFlags2000.Matchday_GoToGame) {
        CreateMatchdayMenuHotspotList(GameType_Hotspots);
        DoMatchdayMenuButtons(GameType_Hotspots);
    } else {
        CreateMatchdayMenuHotspotList(J_mn17_Hotspots);
        DoMatchdayMenuButtons(J_mn17_Hotspots);
    }

    FinishedDrawing();
    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
}

/*
================
DoMatchdayMenuCompetitionText

The competition and the round, in the heading
================
*/
static void DoMatchdayMenuCompetitionText(void)
{
    static char MyHotWoodenBanana[60];

    DoFont(1);
    sprintf(MyHotWoodenBanana, "%s %s", CompNameBuffer[0], CompNameBuffer[1]);
    DoTextAddr(320, 21, MyHotWoodenBanana, ALIGN_CENTRE);
}

/*
================
DoMatchdayMenuFixtureText

The names of the two teams, above the lists of their players
================
*/
static void DoMatchdayMenuFixtureText(void)
{
    DoFont(1);
    DoTextAddr(300, 205, TeamNameBuffer[0], ALIGN_TOPRIGHT);
    DoText(320, 205, 152, ALIGN_TOP);
    DoTextAddr(340, 205, TeamNameBuffer[1], ALIGN_TOPLEFT);
}

/*
================
DoMatchdayMenuTeamSheets

The first eleven players of each team, with the number of the line between them
================
*/
static void DoMatchdayMenuTeamSheets(void)
{
    short i;
    short j;        // our name: DoShadedBackground() has it
    short y_pos;    // our name: the lists of the other screens in front of a match have it

    DoFont(2);
    for (i = 0, j = 0; i < 11; i++, j++) {
        y_pos = j * 18 + 244;
        DoTextAddr(294, y_pos, PMW_GetPlayerNameStr(MatchdayInfo.squad[0][i].player_no), ALIGN_RIGHT);
        DoTextAddr(346, y_pos, PMW_GetPlayerNameStr(MatchdayInfo.squad[1][i].player_no), ALIGN_LEFT);
        DoNumber(320, y_pos, i + 1, ALIGN_CENTRE);
    }
}

/*
================
DoShadedBackground

The bars behind the lists of the players
================
*/
static void DoShadedBackground(void)
{
    short i;
    short j;

    for (i = 0, j = 0; i < 11; i++, j++) {
        DoColour(2, 0x7F7F3F);
        DoButton(135, j * 18 + 235, 165, 18);
        DoButton(300, j * 18 + 235, 40, 18);
        DoButton(340, j * 18 + 235, 165, 18);
        DoColour(2, 0);
        TableShadedBarSpecial(135, j * 18 + 235, 370, 18, j);
    }
}
