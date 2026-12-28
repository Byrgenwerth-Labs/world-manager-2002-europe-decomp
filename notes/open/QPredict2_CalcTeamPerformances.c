// QPredict2_CalcTeamPerformances (menus/predict1.c, 952 bytes): 0 of 238 instructions differ, but the content of one statement can't be seen
//
// OPEN: what stood in the place of the statement "chance_pts = 100 / total_chances;". The original divides by total_chances there (1335B8 to 1335C8,
// line 2069) and nothing uses the result, so the compiler has removed the division and kept only its test for 0. What was divided can't be seen: 100,
// 1000, chance_pts * 100, goal_pts * 100, team_perf[team].defence and total_chances itself give the same code. The shots and goals of the two teams
// do not (12 to 125 of 238 instructions differ), and without the statement 17 differ.
/*
================
QPredict2_CalcTeamPerformances

How well the goalkeeper, defence, midfield and attack of both teams did, by the shots and goals on both sides
================
*/
static void QPredict2_CalcTeamPerformances(TeamPerformanceT *home_perf, TeamPerformanceT *away_perf)
{
    TeamPerformanceT team_perf[2];
    short total_chances;
    long attacking;
    short chance_pts;
    short team;
    short on_target_pts;
    short goal_pts;
    short conceded_pts;
    short defence_pts;
    long defending;    // our name
    long share;    // our name
    short points;    // our name

    total_chances = Team_MatchInfo[0].Shots + Team_MatchInfo[1].Shots;

    for (team = 0; team < 2; team++) {
        team_perf[team].keeper = 65;
        team_perf[team].defence = 75;
        team_perf[team].midfield = 45;
        team_perf[team].attack = 45;

        if (Team_MatchInfo[team].Shots >= 10) {
            chance_pts = 20;
        } else {
            chance_pts = Team_MatchInfo[team].Shots * 2;
        }
        team_perf[team].defence += chance_pts / 5;
        team_perf[team].midfield += chance_pts;
        team_perf[team].attack += chance_pts / 2;

        if (Team_MatchInfo[team].ShotsOnTarget >= 5) {
            on_target_pts = 10;
        } else {
            on_target_pts = Team_MatchInfo[team].ShotsOnTarget * 2;
        }
        team_perf[team].defence += on_target_pts / 5;
        team_perf[team].midfield += on_target_pts / 2;
        team_perf[team].attack += on_target_pts;

        if (Team_MatchInfo[team].Goals >= 5) {
            goal_pts = 10;
        } else {
            goal_pts = Team_MatchInfo[team].Goals * 2;
        }
        team_perf[team].defence += goal_pts / 4;
        team_perf[team].midfield += goal_pts / 2;
        team_perf[team].attack += goal_pts;

        if (Team_MatchInfo[team ^ 1].Goals >= 5) {
            conceded_pts = -20;
        } else {
            conceded_pts = Team_MatchInfo[team ^ 1].Goals * -4;
        }
        team_perf[team].defence += conceded_pts;
        team_perf[team].midfield += conceded_pts / 2;
        team_perf[team].attack += conceded_pts / 5;

        if (total_chances > 0) {
            chance_pts = 100 / total_chances;
            attacking = (TeamAttrib[team ^ 1].Finishing + TeamAttrib[team ^ 1].Aerial) / 2;
            defending = TeamAttrib[team].Defensive;
            share = (50 - defending * 100 / (attacking + defending)) * 2;
            points = share / 10 + 8;
            points -= Team_MatchInfo[team ^ 1].Shots;
            defence_pts = points * 2;
            if (defence_pts >= 10) {
                defence_pts = 10;
            }
            if (Team_MatchInfo[team ^ 1].Goals == 0) {
                defence_pts += 5;
            }
            team_perf[team].keeper += defence_pts / 2;
            team_perf[team].defence += defence_pts;
            team_perf[team].midfield += defence_pts / 2;
            team_perf[team].attack += defence_pts / 5;
        }
    }

    *home_perf = team_perf[0];
    *away_perf = team_perf[1];
}
