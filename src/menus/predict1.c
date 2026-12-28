// predict1.c -- works out a match without playing it: the chances, goals, fouls, cards and injuries, and a mark for each player

#include "common.h"

// What becomes of a chance: the results of QPredict2_ScoringChance(). The names are ours
#define CHANCE_SAVED 0
#define CHANCE_SCORED 8
#define CHANCE_MISSED 10

void CodeMatch();    // InitQuickPredict2() hands over its number uncut, so what it saw had no parameters

static void InitQuickPredict2(short home_team, short away_team, short extra_time, short sudden_death, short pens);
static short QPredict2_GetKeepingAbility(short team, short player);
static short QPredict2_GetPenTakingAbility(short team, short player);
static short QPredict2_ScoringChance(short team, short player, short ball_from, short *how_scored);
static void QPredict2_CalcPerformance(short match_duration);
static short QPredict2_CheckCardStatus(short team, short player, short minute);
static void InitQP2Tactics(void);
static short QPredict2_GetTeamDefence(short team);
static short QPredict2_GetDefensiveAbility(short team, short player);
static short QPredict2_GetTeamBallwinning(short team);
static short QPredict2_GetBallwinningAbility(short team, short player);
static short QPredict2_GetTeamCreativity(short team);
static short QPredict2_GetCreativeAbility(short team, short player);
static short QPredict2_GetTeamFinishing(short team);
static short QPredict2_GetFinishingAbility(short team, short player);
static short QPredict2_GetTeamAerialFinishing(short team);
static short QPredict2_GetAerialAbility(short team, short player);
static void QPredict2_GoalScored(short team, short how_scored, short minute);
static void QPredict2_ReturnMatchStats(void);
static void QPredict2_DoPenaltyShootOut(void);
static void QPredict2_MatchStats(short match_duration);
static void QPredict2_CalcTeamPerformances(TeamPerformanceT *home_perf, TeamPerformanceT *away_perf);
static void QPredict2_ScalePerformances(short *best_perf);
static void QPredict2_FindManOfTheMatch(short best_perf, short *mom_team, short *mom_plr);
static short QPredict2_FindPlayerForScoringChance(short team, short player, short ball_from);
static short QPredict2_FindScoringChanceCreator(short team);
static short QPredict2_FindOwnGoalScorer(short team);
static short QPredict2_GetAvTeamAggression(short team);
static short QPredict2_GetAvTeamResilience(short team);
static short QPredict2_FindPlayerForInjuryChance(short team);
static short QPredict2_FindGuiltyPlayer(short team);
static void QPredict2_PunishOffender(short team, short player, short card_shown, short minute);
static short QPredict2_GetInjuryType(short team, short player);
static void QPredict2_CalcFatigue(short minute);
static short ModifyAbilityAccordingToFactor(short stat, short factor_stat, short min_effect, short max_effect);
static short ModifyAbilityAccordingToSpirit(short team, short player, short stat, short max_effect);
static void QPredict2_RecordEvent(short event_type, short team, short player, short minute);
static void SetupMinorInjuryTypes(void);

DefensiveStatsT DefensiveWeighting[7] = {
    { 0, 9, 9, 7, 5, 7, 7, 9 },
    { 0, 9, 7, 6, 3, 6, 9, 7 },
    { 0, 4, 4, 4, 1, 1, 4, 4 },
    { 0, 3, 3, 3, 0, 0, 3, 3 },
    { 0, 2, 2, 2, 0, 0, 2, 2 },
    { 0, 1, 1, 1, 0, 0, 1, 1 },
    { 9, 2, 9, 9, 9, 7, 9, 7 }
};
BallwinningStatsT BallwinningWeighting[7] = {
    { 4, 2, 3, 3 },
    { 7, 3, 5, 4 },
    { 9, 6, 7, 6 },
    { 7, 5, 6, 4 },
    { 5, 4, 5, 2 },
    { 3, 3, 3, 1 },
    { 1, 1, 1, 1 }
};
CreativeStatsT CreativeWeighting[7] = {
    { 2, 2, 2, 2, 1, 2, 1, -1 },
    { 4, 4, 4, 4, 6, 4, 6, -2 },
    { 6, 6, 6, 5, 4, 4, 2, -3 },
    { 9, 9, 6, 7, 7, 6, 6, -7 },
    { 7, 7, 9, 9, 9, 7, 6, -9 },
    { 2, 4, 7, 9, 7, 7, 6, -8 },
    { 3, 3, 3, 0, 0, 2, 0, 0 }
};
int8 FinishingWeighting[7] = { 1, 2, 4, 6, 8, 9, 0 };
int8 AerialWeighting[7] = { 2, 1, 2, 5, 7, 9, 0 };
short PredictMatchSlot;
RefereesPersonalityT RefStats;
static short A;
static PerformanceAreasT PlayerQuality[2][16];
static TeamAttribsT TeamAttrib[2];
static int8 NumMinorInjuries;
static int8 MinorInjuries[29];

/*
================
InitQuickPredict2

Gets everything ready for a match that is only worked out: teams, tactics, referee, and what happens when it ends in a draw
================
*/
static void InitQuickPredict2(short home_team, short away_team, short extra_time, short sudden_death, short pens)
{
    short i;
    short j;

    if (flag.MonitorMatch) {
        MonitoredMatches++;
    }
    PM2000_CheckMultitaskPredictStatus();
    SetupTeamMatchInfo(home_team, away_team);
    InitQP2Tactics();

    if (flag.MonitorMatch) {
        CodeMatch(MonitoredMatches - 1, home_team, away_team, Team_MatchInfo[0].OldGoals, Team_MatchInfo[1].OldGoals);
    }

    SetupTempPlayerStats();
    SetupRefereeStats();
    SetupMinorInjuryTypes();
    GoalScorer = -1;

    flag.CupMatch = FALSE;
    flag.SecondLeg = FALSE;
    flag.AwayGoalsCountAfter90mins = TRUE;
    flag.ExtraTimeNeeded = FALSE;
    flag.GoldenGoalRule = FALSE;
    flag.PenaltiesNeeded = FALSE;
    flag.InExtraTime = FALSE;
    flag.InjuredPlayers = 0;
    flag.GoldenGoalScored = FALSE;

    if (extra_time || sudden_death || pens) {
        flag.CupMatch = TRUE;
        if (GetEnterInfo()->PlayOptions.AwayGoalsRule != OFF) {
            flag.SecondLeg = TRUE;
            if (PMW_GetNationBase() == NATION_ENGLAND && GetCupNumberForComp(CompetitionType) == 1) {
                flag.AwayGoalsCountAfter90mins = FALSE;
            }
        }
        if (extra_time) {
            flag.ExtraTimeNeeded = TRUE;
        }
        if (sudden_death) {
            flag.GoldenGoalRule = TRUE;
        }
        if (pens) {
            flag.PenaltiesNeeded = TRUE;
        }
    }

    for (j = 0; j < 2; j++) {
        for (i = 0; i < SizeOfMatchSquad; i++) {
            Player_MatchStats[j][i].PosInSquad = i;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            PlayerQuality[i][j].Defensive = 0;
            PlayerQuality[i][j].Ballwinning = 0;
            PlayerQuality[i][j].Creative = 0;
            PlayerQuality[i][j].Finishing = 0;
            PlayerQuality[i][j].Aerial = 0;
            PlayerQuality[i][j].Keeping = 0;
        }
    }
    PM2000_CheckMultitaskPredictStatus();
}

/*
====================
PredictMatchControl

Works out a match and hands the result to the game. Each team gets a number of chances from its share of the ball; then the time goes on in steps that are
as long as the shortest distance between two events (fouls, knocks and chances) of the two teams.
====================
*/
void PredictMatchControl(short home_team, short away_team, short competition, short extra_time, short sudden_death, short pens, short record)
{
    short team;
    short i;
    short j;
    long attacking;
    long bollox;
    short creator;
    short attacker;
    short ball_from;
    short possession[2];
    short chances[2];
    short chance_frequency[2];
    short what_happened;
    short knocks[2];
    short knock_frequency[2];
    short foul_frequency[2];
    short minutes[2] = { 90, 30 };
    short time_played;
    short check_freq;
    short kick_off;
    short last_chance[2];
    short last_knock[2];
    short last_foul[2];
    short freqs[6];
    short period;
    short offender;
    short victim;
    short minute;
    short fouls;
    short max_knocks;
    short game_over;
    short freekick_given;
    short shots;
    short hard_knock_factor[2];
    short card_chance;
    short match_duration;
    short how_scored;
    short minute_range;
    short human_team;
    short broken_bones;
    short fatigue_check;
    short penalties;    // our name. It is never more than 0

    flag.HumanMatch = FALSE;
    flag.ShowMatch = FALSE;
    flag.MonitorMatch = FALSE;
    IncidentNo = 0;
    if (record) {
        flag.MonitorMatch = TRUE;
    }

    human_team = PMW_FindHumanTeam();
    if (competition != FIXTURE_FRIENDLY) {
        if (human_team == home_team || human_team == away_team) {
            flag.HumanMatch = TRUE;
            if (human_team == home_team) {
                flag.HumanTeam = 0;
            } else {
                flag.HumanTeam = 1;
            }
        }
    }

    CompetitionType = competition;
    period = 0;
    InitQuickPredict2(home_team, away_team, extra_time, sudden_death, pens);
    game_over = FALSE;
    penalties = 0;
    fatigue_check = 15;

    for (team = 0; team < 2; team++) {
        TeamAttrib[team].Aggression = QPredict2_GetAvTeamAggression(team);
        TeamAttrib[team].Resilience = QPredict2_GetAvTeamResilience(team);
        TeamAttrib[team].Defensive = QPredict2_GetTeamDefence(team);
        TeamAttrib[team].Ballwinning = QPredict2_GetTeamBallwinning(team);
        TeamAttrib[team].Creative = QPredict2_GetTeamCreativity(team);
        TeamAttrib[team].Finishing = QPredict2_GetTeamFinishing(team);
        TeamAttrib[team].Aerial = QPredict2_GetTeamAerialFinishing(team);
    }

    do {
        for (team = 0; team < 2; team++) {
            possession[team] = 0;
            chances[team] = 2;

            bollox = TeamAttrib[team].Creative + TeamAttrib[team ^ 1].Ballwinning;
            if (bollox <= 0) {
                bollox = 1;
            }
            for (i = 0; i < 140; i++) {
                if (rand() % bollox < TeamAttrib[team].Creative) {
                    possession[team]++;
                }
            }
            possession[team] = possession[team] * (minutes[period] << 2) / 3000;
            attacking = (TeamAttrib[team].Finishing + TeamAttrib[team].Aerial) / 2;
            for (i = 0; i < possession[team]; i++) {
                bollox = attacking + TeamAttrib[team ^ 1].Defensive;
                if (bollox == 0) {
                    bollox = 1;
                }
                if (rand() % bollox < attacking) {
                    chances[team]++;
                }
            }
        }

        while (chances[0] > 10 && chances[1] > 10) {
            chances[0]--;
            chances[1]--;
        }

        if (period == 1) {
            kick_off = minutes[0];
            match_duration = minutes[0] + minutes[1];
        } else {
            kick_off = 0;
            match_duration = minutes[0];
        }

        for (team = 0; team < 2; team++) {
            knocks[team] = TeamAttrib[team ^ 1].Aggression + 50 - TeamAttrib[team].Resilience;
            hard_knock_factor[team] = 5;
            if (knocks[team] < 5) {
                knocks[team] = 5;    // BUG: max_knocks has no value then
            } else {
                max_knocks = minutes[period] / 4;
                if (knocks[team] > max_knocks) {
                    knocks[team] = max_knocks;
                }
            }
            if (knocks[team] >= max_knocks * 3 / 4) {
                hard_knock_factor[team] = 6;
            }
            knock_frequency[team] = minutes[period] / knocks[team];
            last_knock[team] = kick_off;

            broken_bones = TeamAttrib[team].Aggression * minutes[period] / 300;
            if (broken_bones < 5) {
                broken_bones = 5;
            }
            foul_frequency[team] = minutes[period] / broken_bones;
            last_foul[team] = kick_off;
            chance_frequency[team] = minutes[period] / (chances[team] + 1);
            last_chance[team] = kick_off;

            freqs[0] = foul_frequency[0];
            freqs[1] = foul_frequency[1];
            freqs[2] = knock_frequency[0];
            freqs[3] = knock_frequency[1];
            freqs[4] = chance_frequency[0];
            freqs[5] = chance_frequency[1];
            check_freq = 90;
            for (i = 0; i < 6; i++) {
                if (freqs[i] < check_freq) {
                    check_freq = freqs[i];
                }
            }
            if (check_freq < 4) {
                check_freq = 4;
            }
        }

        time_played = kick_off + check_freq;
        while (!game_over) {
            team = rand() % 2;
            if (time_played >= match_duration) {
                minute = match_duration;
            } else {
                minute_range = check_freq - 2;
                minute = time_played - check_freq + rand() % minute_range + 1;
            }
            if (fatigue_check < time_played) {
                fatigue_check += 15;
                QPredict2_CalcFatigue(fatigue_check);
            }

            for (i = 0; i < 2; i++) {
                freekick_given = FALSE;
                shots = 1;
                if (time_played >= 60) {
                    DoTacticalSubs(team, minute, match_duration);
                }

                if (time_played >= last_foul[team] + foul_frequency[team]) {
                    offender = QPredict2_FindGuiltyPlayer(team);
                    if (rand() % (250 - Player_MatchStats[team][offender].Aggression) == 0 && minute >= 10) {
                        Player_MatchStats[team][offender].Report.CynicalFouls++;
                        freekick_given = TRUE;
                        QPredict2_PunishOffender(team, offender, 3, minute);
                        shots = 2;
                    } else {
                        if (rand() % (penalties * 50 + 150) == 0) {
                            QPredict2_FindPlayerForScoringChance(team ^ 1, -1, BALL_FROM_THROUGH_BALL);
                            card_chance = rand() % 110;    // nothing uses it, nor the player. A penalty that came to nothing?
                        }
                        Player_MatchStats[team][offender].Report.MinorFouls++;
                    }
                    last_foul[team] = time_played;
                }

                if (time_played >= last_knock[team] + knock_frequency[team]) {
                    offender = QPredict2_FindGuiltyPlayer(team ^ 1);
                    victim = QPredict2_FindPlayerForInjuryChance(team);
                    Player_MatchStats[team][victim].Report.KnocksTaken++;
                    if (rand() % 200 < Player_MatchStats[team ^ 1][offender].Aggression) {
                        Player_MatchStats[team ^ 1][offender].Report.DirtyFouls++;
                        fouls = 0;
                        for (j = 0; j < 5; j++) {
                            if (rand() % 200 < Player_MatchStats[team ^ 1][offender].Aggression
                                && rand() % 200 >= Player_MatchStats[team ^ 1][offender].Intelligence + 95) {
                                fouls++;
                            }
                        }
                        if (fouls >= 3) {
                            Player_MatchStats[team][victim].Report.KickedToFuck += Player_MatchStats[team ^ 1][offender].Aggression / 3 + rand() % 30;
                        } else {
                            Player_MatchStats[team][victim].Report.KickedToFuck +=
                                Player_MatchStats[team ^ 1][offender].Aggression / hard_knock_factor[team ^ 1];
                        }
                    } else {
                        Player_MatchStats[team ^ 1][offender].Report.GeneralFouls++;
                        Player_MatchStats[team][victim].Report.KickedToFuck += Player_MatchStats[team ^ 1][offender].Aggression / 8;
                    }

                    card_chance = 2000 / (Player_MatchStats[team ^ 1][offender].Aggression + 20);
                    if (rand() % (card_chance + 5) == 0) {
                        QPredict2_PunishOffender(team ^ 1, offender, 1, minute);
                    }

                    if (Player_MatchStats[team][victim].Report.KickedToFuck >= Player_MatchStats[team][victim].Resilience && flag.InjuredPlayers < 2
                        && Team_MatchInfo[team].SubsUsed < 3) {
                        Player_MatchStats[team][victim].Report.Injury = QPredict2_GetInjuryType(team, victim);
                        Player_MatchStats[team][victim].Report.Injured = 2;
                        flag.InjuredPlayers++;
                        TakePlayerOffPitch(team, victim, STRETCHERED_OFF, minute);
                        DoComputerTeamSubs(team, victim, minute, 0);
                        CheckForKickTakerAssignment(team, victim);
                        CheckForKickTakerAssignment(team, Team_MatchInfo[team].Goalkeeper);
                    }
                    last_knock[team] = time_played;
                    if (minute < match_duration) {
                        minute++;
                    }
                }

                if (time_played == check_freq || time_played >= last_chance[team] + chance_frequency[team] || freekick_given) {
                    while (shots > 0) {
                        if (freekick_given) {
                            ball_from = BALL_FROM_DIRECT_FREEKICK;
                            creator = -1;
                            attacker = Team_MatchInfo[team].DirectFreeKickTaker;
                        } else {
                            last_chance[team] = time_played;
                            creator = QPredict2_FindScoringChanceCreator(team);
                            if (Get_X_Zone(Player_MatchStats[team][creator].Xpos) == 0 || Get_X_Zone(Player_MatchStats[team][creator].Xpos) == 4) {
                                ball_from = BALL_FROM_CROSS;
                            } else {
                                ball_from = BALL_FROM_THROUGH_BALL;
                            }
                            attacker = QPredict2_FindPlayerForScoringChance(team, creator, ball_from);
                        }
                        shots--;

                        what_happened = QPredict2_ScoringChance(team, attacker, ball_from, &how_scored);
                        if (what_happened == CHANCE_SCORED) {
                            if (how_scored == OWN_GOAL) {
                                GoalScorer = QPredict2_FindOwnGoalScorer(team ^ 1);
                            } else {
                                GoalScorer = attacker;
                                LastPlayerInPossession.Player = creator;
                            }
                            QPredict2_GoalScored(team, how_scored, minute);
                            if (flag.GoldenGoalScored) {
                                time_played = match_duration;
                                match_duration = minute;
                                i = 2;
                                shots = 0;
                            }
                            if (freekick_given) {
                                shots = 0;
                            }
                        } else if (ball_from == BALL_FROM_PENALTY) {
                            MissedPenalty(team, attacker, what_happened, minute);
                        }

                        if (time_played - minute >= 2) {
                            minute_range = time_played - minute - 1;
                            if (minute_range > 0) {
                                minute = minute + rand() % minute_range + 1;
                            } else {
                                minute++;
                            }
                        }
                        if (minute > match_duration) {
                            minute = match_duration;
                        }
                    }
                }
                team ^= 1;
            }

            if (time_played > match_duration + check_freq) {
                game_over = TRUE;
            }
            time_played += check_freq;
        }

        if (!flag.GoldenGoalScored) {
            if (flag.CupMatch) {
                if (period == 0) {
                    if (flag.SecondLeg) {
                        CheckAwayGoals();
                    } else if (Team_MatchInfo[0].Goals != Team_MatchInfo[1].Goals) {
                        flag.ExtraTimeNeeded = FALSE;
                        flag.PenaltiesNeeded = FALSE;
                    }
                    if (flag.ExtraTimeNeeded) {
                        flag.InExtraTime = TRUE;
                        period = 1;
                        game_over = FALSE;
                    }
                } else if (Team_MatchInfo[0].Goals + Team_MatchInfo[0].OldGoals != Team_MatchInfo[1].Goals + Team_MatchInfo[1].OldGoals) {
                    flag.PenaltiesNeeded = FALSE;
                }
            }
        }
    } while (!game_over);

    if (flag.CupMatch) {
        if (flag.SecondLeg) {
            CheckAwayGoals();
        }
        if (flag.PenaltiesNeeded) {
            QPredict2_DoPenaltyShootOut();
        }
    }
    QPredict2_MatchStats(match_duration);
    QPredict2_ReturnMatchStats();
    ViewSquad = human_team;
}

/*
================
InitQP2Tactics

Turns the squares of both teams' tactics into places on the pitch
================
*/
static void InitQP2Tactics(void)
{
    short team;
    short pos;
    PlayerTacticsT *ComputerTactics;
    short y;    // our name

    for (team = 0; team < 2; team++) {
        PlayerMatchTactics[team][0].Position = GOALKEEPER;
        PlayerMatchTactics[team][0].HoldX = PlayerMatchTactics[team][0].RunToX = 25;
        PlayerMatchTactics[team][0].HoldY = PlayerMatchTactics[team][0].RunToY = 0;

        ComputerTactics = InGameTactics[team];
        for (pos = 1; pos < 11; pos++) {
            y = ComputerTactics[pos].HoldY;
            ConvertTacticPosToCoords(ComputerTactics[pos].HoldX, y,
                    &PlayerMatchTactics[team][pos].HoldX, &PlayerMatchTactics[team][pos].HoldY);
            PlayerMatchTactics[team][pos].Position = GetPlayingPosition(y / 3);
            ConvertTacticPosToCoords(ComputerTactics[pos].RunToX, ComputerTactics[pos].RunToY,
                    &PlayerMatchTactics[team][pos].RunToX, &PlayerMatchTactics[team][pos].RunToY);
        }
    }
    SetupTeamFormation();
}

/*
================
QPredict2_GetTeamDefence

What the players on the pitch are worth together in defence. Notes the ability of each player of the squad in PlayerQuality[].
================
*/
static short QPredict2_GetTeamDefence(short team)
{
    short i;
    short strength;
    short ability;    // our name

    strength = 1;
    for (i = 0; i < SizeOfMatchSquad; i++) {
        ability = QPredict2_GetDefensiveAbility(team, i);
        PlayerQuality[team][i].Defensive = ability;
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            strength += ability;
        }
    }
    return strength;
}

/*
================
QPredict2_GetDefensiveAbility

How well a player defends, at least 1. His place in the team decides what counts how much; tiredness and bad spirit take something off, or good spirit
adds to it.
================
*/
static short QPredict2_GetDefensiveAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Keeping * DefensiveWeighting[playing_pos].Keeping;
    ability += Player_MatchStats[team][player].Tackling * DefensiveWeighting[playing_pos].Tackling;
    ability += Player_MatchStats[team][player].Heading * DefensiveWeighting[playing_pos].Heading;
    ability += Player_MatchStats[team][player].Control * DefensiveWeighting[playing_pos].Control;
    ability += Player_MatchStats[team][player].Agility * DefensiveWeighting[playing_pos].Agility;
    ability += Player_MatchStats[team][player].Composure * DefensiveWeighting[playing_pos].Composure;
    ability += Player_MatchStats[team][player].Intelligence * DefensiveWeighting[playing_pos].Intelligence;
    ability += Player_MatchStats[team][player].Experience * DefensiveWeighting[playing_pos].Experience;

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetKeepingAbility

How well a goalkeeper keeps, like QPredict2_GetDefensiveAbility()
================
*/
static short QPredict2_GetKeepingAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Keeping * DefensiveWeighting[playing_pos].Keeping;
    ability += Player_MatchStats[team][player].Heading * DefensiveWeighting[playing_pos].Heading;
    ability += Player_MatchStats[team][player].Control * DefensiveWeighting[playing_pos].Control;
    ability += Player_MatchStats[team][player].Agility * DefensiveWeighting[playing_pos].Agility;
    ability += Player_MatchStats[team][player].Intelligence * DefensiveWeighting[playing_pos].Intelligence;
    ability += Player_MatchStats[team][player].Experience * DefensiveWeighting[playing_pos].Experience;

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetTeamBallwinning

The same for winning the ball
================
*/
static short QPredict2_GetTeamBallwinning(short team)
{
    short i;
    short strength;
    short ability;    // our name

    strength = 1;
    for (i = 0; i < SizeOfMatchSquad; i++) {
        ability = QPredict2_GetBallwinningAbility(team, i);
        PlayerQuality[team][i].Ballwinning = ability;
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            strength += ability;
        }
    }
    return strength;
}

/*
================
QPredict2_GetBallwinningAbility

How well a player wins the ball, like QPredict2_GetDefensiveAbility()
================
*/
static short QPredict2_GetBallwinningAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Tackling * BallwinningWeighting[playing_pos].Tackling;
    ability += Player_MatchStats[team][player].Aggression * BallwinningWeighting[playing_pos].Aggression;
    ability += Player_MatchStats[team][player].Pace * BallwinningWeighting[playing_pos].Pace;
    ability += Player_MatchStats[team][player].Experience * BallwinningWeighting[playing_pos].Experience;

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetTeamCreativity

The same for making chances
================
*/
static short QPredict2_GetTeamCreativity(short team)
{
    short i;
    short strength;
    short ability;    // our name

    strength = 1;
    for (i = 0; i < SizeOfMatchSquad; i++) {
        ability = QPredict2_GetCreativeAbility(team, i);
        PlayerQuality[team][i].Creative = ability;
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            strength += ability;
        }
    }
    return strength;
}

/*
================
QPredict2_GetCreativeAbility

How well a player makes chances, like QPredict2_GetDefensiveAbility(). Greed counts against him.
================
*/
static short QPredict2_GetCreativeAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Vision * CreativeWeighting[playing_pos].Vision;
    ability += Player_MatchStats[team][player].Passing * CreativeWeighting[playing_pos].Passing;
    ability += Player_MatchStats[team][player].Intelligence * CreativeWeighting[playing_pos].Intelligence;
    ability += Player_MatchStats[team][player].Pace * CreativeWeighting[playing_pos].Pace;
    ability += Player_MatchStats[team][player].Dribbling * CreativeWeighting[playing_pos].Dribbling;
    ability += Player_MatchStats[team][player].Control * CreativeWeighting[playing_pos].Control;
    ability += Player_MatchStats[team][player].Agility * CreativeWeighting[playing_pos].Agility;
    ability += Player_MatchStats[team][player].Greed * CreativeWeighting[playing_pos].Greed;

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetTeamFinishing

The same for shooting
================
*/
static short QPredict2_GetTeamFinishing(short team)
{
    short i;
    short strength;
    short ability;    // our name

    strength = 1;
    for (i = 0; i < SizeOfMatchSquad; i++) {
        ability = QPredict2_GetFinishingAbility(team, i);
        PlayerQuality[team][i].Finishing = ability;
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            strength += ability;
        }
    }
    return strength;
}

/*
================
QPredict2_GetFinishingAbility

How well a player shoots, like QPredict2_GetDefensiveAbility(). The goalkeeper has a weight of 0.
================
*/
static short QPredict2_GetFinishingAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Shooting * FinishingWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Composure * FinishingWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Control * FinishingWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Deadball * FinishingWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Power * FinishingWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Experience * FinishingWeighting[playing_pos];

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetPenTakingAbility

How well a player takes a penalty
================
*/
static short QPredict2_GetPenTakingAbility(short team, short player)
{
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    ability = Player_MatchStats[team][player].Shooting * FinishingWeighting[FORWARD_UP];
    ability += Player_MatchStats[team][player].Composure * FinishingWeighting[FORWARD_UP];
    ability += Player_MatchStats[team][player].Deadball * FinishingWeighting[FORWARD_UP];
    ability *= 2;

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_GetTeamAerialFinishing

The same for headers
================
*/
static short QPredict2_GetTeamAerialFinishing(short team)
{
    short i;
    short strength;
    short ability;    // our name

    strength = 1;
    for (i = 0; i < SizeOfMatchSquad; i++) {
        ability = QPredict2_GetAerialAbility(team, i);
        PlayerQuality[team][i].Aerial = ability;
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            strength += ability;
        }
    }
    return strength;
}

/*
================
QPredict2_GetAerialAbility

How well a player heads a cross at the goal, like QPredict2_GetDefensiveAbility(). The goalkeeper has a weight of 0.
================
*/
static short QPredict2_GetAerialAbility(short team, short player)
{
    short tactic_index;    // our name
    short playing_pos;    // our name
    short ability;    // our name
    short fatigue_effect;    // our name
    short spirit_effect;    // our name

    tactic_index = Player_MatchStats[team][player].TacticIndex;
    playing_pos = PlayerMatchTactics[team][tactic_index].Position;

    ability = Player_MatchStats[team][player].Heading * AerialWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Agility * AerialWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Composure * AerialWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Control * AerialWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Power * AerialWeighting[playing_pos];
    ability += Player_MatchStats[team][player].Experience * AerialWeighting[playing_pos];

    fatigue_effect = ability - ModifyAbilityAccordingToFactor(ability, Player_MatchStats[team][player].Stamina, 0, -20);
    spirit_effect = ability - ModifyAbilityAccordingToSpirit(team, player, ability, 10);
    ability -= fatigue_effect + spirit_effect;
    if (ability < 1) {
        ability = 1;
    }
    return ability;
}

/*
================
QPredict2_ScoringChance

What becomes of a chance: CHANCE_SCORED, CHANCE_SAVED or CHANCE_MISSED. After a goal how_scored has its kind (TypeOfShotT). An own goal can only
come from a cross.
================
*/
static short QPredict2_ScoringChance(short team, short player, short ball_from, short *how_scored)
{
    short shooting;
    short bollox;
    short not_saved;
    short saved;
    short i;
    short outcome;
    short on_target;
    short attackers_adv;

    on_target = FALSE;
    Team_MatchInfo[team].Shots++;

    switch (ball_from) {
    case BALL_FROM_CROSS:
        shooting = QPredict2_GetAerialAbility(team, player);
        attackers_adv = shooting / 4;
        if (rand() % 150 < Player_MatchStats[team][player].Heading + 30) {
            on_target = TRUE;
        }
        break;

    case BALL_FROM_THROUGH_BALL:
        shooting = QPredict2_GetFinishingAbility(team, player);
        attackers_adv = shooting / 5;
        if (rand() % 150 < Player_MatchStats[team][player].Shooting + 20) {
            on_target = TRUE;
        }
        break;

    case BALL_FROM_PENALTY:
        shooting = QPredict2_GetPenTakingAbility(team, player);
        attackers_adv = 4000;
        Player_MatchStats[team ^ 1][Team_MatchInfo[team ^ 1].Goalkeeper].Report.PensFaced++;
        for (i = 0; i < 5; i++) {
            if (rand() % 150 < Player_MatchStats[team][player].Deadball + 45 && rand() % 150 < Player_MatchStats[team][player].Shooting + 45 &&
                    rand() % 150 < Player_MatchStats[team][player].Composure + 45) {
                on_target = TRUE;
                break;
            }
        }
        break;

    case BALL_FROM_DIRECT_FREEKICK:
        shooting = QPredict2_GetFinishingAbility(team, player);
        attackers_adv = 0;
        if (rand() % 150 < Player_MatchStats[team][player].Deadball + 30) {
            on_target = TRUE;
        }
        break;

    default:
        shooting = QPredict2_GetFinishingAbility(team, player);
        attackers_adv = 0;
        if (rand() % 150 < Player_MatchStats[team][player].Shooting + 30) {
            on_target = TRUE;
        }
        break;
    }

    if (on_target) {
        Team_MatchInfo[team].ShotsOnTarget++;
        Player_MatchStats[team][player].Report.ShotsOnTarget++;
        bollox = QPredict2_GetKeepingAbility(team ^ 1, Team_MatchInfo[team ^ 1].Goalkeeper);
        shooting += attackers_adv;
        bollox = shooting + bollox;
        if (bollox > 0) {
            saved = 0;
            not_saved = 0;
            for (i = 0; i < 7; i++) {
                if (rand() % bollox < shooting) {
                    not_saved++;
                } else {
                    saved++;
                }
            }
            if (not_saved > saved) {
                outcome = CHANCE_SCORED;
                if (ball_from == BALL_FROM_PENALTY) {
                    *how_scored = PENALTY_KICK;
                } else if (ball_from == BALL_FROM_DIRECT_FREEKICK) {
                    *how_scored = DIRECT_FREEKICK;
                } else {
                    *how_scored = CLOSE_RANGE_SHOT;
                }
            } else {
                outcome = CHANCE_SAVED;
                Player_MatchStats[team ^ 1][Team_MatchInfo[team ^ 1].Goalkeeper].Report.ShotsHeld++;
                if (ball_from == BALL_FROM_PENALTY) {
                    Player_MatchStats[team ^ 1][Team_MatchInfo[team ^ 1].Goalkeeper].Report.PensSaved++;
                    flag.PenSaved = TRUE;
                }
            }
        } else {
            outcome = CHANCE_MISSED;
        }
    } else if (ball_from == BALL_FROM_CROSS && rand() % 250 == 0) {
        outcome = CHANCE_SCORED;
        *how_scored = OWN_GOAL;
    } else {
        outcome = CHANCE_MISSED;
        Player_MatchStats[team][player].Report.ShotsOnTarget++;    // BUG: this one was off target
    }
    return outcome;
}

/*
================
QPredict2_GoalScored

Notes a goal of GoalScorer for the team, with the player who had the ball last as the one who made it
================
*/
static void QPredict2_GoalScored(short team, short how_scored, short minute)
{
    short goal_no;

    if (flag.InExtraTime && flag.GoldenGoalRule) {
        flag.GoldenGoalScored = TRUE;
        flag.PenaltiesNeeded = FALSE;
    }

    flag.ScoringTeam = team;
    goal_no = Team_MatchInfo[team].Goals;
    Player_MatchStats[team ^ 1][Team_MatchInfo[team ^ 1].Goalkeeper].Report.GoalsConceded++;
    Team_MatchInfo[team].GoalInfo[goal_no].Scorer = GoalScorer;
    Team_MatchInfo[team].GoalInfo[goal_no].Time = minute;
    Team_MatchInfo[team].GoalInfo[goal_no].How = how_scored;
    Team_MatchInfo[team].GoalInfo[goal_no].IncidentNo = IncidentNo;

    Team_MatchInfo[team].Goals++;
    if (how_scored == OWN_GOAL) {
        Player_MatchStats[team ^ 1][GoalScorer].Report.OwnGoals++;
    } else {
        Player_MatchStats[team][GoalScorer].Report.Goals++;
    }
    Team_MatchInfo[team].GoalInfo[goal_no].AssistedBy = LastPlayerInPossession.Player;
    Player_MatchStats[team][LastPlayerInPossession.Player].Report.Assists++;

    if (flag.MonitorMatch) {
        if (how_scored == PENALTY_KICK) {
            QPredict2_RecordEvent(MATCH_EVENT_PENALTY, team, GoalScorer, minute);
        } else if (how_scored == OWN_GOAL) {
            QPredict2_RecordEvent(MATCH_EVENT_OWN_GOAL, team, GoalScorer, minute);
        } else {
            QPredict2_RecordEvent(MATCH_EVENT_GOAL, team, GoalScorer, minute);
        }
    }
    IncidentNo++;
    GoalScorer = -1;
}

/*
================
QPredict2_ReturnMatchStats

Hands the result over in the same form as a match that was played: what each player did, the goals, and the events that the reports are made of
================
*/
static void QPredict2_ReturnMatchStats(void)
{
    short team;
    short player;
    ExitGameInfoT *exit_info;
    TeamReturnT *team_info;
    short i;
    short event_no;
    PlayerRetInfoT *plr_info;    // our name

    exit_info = GetExitInfo();
    event_no = 0;
    for (i = 0; i < 200; i++) {
        exit_info->GameEvents[i].EventType = GAME_EVENT_NULL;
    }

    for (team = 0; team < 2; team++) {
        team_info = &exit_info->TeamReturn[team];

        for (player = 0; player < 16; player++) {
            plr_info = &team_info->PlayerRetInfo[player];
            plr_info->Performance = Player_MatchStats[team][player].Report.Performance;
            plr_info->Goals = Player_MatchStats[team][player].Report.Goals;
            plr_info->Cards = Player_MatchStats[team][player].Report.Cards;
            plr_info->Injury = Player_MatchStats[team][player].Report.Injury;
            plr_info->Tiredness = Player_MatchStats[team][player].Report.Fatigue / 3;
            A = plr_info->Tiredness;

            plr_info->MatchRecord.PlayerNo = Player_MatchStats[team][player].Report.PlayerNo;
            if (plr_info->MatchRecord.PlayerNo > 0) {
                plr_info->MatchRecord.Performance = Player_MatchStats[team][player].Report.Performance;
                plr_info->MatchRecord.Assists = Player_MatchStats[team][player].Report.Assists;
                plr_info->MatchRecord.Goals = Player_MatchStats[team][player].Report.Goals;
                plr_info->MatchRecord.GoalsConceded = Player_MatchStats[team][player].Report.GoalsConceded;
                plr_info->MatchRecord.Injury = Player_MatchStats[team][player].Report.Injury;
                plr_info->MatchRecord.Cards = Player_MatchStats[team][player].Report.Cards;
                plr_info->MatchRecord.Injured = Player_MatchStats[team][player].Report.Injured;
            }
        }

        team_info->Goals = Team_MatchInfo[team].Goals;
        team_info->PenGoals = Team_MatchInfo[team].PenGoals;

        for (i = 0; i < 20; i++) {
            if (Team_MatchInfo[team].GoalInfo[i].Scorer >= 0 && Team_MatchInfo[team].GoalInfo[i].Scorer < SizeOfMatchSquad) {
                if (Team_MatchInfo[team].GoalInfo[i].How == OWN_GOAL) {
                    exit_info->GameEvents[event_no].Player = Player_MatchStats[team ^ 1][Team_MatchInfo[team].GoalInfo[i].Scorer].Report.PlayerNo;
                    exit_info->GameEvents[event_no].Data = 7;
                } else {
                    exit_info->GameEvents[event_no].Player = Player_MatchStats[team][Team_MatchInfo[team].GoalInfo[i].Scorer].Report.PlayerNo;
                    if (Team_MatchInfo[team].GoalInfo[i].How == PENALTY_KICK) {
                        exit_info->GameEvents[event_no].Data = 5;
                    } else {
                        exit_info->GameEvents[event_no].Data = -1;
                    }
                }
                exit_info->GameEvents[event_no].EventType = GAME_EVENT_GOAL;
                exit_info->GameEvents[event_no].Team = team;
                exit_info->GameEvents[event_no].Time = Team_MatchInfo[team].GoalInfo[i].Time;
                event_no++;
            } else {
                break;
            }
        }

        for (i = 0; i < 4; i++) {
            if (Team_MatchInfo[team].SentOff[i].PlayerNo >= 0 && Team_MatchInfo[team].SentOff[i].PlayerNo < SizeOfMatchSquad) {
                exit_info->GameEvents[event_no].EventType = GAME_EVENT_RED_CARD;
                exit_info->GameEvents[event_no].Team = team;
                exit_info->GameEvents[event_no].Player = Player_MatchStats[team][Team_MatchInfo[team].SentOff[i].PlayerNo].Report.PlayerNo;
                exit_info->GameEvents[event_no].Time = Team_MatchInfo[team].SentOff[i].Time;
                exit_info->GameEvents[event_no].Data = -1;
                event_no++;
            } else {
                break;
            }
        }

        for (i = 0; i < 2; i++) {
            if (Team_MatchInfo[team].MissedPen[i].PlayerNo >= 0 && Team_MatchInfo[team].MissedPen[i].PlayerNo < SizeOfMatchSquad) {
                exit_info->GameEvents[event_no].EventType = GAME_EVENT_MISSED_PEN;
                exit_info->GameEvents[event_no].Team = team;
                exit_info->GameEvents[event_no].Player = Player_MatchStats[team][Team_MatchInfo[team].MissedPen[i].PlayerNo].Report.PlayerNo;
                exit_info->GameEvents[event_no].Time = Team_MatchInfo[team].MissedPen[i].Time;
                exit_info->GameEvents[event_no].Data = -1;
                event_no++;
            } else {
                break;
            }
        }
    }
}

/*
================
QPredict2_DoPenaltyShootOut

Five penalties for each team, which go in every second time, unless one team is so far ahead before; then one more goal for one of them if they are
level
================
*/
static void QPredict2_DoPenaltyShootOut(void)
{
    short left;
    short diff;    // our name
    short team;    // our name

    for (left = 5; left > 0; left--) {
        Team_MatchInfo[0].PenGoals += rand() % 2;
        Team_MatchInfo[1].PenGoals += rand() % 2;
        diff = abs(Team_MatchInfo[0].PenGoals - Team_MatchInfo[1].PenGoals);
        if (diff > left) {
            break;
        }
    }
    if (Team_MatchInfo[0].PenGoals == Team_MatchInfo[1].PenGoals) {
        team = rand() % 2;
        Team_MatchInfo[team].PenGoals++;
    }
}

/*
================
QPredict2_MatchStats

Counts the cards and injuries of both teams at the end of a match, and gives the players their marks
================
*/
static void QPredict2_MatchStats(short match_duration)
{
    short team;
    short player;

    for (team = 0; team < 2; team++) {
        Team_MatchInfo[team].YellowCards = 0;
        Team_MatchInfo[team].RedCards = 0;
        Team_MatchInfo[team].Injuries = 0;

        for (player = 0; player < SizeOfMatchSquad; player++) {
            if (Player_MatchStats[team][player].Report.OnPitch == ON_PITCH) {
                Player_MatchStats[team][player].Report.TimeOff = match_duration;
                if (Player_MatchStats[team][player].TacticIndex >= 0) {
                    Player_MatchStats[team][player].PosPlayed = PlayerMatchTactics[team][Player_MatchStats[team][player].TacticIndex].Position;
                }
            }

            if (Player_MatchStats[team][player].Report.Cards == 1 || Player_MatchStats[team][player].Report.Cards == 2) {
                Team_MatchInfo[team].YellowCards++;
            } else if (Player_MatchStats[team][player].Report.Cards >= 2) {
                Team_MatchInfo[team].RedCards++;
            }
            if (Player_MatchStats[team][player].Report.Injured) {
                Team_MatchInfo[team].Injuries++;
            }
        }
    }
    QPredict2_CalcPerformance(match_duration);
}

/*
================
QPredict2_CalcPerformance

Gives every player a mark for the match, out of 100: what his part of the team did, his ability against that of the others in it, and his shots, goals
and cards. A substitute with little time doesn't get the highest ones.
================
*/
static void QPredict2_CalcPerformance(short match_duration)
{
    short player;
    short team;
    TeamPerformanceT team_perf[2];
    short mom_team;
    short mom_plr;
    short best_perf;
    short num_keepers;
    short num_defenders;
    short num_midfielders;
    short num_forwards;
    long total_keeping;
    long total_defending;
    long total_midfield;
    long total_attacking;
    short av_keeping = 50;
    short av_defending = 50;
    short av_midfield = 50;
    short av_attacking = 50;
    short relative_ability;
    short performance;
    short percent_played;
    short time_played;    // our name
    short long_enough;    // our name

    best_perf = 0;
    mom_team = 0;
    mom_plr = 0;
    QPredict2_CalcTeamPerformances(&team_perf[0], &team_perf[1]);
    num_keepers = 0;
    num_defenders = 0;
    num_midfielders = 0;
    num_forwards = 0;
    total_defending = 0;
    total_midfield = 0;
    total_attacking = 0;
    total_keeping = 0;

    for (team = 0; team < 2; team++) {
        for (player = 0; player < SizeOfMatchSquad; player++) {
            if (Player_MatchStats[team][player].Report.TimeOff - Player_MatchStats[team][player].Report.TimeOn > 0) {
                switch (Player_MatchStats[team][player].PosPlayed) {
                case GOALKEEPER:
                    num_keepers++;
                    PlayerQuality[team][player].Keeping = QPredict2_GetKeepingAbility(team, player);
                    total_keeping += PlayerQuality[team][player].Keeping;
                    break;

                case DEFENDER_BACK:
                case DEFENDER_UP:
                    num_defenders++;
                    total_defending += PlayerQuality[team][player].Defensive;
                    break;

                case MIDFIELDER_BACK:
                case MIDFIELDER_UP:
                    num_midfielders++;
                    total_midfield += (PlayerQuality[team][player].Creative + PlayerQuality[team][player].Ballwinning) / 2;
                    break;

                case FORWARD_BACK:
                case FORWARD_UP:
                    num_forwards++;
                    total_attacking += (PlayerQuality[team][player].Finishing + PlayerQuality[team][player].Aerial) / 2;
                    break;
                }
            }
        }
    }

    if (num_keepers > 0) {
        av_keeping = total_keeping / num_keepers;
    }
    if (av_keeping <= 0) {
        av_keeping = 50;
    }
    if (num_defenders > 0) {
        av_defending = total_defending / num_defenders;
    }
    if (av_defending <= 0) {
        av_defending = 50;
    }
    if (num_midfielders > 0) {
        av_midfield = total_midfield / num_midfielders;
    }
    if (av_midfield <= 0) {
        av_midfield = 50;
    }
    if (num_forwards > 0) {
        av_attacking = total_attacking / num_forwards;
    }
    if (av_attacking <= 0) {
        av_attacking = 50;
    }

    for (team = 0; team < 2; team++) {
        for (player = 0; player < SizeOfMatchSquad; player++) {
            time_played = Player_MatchStats[team][player].Report.TimeOff - Player_MatchStats[team][player].Report.TimeOn;
            if (time_played > 0) {
                percent_played = time_played * 100 / match_duration;
                long_enough = percent_played >= 1;
                if (!long_enough) {
                    percent_played = 1;
                }

                switch (Player_MatchStats[team][player].PosPlayed) {
                case GOALKEEPER:
                    performance = team_perf[team].keeper + Player_MatchStats[team][player].Report.ShotsHeld * 5;
                    performance -= Player_MatchStats[team][player].Report.GoalsConceded * 4;
                    relative_ability = PlayerQuality[team][player].Keeping * 100 / av_keeping;
                    if (relative_ability < 20) {
                        relative_ability = 20;
                    }
                    performance += rand() % (short) (relative_ability / 10);
                    break;

                case DEFENDER_BACK:
                case DEFENDER_UP:
                    relative_ability = PlayerQuality[team][player].Defensive * 100 / av_defending;
                    if (relative_ability < 20) {
                        relative_ability = 20;
                    }
                    performance = team_perf[team].defence + rand() % (short) (relative_ability / 10);
                    break;

                case MIDFIELDER_BACK:
                case MIDFIELDER_UP:
                    relative_ability = (PlayerQuality[team][player].Creative * 50 + PlayerQuality[team][player].Ballwinning * 50) / av_midfield;
                    if (relative_ability < 20) {
                        relative_ability = 20;
                    }
                    performance = team_perf[team].midfield + rand() % (short) (relative_ability / 10);
                    break;

                case FORWARD_BACK:
                case FORWARD_UP:
                    relative_ability = (PlayerQuality[team][player].Finishing * 50 + PlayerQuality[team][player].Aerial * 50) / av_attacking;
                    if (relative_ability < 20) {
                        relative_ability = 20;
                    }
                    performance = team_perf[team].attack + rand() % (short) (relative_ability / 10);
                    break;

                default:
                    performance = rand() % 55 + 40;
                    break;
                }

                performance += Player_MatchStats[team][player].Report.ShotsOnTarget * 4;
                performance += Player_MatchStats[team][player].Report.Assists * 5;
                performance += Player_MatchStats[team][player].Report.Goals * 5;
                if (Player_MatchStats[team][player].Report.Goals > 2) {
                    performance += 5;
                }
                if (Player_MatchStats[team][player].Report.Cards == 1) {
                    performance -= 2;
                } else if (Player_MatchStats[team][player].Report.Cards >= 2) {
                    performance -= 5;
                }

                if (percent_played < 35 && performance > 70) {
                    performance = performance * 80 / 100;
                } else if (percent_played < 65 && performance > 70) {
                    performance = performance * 90 / 100;
                }
                if (performance > best_perf) {
                    best_perf = performance;
                }
                Player_MatchStats[team][player].Report.Performance = performance;
            } else {
                Player_MatchStats[team][player].Report.Performance = 0;
            }
        }
    }

    QPredict2_ScalePerformances(&best_perf);
    QPredict2_FindManOfTheMatch(best_perf, &mom_team, &mom_plr);
}

/*
================
QPredict2_ScalePerformances

Spreads the marks when the best one is very high or rather low, so that it becomes 98
================
*/
static void QPredict2_ScalePerformances(short *best_perf)
{
    short diff;
    short perf;
    short team;
    short player;

    if (*best_perf > 95) {
        diff = *best_perf - 60;
        for (team = 0; team < 2; team++) {
            for (player = 0; player < SizeOfMatchSquad; player++) {
                if (Player_MatchStats[team][player].Report.Performance > 60) {
                    perf = Player_MatchStats[team][player].Report.Performance - 60;
                    Player_MatchStats[team][player].Report.Performance = perf * 38 / diff + 60;
                }
            }
        }
        perf = *best_perf - 60;
        *best_perf = perf * 38 / diff + 60;
    } else if (*best_perf > 40 && *best_perf < 85) {
        diff = *best_perf - 40;
        for (team = 0; team < 2; team++) {
            for (player = 0; player < SizeOfMatchSquad; player++) {
                if (Player_MatchStats[team][player].Report.Performance > 40) {
                    perf = Player_MatchStats[team][player].Report.Performance - 40;
                    Player_MatchStats[team][player].Report.Performance = perf * 58 / diff + 40;
                }
            }
        }
        perf = *best_perf - 40;
        *best_perf = perf * 58 / diff + 40;
    }
}

/*
================
QPredict2_FindManOfTheMatch

The player with the best mark, who gets one point more. When several have it, those of the winning team come first, and then it is a matter of luck.
================
*/
static void QPredict2_FindManOfTheMatch(short best_perf, short *mom_team, short *mom_plr)
{
    short team;
    short player;
    short result;
    short how_many;
    struct {
        short team;
        short player;
    } candidates[32], temp[32];
    short num_winners;
    short i;
    short j;

    how_many = 0;
    num_winners = 0;

    if (Team_MatchInfo[0].Goals > Team_MatchInfo[1].Goals) {
        result = 0;
    } else if (Team_MatchInfo[0].Goals < Team_MatchInfo[1].Goals) {
        result = 1;
    } else {
        result = 2;
    }

    for (team = 0; team < 2; team++) {
        for (player = 0; player < SizeOfMatchSquad; player++) {
            if (Player_MatchStats[team][player].Report.Performance > 0) {
                if (Player_MatchStats[team][player].Report.Performance == best_perf) {
                    candidates[how_many].team = team;
                    candidates[how_many].player = player;
                    how_many++;
                    *mom_team = team;
                    *mom_plr = player;
                    if (team == result) {
                        num_winners++;
                    }
                }
            }
        }
    }

    if (how_many > 1) {
        if (num_winners == 1) {
            for (i = 0; i < how_many; i++) {
                if (candidates[i].team == result) {
                    *mom_team = candidates[i].team;
                    *mom_plr = candidates[i].player;
                }
            }
        } else {
            if (num_winners > 1) {
                for (i = 0; i < how_many; i++) {
                    temp[i] = candidates[i];
                }
                for (i = 0, j = 0; i < how_many; i++) {
                    if (temp[i].team == result) {
                        candidates[j] = temp[i];
                        j++;
                    }
                }
                how_many = num_winners;
            }
            i = rand() % how_many;
            *mom_team = candidates[i].team;
            *mom_plr = candidates[i].player;
        }
        Player_MatchStats[*mom_team][*mom_plr].Report.Performance++;
    }
}

/*
================
QPredict2_FindPlayerForScoringChance

Who gets the chance: anybody of the team but `player`, the more likely the further forward he plays. A through ball goes to the middle rather than to
the wings.
================
*/
static short QPredict2_FindPlayerForScoringChance(short team, short player, short ball_from)
{
    int8 player_list[11];
    short tactic_index;
    short i;
    short j;
    short playing_pos;
    short positioning;
    short suitability;
    short count;
    short random_num;
    struct {
        short player;
        short chance_range;
    } player_info[9];
    short x_zone;    // our name

    count = 0;
    if (Predict_GetCurrent11(team, player_list) > 0) {
        for (i = 1, j = 0; i < 11 && j < 9; i++) {
            if ((tactic_index = Player_MatchStats[team][player_list[i]].TacticIndex) > 0) {
                if (Player_MatchStats[team][player_list[i]].Report.OnPitch == ON_PITCH && player_list[i] != player) {
                    player_info[j].player = player_list[i];
                    playing_pos = PlayerMatchTactics[team][tactic_index].Position;
                    x_zone = Get_X_Zone(PlayerMatchTactics[team][tactic_index].RunToX);
                    positioning = 2;
                    if (ball_from == BALL_FROM_THROUGH_BALL) {
                        positioning = 3;
                        if (x_zone == 0 || x_zone == 4) {
                            positioning = 1;
                        }
                    }

                    switch (playing_pos) {
                    case DEFENDER_BACK:
                        suitability = 6;
                        suitability *= positioning;
                        break;

                    case DEFENDER_UP:
                        suitability = 8;
                        suitability *= positioning;
                        break;

                    case MIDFIELDER_BACK:
                        suitability = 10;
                        suitability *= positioning;
                        break;

                    case MIDFIELDER_UP:
                        suitability = 12;
                        suitability *= positioning;
                        break;

                    case FORWARD_BACK:
                    case FORWARD_UP:
                        suitability = 14;
                        suitability *= positioning;
                        break;

                    default:
                        suitability = 1;
                        break;
                    }

                    count += suitability;
                    player_info[j].chance_range = count;
                    j++;
                }
            }
        }
    }

    if (count <= 0) {
        printf("Player count error for team %d in QPredict2_FindPlayerForScoringChance()", Team_MatchInfo[team].TeamNo);
        DebugEscape();
    }
    random_num = rand() % count;
    for (i = 0; i < j; i++) {
        if (random_num < player_info[i].chance_range) {
            break;
        }
    }
    return player_info[i].player;
}

/*
================
QPredict2_FindScoringChanceCreator

Who makes the chance: midfielders who play forward more often than others
================
*/
static short QPredict2_FindScoringChanceCreator(short team)
{
    int8 player_list[11];
    short tactic_index;
    short i;
    short j;
    short suitability;
    short count;
    short random_num;
    struct {
        short player;
        short chance_range;
    } player_info[11];

    count = 0;
    if (Predict_GetCurrent11(team, player_list) > 0) {
        for (i = 1, j = 0; i < 11; i++) {
            if ((tactic_index = Player_MatchStats[team][player_list[i]].TacticIndex) > 0) {
                if (Player_MatchStats[team][player_list[i]].Report.OnPitch == ON_PITCH) {
                    player_info[j].player = player_list[i];

                    switch (PlayerMatchTactics[team][tactic_index].Position) {
                    case DEFENDER_BACK:
                    case DEFENDER_UP:
                        suitability = 4;
                        break;

                    case MIDFIELDER_BACK:
                        suitability = 8;
                        break;

                    case MIDFIELDER_UP:
                        suitability = 32;
                        break;

                    case FORWARD_BACK:
                        suitability = 24;
                        break;

                    case FORWARD_UP:
                        suitability = 16;
                        break;

                    default:
                        suitability = 1;
                        break;
                    }

                    count += suitability;
                    player_info[j].chance_range = count;
                    j++;
                }
            }
        }
    }

    if (count <= 0) {
        printf("Player count error for team %d in QPredict2_FindScoringChanceCreator()", Team_MatchInfo[team].TeamNo);
        DebugEscape();
    }
    random_num = rand() % count;
    for (i = 0; i < j; i++) {
        if (random_num < player_info[i].chance_range) {
            break;
        }
    }
    return player_info[i].player;
}

/*
================
QPredict2_FindOwnGoalScorer

Who puts the ball into his own goal: mostly a defender
================
*/
static short QPredict2_FindOwnGoalScorer(short team)
{
    int8 player_list[11];
    short tactic_index;
    short i;
    short j;
    short suitability;
    short count;
    short random_num;
    struct {
        short player;
        short chance_range;
    } player_info[9];    // BUG: there are ten field players, and the last one is written behind the end

    count = 0;
    if (Predict_GetCurrent11(team, player_list) > 0) {
        for (i = 1, j = 0; i < 11 && j < 10; i++) {
            if ((tactic_index = Player_MatchStats[team][player_list[i]].TacticIndex) > 0) {
                if (Player_MatchStats[team][player_list[i]].Report.OnPitch == ON_PITCH) {
                    player_info[j].player = player_list[i];

                    switch (PlayerMatchTactics[team][tactic_index].Position) {
                    case DEFENDER_BACK:
                    case DEFENDER_UP:
                        suitability = 32;
                        break;

                    case MIDFIELDER_BACK:
                    case MIDFIELDER_UP:
                        suitability = 8;
                        break;

                    case FORWARD_BACK:
                    case FORWARD_UP:
                        suitability = 2;
                        break;

                    default:
                        suitability = 1;
                        break;
                    }

                    count += suitability;
                    player_info[j].chance_range = count;
                    j++;
                }
            }
        }
    }

    if (count <= 0) {
        printf("Player count error for team %d in QPredict2_FindOwnGoalScorer()", Team_MatchInfo[team].TeamNo);
        DebugEscape();
    }
    random_num = rand() % count;
    for (i = 0; i < j; i++) {
        if (random_num < player_info[i].chance_range) {
            break;
        }
    }
    return player_info[i].player;
}

/*
================
QPredict2_GetAvTeamAggression

How aggressive the players on the pitch are, on average
================
*/
static short QPredict2_GetAvTeamAggression(short team)
{
    short i;
    short total;
    short count;

    for (i = 0, count = 0, total = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            total += Player_MatchStats[team][i].Aggression;
            count++;
        }
    }
    if (count > 0) {
        total /= count;
    }
    return total;
}

/*
================
QPredict2_GetAvTeamResilience

How resilient the players on the pitch are, on average
================
*/
static short QPredict2_GetAvTeamResilience(short team)
{
    short i;
    short total;
    short count;

    for (i = 0, count = 0, total = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH) {
            total += Player_MatchStats[team][i].Resilience;
            count++;
        }
    }
    if (count > 0) {
        total /= count;
    }
    return total;
}

/*
================
QPredict2_FindPlayerForInjuryChance

Who gets a knock. The resilient players get more of them than others, the goalkeeper only few.
================
*/
static short QPredict2_FindPlayerForInjuryChance(short team)
{
    int8 player_list[11];
    short tactic_index;
    short i;
    short j;
    short count;
    short random_num;
    struct {
        short player;
        short chance_range;
    } player_info[11];

    count = 0;
    if (Predict_GetCurrent11(team, player_list) > 0) {
        for (j = 0, i = 1; i < 11 && j < 10; i++) {
            if ((tactic_index = Player_MatchStats[team][player_list[i]].TacticIndex) > -1) {
                if (Player_MatchStats[team][player_list[i]].Report.OnPitch == ON_PITCH) {
                    player_info[j].player = player_list[i];
                    if (PlayerMatchTactics[team][tactic_index].Position == GOALKEEPER) {
                        count += Player_MatchStats[team][player_list[i]].Resilience / 5 + 1;
                    } else {
                        count += Player_MatchStats[team][player_list[i]].Resilience + 1;
                    }
                    player_info[j].chance_range = count;
                    j++;
                }
            }
        }
    }

    if (count <= 0) {
        printf("Player count error for team %d in QPredict2_FindPlayerForInjuryChance()", Team_MatchInfo[team].TeamNo);
        DebugEscape();
    }
    random_num = rand() % count;
    for (i = 0; i < j; i++) {
        if (random_num < player_info[i].chance_range) {
            break;
        }
    }
    return player_info[i].player;
}

/*
================
QPredict2_FindGuiltyPlayer

Who commits a foul: mostly the aggressive players
================
*/
static short QPredict2_FindGuiltyPlayer(short team)
{
    int8 player_list[11];
    short i;
    short j;
    short count;
    short random_num;
    struct {
        short player;
        short chance_range;
    } player_info[11];

    count = 0;
    if (Predict_GetCurrent11(team, player_list) > 0) {
        for (i = 1, j = 0; i < 11 && j < 10; i++) {
            if (Player_MatchStats[team][player_list[i]].TacticIndex >= 0) {
                if (Player_MatchStats[team][player_list[i]].Report.OnPitch == ON_PITCH) {
                    player_info[j].player = player_list[i];
                    count += Player_MatchStats[team][player_list[i]].Aggression + 1;
                    player_info[j].chance_range = count;
                    j++;
                }
            }
        }
    }

    if (count <= 0) {
        printf("Player count error for team %d in QPredict2_FindGuiltyPlayer()", Team_MatchInfo[team].TeamNo);
        DebugEscape();
    }
    random_num = rand() % count;
    for (i = 0; i < j; i++) {
        if (random_num < player_info[i].chance_range) {
            break;
        }
    }
    return player_info[i].player;
}

/*
================
QPredict2_PunishOffender

Shows a player a card: 1 is the yellow one, 3 the red one. A team that has lost two players loses no other one.
================
*/
static void QPredict2_PunishOffender(short team, short player, short card_shown, short minute)
{
    short give_card;

    give_card = TRUE;
    if (Team_MatchInfo[team].RedCards >= 2) {
        if (card_shown == 3 || Player_MatchStats[team][player].Report.Cards > 0) {
            give_card = FALSE;
        }
    }
    if (give_card) {
        GiveCard(team, player, card_shown);
        QPredict2_CheckCardStatus(team, player, minute);
    }
}

/*
================
QPredict2_CheckCardStatus

After a card: a player with two yellow ones or a red one leaves the pitch. For a goalkeeper another player is taken off and the substitute
comes on. The result is the player's number of cards.
================
*/
static short QPredict2_CheckCardStatus(short team, short player, short minute)
{
    short player_to_sacrifice;
    short i;
    short count;
    short new_keeper;    // our name

    if (Player_MatchStats[team][player].Report.Cards > 1) {
        TakePlayerOffPitch(team, player, SENT_OFF, minute);

        for (i = 0, count = 0; i < SizeOfMatchSquad; i++) {
            if (Player_MatchStats[team][i].Report.OnPitch == SENT_OFF) {
                count++;
            }
        }
        if (count > 0) {
            Team_MatchInfo[team].SentOff[count - 1].PlayerNo = player;
            Team_MatchInfo[team].SentOff[count - 1].IncidentNo = IncidentNo;
            if (minute <= 0) {
                Team_MatchInfo[team].SentOff[count - 1].Time = 1;
            } else {
                Team_MatchInfo[team].SentOff[count - 1].Time = minute;
            }
        }

        if (player == Team_MatchInfo[team].Goalkeeper) {
            new_keeper = Predict_SelectSuitableKeeper(team, &player_to_sacrifice, minute);
            SwapPositionsInSquad(team, Team_MatchInfo[team].Goalkeeper, new_keeper);
            Team_MatchInfo[team].Goalkeeper = new_keeper;
            Player_MatchStats[team][Team_MatchInfo[team].Goalkeeper].Report.PlayedInGoal = TRUE;
            CheckForKickTakerAssignment(team, player_to_sacrifice);
            CheckForKickTakerAssignment(team, Team_MatchInfo[team].Goalkeeper);
        } else {
            CheckForKickTakerAssignment(team, player);
        }

        Team_MatchInfo[team].MenOnPitch--;
        Team_MatchInfo[team].RedCards++;
        if (flag.MonitorMatch) {
            QPredict2_RecordEvent(MATCH_EVENT_SENT_OFF, team, player, minute);
        }
        IncidentNo++;
    }
    return Player_MatchStats[team][player].Report.Cards;
}

/*
================
QPredict2_GetInjuryType

What a player has after a knock, an index into SickInjuries[]. The more knocks he has had in this match, the worse. A team can't have more than
MaxBadInjuries that last long; after that it gets a minor one.
================
*/
static short QPredict2_GetInjuryType(short team, short player)
{
    short leg_injuries[6][3] = {
        { 14, 36, 25 }, { 32, 29, 15 }, { 24, 13, 10 }, { 16, 16, 12 }, { 9, 8, 8 }, { 28, 27, 27 }
    };
    short misc_injuries[6][4] = {
        { 30, 31, 31, 20 }, { 22, 34, 21, 33 }, { 23, 35, 23, 35 }, { 18, 19, 18, 19 }, { 11, 11, 11, 11 }, { 26, 17, 26, 17 }
    };
    short injury;
    short knocks;

    knocks = Player_MatchStats[team][player].Report.KnocksTaken;
    if (knocks > 6) {
        knocks = 6;
    } else if (knocks < 1) {
        knocks = 1;
    }

    if (rand() % 15 == 0) {
        injury = misc_injuries[knocks - 1][rand() % 4];
    } else {
        injury = leg_injuries[knocks - 1][rand() % 3];
    }

    if (SickInjuries[injury].InjuryTime > 5) {
        if (Team_MatchInfo[team].BadInjuries + 1 > Team_MatchInfo[team].MaxBadInjuries) {
            if (NumMinorInjuries > 0) {
                injury = MinorInjuries[rand() % NumMinorInjuries];
            } else {
                injury = 12;
            }
        } else {
            Team_MatchInfo[team].BadInjuries++;
        }
    }
    return injury;
}

/*
================
QPredict2_CalcFatigue

Makes the players tired by the time that they have been on the pitch
================
*/
static void QPredict2_CalcFatigue(short minute)
{
    short team;
    short plr;
    short fatigue;
    short max_extra;
    short i;
    short time_played;    // our name

    for (team = 0; team < 2; team++) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            if (Player_MatchStats[team][plr].Report.OnPitch == ON_PITCH) {
                time_played = minute - Player_MatchStats[team][plr].Report.TimeOn;
                fatigue = time_played / 15;
                max_extra = time_played / 15 + 1;
                for (i = 0; i < max_extra; i++) {
                    if (rand() % 125 < Player_MatchStats[team][plr].Stamina) {
                        fatigue++;
                    }
                }
                Player_MatchStats[team][plr].Report.Fatigue = fatigue;
            }
        }
    }
}

/*
================
ModifyAbilityAccordingToFactor

Changes an ability by min_effect percent when factor_stat is 0, and by up to max_effect percent when it is 100. The result is at least 1.
================
*/
static short ModifyAbilityAccordingToFactor(short stat, short factor_stat, short min_effect, short max_effect)
{
    if (factor_stat == 0) {
        stat += stat * min_effect / 100;
    } else {
        stat += (long) stat * factor_stat * max_effect / 10000;
    }
    if (stat < 1) {
        stat = 1;
    }
    return stat;
}

/*
================
ModifyAbilityAccordingToSpirit

Changes an ability by up to max_effect percent up or down, as the player bears it when things go badly
================
*/
static short ModifyAbilityAccordingToSpirit(short team, short player, short stat, short max_effect)
{
    int8 spirit;    // our name

    spirit = Player_MatchStats[team][player].SpiritInAdversity;
    return ModifyAbilityAccordingToFactor(stat, (spirit - 50) * 2, 0, max_effect);
}

/*
================
QPredict2_RecordEvent

Notes a goal or a player who is sent off (MATCH_EVENT_...) in MatchEvent[], with all that the page with the latest scores shows about the match
================
*/
static void QPredict2_RecordEvent(short event_type, short team, short player, short minute)
{
    short div_no;
    short cup_no;
    short round;
    short replay;

    MatchEvent[MatchEventNo].Event = event_type;
    MatchEvent[MatchEventNo].Team = Team_MatchInfo[team].TeamNo;
    MatchEvent[MatchEventNo].Score = Team_MatchInfo[team].Goals;
    MatchEvent[MatchEventNo].AggScore = Team_MatchInfo[team].OldGoals;
    MatchEvent[MatchEventNo].Pens = Team_MatchInfo[team].PenGoals;
    MatchEvent[MatchEventNo].Time = minute + 1;
    MatchEvent[MatchEventNo].IncidentNo = IncidentNo;
    if (event_type == MATCH_EVENT_OWN_GOAL) {
        MatchEvent[MatchEventNo].PlayerNo = Player_MatchStats[team ^ 1][player].Report.PlayerNo;
    } else {
        MatchEvent[MatchEventNo].PlayerNo = Player_MatchStats[team][player].Report.PlayerNo;
    }
    MatchEvent[MatchEventNo].TeamVenue = team;
    MatchEvent[MatchEventNo].International = FALSE;
    if (CompetitionType == FIXTURE_FRIENDLY) {
        MatchEvent[MatchEventNo].International = TRUE;
    }

    MatchEvent[MatchEventNo].OppoTeam = Team_MatchInfo[team ^ 1].TeamNo;
    MatchEvent[MatchEventNo].OppoScore = Team_MatchInfo[team ^ 1].Goals;
    MatchEvent[MatchEventNo].OppoAggScore = Team_MatchInfo[team ^ 1].OldGoals;
    MatchEvent[MatchEventNo].OppoPens = Team_MatchInfo[team ^ 1].PenGoals;

    MatchEvent[MatchEventNo].Comp = CompetitionType;
    Predict_GetCompetitionInfo(CompetitionType, Team_MatchInfo[0].TeamNo, &div_no, &cup_no, &round, &replay);
    MatchEvent[MatchEventNo].DivNo = div_no;
    MatchEvent[MatchEventNo].CupNo = cup_no;
    MatchEvent[MatchEventNo].Round = round;
    MatchEvent[MatchEventNo].Replay = replay;
    if (flag.SecondLeg) {
        MatchEvent[MatchEventNo].SecondLeg = TRUE;
    }
    MatchEventNo++;
}

/*
================
MissedPenalty

Notes a penalty that was saved or missed (CHANCE_...). It takes heart from the player; a save gives some to the goalkeeper's team, above all when he is
its captain.
================
*/
void MissedPenalty(short team, short player, short how_missed, short minute)
{
    short plr;

    Team_MatchInfo[team].MissedPen[Team_MatchInfo[team].MissedPens].PlayerNo = player;
    Team_MatchInfo[team].MissedPen[Team_MatchInfo[team].MissedPens].Time = minute;
    if (how_missed != CHANCE_MISSED) {
        Team_MatchInfo[team].MissedPen[Team_MatchInfo[team].MissedPens].SavedBy = Team_MatchInfo[team ^ 1].Goalkeeper;
        if (Team_MatchInfo[team ^ 1].Goalkeeper == Team_MatchInfo[team ^ 1].Captain) {
            CaptainAffectsSpirit(team ^ 1, 1);
        } else {
            for (plr = 0; plr < SizeOfMatchSquad; plr++) {
                AffectSpirit(team ^ 1, plr, 3);
            }
        }
        AffectSpirit(team, player, -3);
    } else {
        Team_MatchInfo[team].MissedPen[Team_MatchInfo[team].MissedPens].SavedBy = -1;
        AffectSpirit(team, player, -3);
    }
    Team_MatchInfo[team].MissedPens++;
}

/*
================
SetupMinorInjuryTypes

Lists the injuries that last less than six days in MinorInjuries[]
================
*/
static void SetupMinorInjuryTypes(void)
{
    short i;

    for (NumMinorInjuries = 0, i = 0; i < 29; i++) {
        if (SickInjuries[i + 8].InjuryTime < 6) {
            MinorInjuries[NumMinorInjuries] = i + 8;
            NumMinorInjuries++;
        }
    }
}
