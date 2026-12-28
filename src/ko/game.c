// game.c -- a whole match: its halves, extra time and penalties, and what it leaves behind

#include "common.h"

short GameExtraTime;
short GamePenalties;
short GameAwayGoals;
short GameSuddenDeath;
short GameOldGoals[2];

/*
================
KO_PlayAMatch

Plays a whole match: both halves, and then extra time, golden goals and penalties when the options ask for them and the teams are level. With two
legs the goals of the first one count as well (GameOldGoals). People can change players between the parts. A replay (ReplayStyle 3) is one part
only. At the end the result, the statistics and the man of the match go into the exit info.
================
*/
void KO_PlayAMatch(void)
{
    short mom_team;
    short man_of_match;
    short teamno;
    short i;
    EnterGameInfoT *Info;
    ExitGameInfoT *ExitInfo;
    TeamInfoT *Teams;
    TeamReturnT *TeamRet;

    if (!init_game()) {
        return;
    }

    ExitInfo = GetExitInfo();
    Info = GetEnterInfo();
    Teams = Info->TeamInfo;
    kickoff_team = 1;

    referee_sight = Info->PlayOptions.RefereeStats.Vision;
    referee_venom = Info->PlayOptions.RefereeStats.Aggression;
    referee_bias = Info->PlayOptions.RefereeStats.Bias;

    ExitInfo->GameEvents[0].EventType = GAME_EVENT_NULL;

    GameAwayGoals = Info->PlayOptions.AwayGoalsRule;
    GameExtraTime = Info->PlayOptions.ExtraTime;
    GamePenalties = Info->PlayOptions.Penalties;
    GameSuddenDeath = Info->PlayOptions.GoldenGoals;
    GameOldGoals[0] = Teams[0].OldGoals;
    GameOldGoals[1] = Teams[1].OldGoals;
    gamegoals[0] = 0;
    gamegoals[1] = 0;
    pen_gamegoals[0] = 0;
    pen_gamegoals[1] = 0;

    if (Info->PlayOptions.WindCondition == 1) {
        referee_sight = 0;
        referee_venom = 0;
    }

    EndGame = 0;

    for (i = 0; i < 121; i++) {
        ExitInfo->TimeLine[i] = -1;
    }

    for (i = 0; i < 12; i++) {
        PassMinutes[0][i] = 0;
        PassMinutes[1][i] = 0;
        ShotMinutes[0][i] = 0;
        ShotMinutes[1][i] = 0;
    }

    RecordGameEvent = 0;

    if (ReplayStyle == 3) {
        which_way = 0;
        match_portion = 0;
        play_a_half();
    } else {
        kickoff_team = 1;
        which_way = 0;
        match_portion = 0;
        play_a_half();

        for (i = 0; i < 2; i++) {
            TeamInfoT *Team;    // our name

            Team = &Info->TeamInfo[i];
            if (Team->HumanManaged != OFF) {
                InGameSubstitutionMenus(i);
            }
        }

        kickoff_team = 0;
        which_way = 1;
        match_portion = 1;
        play_a_half();

        if (GameExtraTime && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
            for (i = 0; i < 2; i++) {
                TeamInfoT *Team;    // our name

                Team = &Info->TeamInfo[i];
                if (Team->HumanManaged != OFF) {
                    InGameSubstitutionMenus(i);
                }
            }

            kickoff_team = 1;
            which_way = 0;
            match_portion = 2;
            play_a_half();

            for (i = 0; i < 2; i++) {
                TeamInfoT *Team;    // our name

                Team = &Info->TeamInfo[i];
                if (Team->HumanManaged != OFF) {
                    InGameSubstitutionMenus(i);
                }
            }

            kickoff_team = 0;
            which_way = 1;
            match_portion = 3;
            play_a_half();
        } else if (GameSuddenDeath && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
            for (i = 0; i < 2; i++) {
                TeamInfoT *Team;    // our name

                Team = &Info->TeamInfo[i];
                if (Team->HumanManaged != OFF) {
                    InGameSubstitutionMenus(i);
                }
            }

            kickoff_team = 1;
            which_way = 0;
            match_portion = 2;
            play_a_half();

            if (GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
                for (i = 0; i < 2; i++) {
                    TeamInfoT *Team;    // our name

                    Team = &Info->TeamInfo[i];
                    if (Team->HumanManaged != OFF) {
                        InGameSubstitutionMenus(i);
                    }
                }

                kickoff_team = 0;
                which_way = 1;
                match_portion = 3;
                play_a_half();
            }
        }

        if (GamePenalties) {
            if ((GameAwayGoals && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1] &&
                    GameOldGoals[0] * 2 + gamegoals[0] == GameOldGoals[1] + gamegoals[1] + gamegoals[1]) ||
                    (!GameAwayGoals && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1])) {
                InGameShootoutMenu();
                which_way = 0;
                match_portion = 4;
                play_a_half();
            }
        }
    }

    EndGame = 1;

    FindManOfTheMatch(&mom_team, &man_of_match);
    for (teamno = 0; teamno < 2; teamno++) {
        TeamRet = &ExitInfo->TeamReturn[teamno];
        TeamRet->ManOfMatch = -1;
        TeamRet->Possession = possession_team[teamno];
        TeamRet->ShotsOnTarget = GoodShots[teamno];
        TeamRet->ShotsOffTarget = shots_team[teamno] - GoodShots[teamno];
        TeamRet->Corners = corners_team[teamno];

        if (teamno == mom_team) {
            TeamRet->ManOfMatch = sprite[man_of_match + teamno * 16].RealNo;
        }

        for (i = 0; i < 12; i++) {
            TeamRet->PassMinutes[i] = PassMinutes[teamno][i];
            TeamRet->ShotMinutes[i] = ShotMinutes[teamno][i];
        }
    }

    uninit_game();
}
