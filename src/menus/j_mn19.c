// j_mn19.c -- what is known of the opponent in front of a match: the season so far, the last results, the best players and the top scorers

#include "common.h"

static void GetPlayingStatusIcon(TopMenT player, short *icon, short *number, short *text_no);
static void DoMatchdayMenuFixtureText(void);
static void DoMatchdayMenuOppoRecord(void);
static void DoMatchdayMenuOppoResults(void);
static void DoMatchdayMenuOppoTopPlayers(void);
static void DoMatchdayMenuOppoTopScorers(void);
static void DoShadedBackground(void);

NonMenuSysHotspotT J_mn19_Hotspots[] = {
    { 501, 65, 457, 253, 20, ALIGN_CENTRE, (void *) 1018, 2, Var1, MATCHDAY_GOTO_GAME },
    { 501, 318, 457, 253, 20, ALIGN_CENTRE, (void *) 1595, 2, Var1, MATCHDAY_MAIN_SCREEN },
    { 0, 0, 0, 0, 0, 0, NULL, 0, NULL, 0 }
};

/*
================
DrawMenu_J_MN19

Draws the screen about the opponent. The season and the last results are there only for one of the player's own country.
================
*/
void DrawMenu_J_MN19(void)
{
    short mouse_x;
    short mouse_y;
    long mouse_buttons;

    DoBackground(MatchDayBackground);
    BGComplete();
    DoShadedBackground();

    DoMatchdayMenuFixtureText();

    if (MatchdayInfo.DomesticOpposition) {
        DoMatchdayMenuOppoRecord();
        DoMatchdayMenuOppoResults();
    }

    DoMatchdayMenuOppoTopPlayers();
    DoMatchdayMenuOppoTopScorers();

    Var1[0] = 0;
    if (GlobalFlags2000.FinishedHumanCompFixtures && GlobalFlags2000.Matchday_GoToGame) {
        CreateMatchdayMenuHotspotList(GameType_Hotspots);
        DoMatchdayMenuButtons(GameType_Hotspots);
    } else {
        CreateMatchdayMenuHotspotList(J_mn19_Hotspots);
        DoMatchdayMenuButtons(J_mn19_Hotspots);
    }

    FinishedDrawing();
    RefreshScreen(&mouse_x, &mouse_y, &mouse_buttons);
}

/*
================
DoMatchdayMenuFixtureText

The opponent's name, in the heading
================
*/
static void DoMatchdayMenuFixtureText(void)
{
    DoFont(1);

    if (PMW_FindHumanTeam() != MatchdayInfo.team[0]) {
        DoTextAddr(320, 21, TeamNameBuffer[0], ALIGN_CENTRE);
    } else {
        DoTextAddr(320, 21, TeamNameBuffer[1], ALIGN_CENTRE);
    }
}

/*
================
DoMatchdayMenuOppoRecord

The opponent's matches won, drawn and lost and its goals for and against: at home on the left, away on the right
================
*/
static void DoMatchdayMenuOppoRecord(void)
{
    short i;
    short j;
    short start_x[2] = { 60, 380 };
    short x_pos;
    short text[2] = { 150, 151 };

    DoFont(2);
    for (j = 0; j < 2; j++) {
        x_pos = start_x[j];
        DoText(x_pos + 100, 70, text[j], ALIGN_TOP);
        for (i = 0; i < 5; i++) {
            DoText(x_pos, 85, i + 138, ALIGN_TOPRIGHT);
            DoNumber(x_pos, 105, MatchdayInfo.oppo_record[j][i], ALIGN_TOPRIGHT);
            x_pos += 50;
        }
    }
}

/*
================
DoMatchdayMenuOppoResults

The opponent's last results: against whom, at home or away, and the goals for and against
================
*/
static void DoMatchdayMenuOppoResults(void)
{
    short slot;
    short i;
    short their_oppo;
    short your_oppo = PMW_FindHumanTeam() == MatchdayInfo.team[0];
    short goals_f;
    short goals_a;
    short y_pos;
    short venue;

    y_pos = 155;
    DoText(50, 135, 1850, ALIGN_TOPLEFT);

    for (i = 0; i < 5; i++) {
        if ((slot = MatchdayInfo.oppo_results[i]) >= 0) {
            if (FixtureInfo[slot].HomeTeam == MatchdayInfo.team[your_oppo]) {
                venue = 0;
                their_oppo = FixtureInfo[slot].AwayTeam;
                goals_f = FixtureInfo[slot].HomeScore;
                goals_a = FixtureInfo[slot].AwayScore;
            } else {
                venue = 1;
                their_oppo = FixtureInfo[slot].HomeTeam;
                goals_f = FixtureInfo[slot].AwayScore;
                goals_a = FixtureInfo[slot].HomeScore;
            }

            DoText(50, y_pos, PMW_GetTeamNameNo(PMW_GetTeamNo(their_oppo)), ALIGN_TOPLEFT);
            DoText(220, y_pos, venue + 102, ALIGN_TOP);
            DoNumber(245, y_pos, goals_f, ALIGN_TOP);
            DoText(260, y_pos, 125, ALIGN_TOP);
            DoNumber(275, y_pos, goals_a, ALIGN_TOP);
            y_pos += 16;
        }
    }
}

/*
================
GetPlayingStatusIcon

What stands beside a player's name: his shirt and its number if he plays or is a substitute, otherwise a picture that says why he doesn't.
*number is -32768 when there is none, and *text_no is always -1, no text.
================
*/
static void GetPlayingStatusIcon(TopMenT player, short *icon, short *number, short *text_no)
{
    switch (player.availability) {
    case MATCHDAY_PLAYING:
    case MATCHDAY_SUB:
        *icon = GetShirtIcon(player.player_no);
        *number = PMW_GetShirtNo(player.player_no);
        *text_no = -1;
        break;

    case MATCHDAY_NOT_PICKED:
        *icon = I_PenaltyMissed_Cross;
        *number = -32768;
        *text_no = -1;
        break;

    case MATCHDAY_SUSPENDED:
        *icon = I_RedCard;
        *number = -32768;
        *text_no = -1;
        break;

    case MATCHDAY_INJURED:
        *icon = I_Injury;
        *number = -32768;
        *text_no = -1;
        break;

    case MATCHDAY_INT_DUTY:
    default:
        *icon = I_BlankIcon;
        *number = -32768;
        *text_no = -1;
        break;
    }
}

/*
================
DoMatchdayMenuOppoTopPlayers

The opponent's best players of late, each with his performance
================
*/
static void DoMatchdayMenuOppoTopPlayers(void)
{
    short i;
    short y_pos;
    short icon;
    short number;
    short text_no;

    y_pos = 265;
    DoFont(2);
    DoText(50, 245, 1851, ALIGN_TOPLEFT);

    for (i = 0; i < 8; i++) {
        DoFont(2);

        if (MatchdayInfo.oppo_stars[i].player_no >= 0 && MatchdayInfo.oppo_stars[i].data > 0) {
            PanelType = MatchdayInfo.oppo_stars[i].player_no;
            DrawPlayerNonPanel_Special(50, y_pos, 165, 20, 0);
            GetPlayingStatusIcon(MatchdayInfo.oppo_stars[i], &icon, &number, &text_no);

            if (icon == I_Injury) {
                DoGraphic(52, y_pos, I_Injury, ALIGN_TOPLEFT);
            }

            DoText(190, y_pos, text_no, ALIGN_TOP);
            DoFont(2);
            if (number != -32768) {
                DoNumber(52, y_pos + 2, number, ALIGN_TOPLEFT);
            }

            DoFont(2);
            DoNumber(240, y_pos, MatchdayInfo.oppo_stars[i].data, ALIGN_TOPRIGHT);
            y_pos += 20;
        }
    }
}

/*
================
DoMatchdayMenuOppoTopScorers

The opponent's top scorers, each with his goals
================
*/
static void DoMatchdayMenuOppoTopScorers(void)
{
    short i;
    short y_pos;
    short icon;
    short number;
    short text_no;

    y_pos = 265;
    DoFont(2);
    DoText(370, 245, 1852, ALIGN_TOPLEFT);

    for (i = 0; i < 8; i++) {
        if (MatchdayInfo.oppo_hotshots[i].player_no >= 0) {
            PanelType = MatchdayInfo.oppo_hotshots[i].player_no;
            DrawPlayerNonPanel_Special(370, y_pos, 165, 20, 0);
            GetPlayingStatusIcon(MatchdayInfo.oppo_hotshots[i], &icon, &number, &text_no);

            if (icon == I_Injury) {
                DoGraphic(372, y_pos, I_Injury, ALIGN_TOPLEFT);
            }

            DoText(370, y_pos, text_no, ALIGN_TOP);
            DoFont(2);
            if (number != -32768) {
                DoNumber(372, y_pos + 2, number, ALIGN_TOPLEFT);
            }

            DoFont(2);
            DoNumber(560, y_pos, MatchdayInfo.oppo_hotshots[i].data, ALIGN_TOPRIGHT);
            y_pos += 20;
        }
    }
}

/*
================
DoShadedBackground

The dark boxes behind the lists
================
*/
static void DoShadedBackground(void)
{
    long old_colour;

    old_colour = CurrentDrawColour;
    DoColour(2, 0x262626);

    if (MatchdayInfo.DomesticOpposition) {
        DoTransFill(25, 68, 260, 55, 68);
        DoTransFill(345, 68, 260, 55, 68);
        DoTransFill(25, 130, 335, 105, 68);
    }

    DoTransFill(25, 240, 260, 190, 68);
    DoTransFill(345, 240, 260, 190, 68);
    DoColour(2, 0);

    if (MatchdayInfo.DomesticOpposition) {
        DoBox(25, 68, 260, 55);
        DoBox(345, 68, 260, 55);
        DoBox(25, 130, 335, 105);
    }

    DoBox(25, 240, 260, 190);
    DoBox(345, 240, 260, 190);

    CurrentDrawColour = old_colour;
}
