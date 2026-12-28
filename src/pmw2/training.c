// training.c -- team and individual training, fitness, fatigue, and coaching staff

#include "common.h"

static void ProgressDeterioration(PSize player_id);
static void PlrTraining_UpdateStats(short plr_index);
static void TeamTraining_UpdateStats(short plr_index, short option);
static void ResetAllIndivTraining(void);
static void ReducePsychoLevels(void);
static void GiveTheLadsABoost(void);
static void CoachHasLeft(CoachInfoT *coach, CoachStatusT reason);
static void CoachHasImproved(CoachInfoT *coach);
static void DoTeamTraining(short fixture, short event_type, short event_slot, short coaching_effect);
static void DoTeamTrainingSession(short option, short training_effect);
static void AnyTrainingInjuries(short event_type);
static void CalcTrainingFatigue(short weekday, short event_type);
static void CalcFitness(short weekday);
static void DoIndividualTraining(short plr_index, short sessions, short training_effect);
static void PlayerHasImproved(short plr_index, short type, short programme, short option);
static void ResetTrainedStats(PlayerStatsT *trained_stats);
static void RecordHistoryForPlrTrng(short plr_index, short type);
static void SetTeamTrngImprovement(short plr_index, short option, short improvement);
static void SetTeamTrngImprovementRate(short plr_index, short improvement_rate);
static void SetTeamTrngProgress(short plr_index, short option, short progress);
static void SetupNewTrainingForTeam(void);
static void ReduceSameTrngTolerance(void);
static void TeamworkDeterioration(void);
static void ReviseImprovementRates(void);
static void CountDaysInTraining(short plr_index);
static void CalcImprovementLevel(short plr_index, short training, short min_wks, short *max_wks,
        short *improvement, short *rate);
static void UpdateTrainingStat(short player_id, short stat_type, short change);
static short GetNewAvailableCoachId(void);
static short GetNumAvailableStaff(short staff_type);
static void CheckStaffStatus(void);
static void DetermineMoodOfStaff(void);
static void DeterminePopularityOfStaff(void);
static short GetCoachingEffectOnTeam(void);
static short GetRandomCoachNationality(short nation, short chance);
static void SetPlayersCurrentTraining(short plr_index, short type, short option);
static void SetProgressOnPlrTrng(short plr_index, short type, short progress);
static void SetMaxImprovementOnPlrTrng(short plr_index, short type, short improvement);
static void SetImprovementRateOnPlrTrng(short plr_index, short type, short rate);
static void SetMaxWksOnPlrTrng(short plr_index, short type, short weeks);
static void SetNumDaysOnPlrTrng(short plr_index, short type, short days);
static void SetLastDayTrained(short plr_index, short type, short day_no);
static void SetTotalSessionsOnPlrTrng(short plr_index, short type, short sessions);
static void SetPlayerMood(short plr_index, short mood);
static void SetPhysicalEffort(short plr_index, short effort);
static void SetTeamsCurrentTraining(short weekday, short session, short option);
static short GetLastDayTrained(short plr_index, short type);
static short GetNumDaysOnPlrTrng(short plr_index, short type);
static short GetReactionToProgressTime(short max_days, short tolerance, short days_in_trng);
static short GetCoachAmbition(CoachInfoT *coach);
static short CoachHasLearntLanguage(CoachInfoT *coach, short base);
static short GetBlankTrngRecord(void);
static void AIClubCoaching(void);
static void AITrainingEffect(PSize player_id, short rest, short exercise, short skills);
static void CreateYouthPlayer(short Player, short Club, short Quality);

short CoachNationalities[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 22, 23, 24, 25, 26, 29, 31, 39, 40,
    43, 48, 53, 55, 56, 58, 74, 95, -1
};
CoachInfoT *CurrentCoach[7];
CoachInfoT *AvailableCoach[8];
CoachInfoT *ViewCoach;
char CoachNameBuffer1[7][30];
char SkillText1[7][25];
short NumCoaches;
short NumAvailableCoaches;

/*
================
DoTraining

Runs the daily training update for the human club and AI clubs. On Mondays it also refreshes staff mood and popularity, applies weekly teamwork
deterioration, and recalculates team training improvement rates.
================
*/
void DoTraining(void)
{
    short plr;
    short type;
    PSize player_id;
    short day_of_mth;
    short month;
    short weekday;
    short year;
    short coaching_effect;
    short day_no;    // our name

    day_no = PMW_GetDayNo();
    JustGetTheFuckingDate(PMW_GetSeasonNo(), day_no, &weekday, &day_of_mth, &month, &year);
    CheckStaffStatus();

    if (weekday == 2) {
        DetermineMoodOfStaff();
        DeterminePopularityOfStaff();
        TeamworkDeterioration();
    }

    ReduceSameTrngTolerance();
    SetupNewTrainingForTeam();
    coaching_effect = GetCoachingEffectOnTeam();

    if (weekday == 2) {
        ReviseImprovementRates();
    }

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
            for (type = 0; type < 2; type++) {
                if (IsPlayerFlaggedForNewTraining(plr, type)) {
                    SetupNewTrainingForPlayer(player_id, type);
                }
            }
            CountDaysInTraining(plr);
        }
    }

    DoTeamTraining(-1, -1, -1, coaching_effect);
    AnyTrainingInjuries(-1);
    UpdateCoachAvailability();
    AIClubCoaching();
}

/*
================
DoTeamTraining

Runs today's scheduled individual and team training sessions, cancelling afternoon sessions on match days and the late morning session on weekday
match days. When any team session is held it also updates squad fatigue and fitness.
================
*/
static void DoTeamTraining(short fixture, short event_type, short event_slot, short coaching_effect)
{
    short sessions[4];
    short i;
    short training_effect = 100;
    short plr;
    short session_no;
    short indiv_sessions;
    short team_sessions;
    short option;
    short day_of_mth;
    short month;
    short weekday;
    short year;
    short day_no;    // our name

    for (i = 0; i < 4; i++) {
        sessions[i] = 1;
    }

    day_no = PMW_GetDayNo();
    JustGetTheFuckingDate(PMW_GetSeasonNo(), day_no, &weekday, &day_of_mth, &month, &year);

    if (fixture >= 0 && fixture < MAX_FIXTURES) {
        sessions[2] = 0;
        sessions[3] = 0;
        if (weekday >= 2) {
            sessions[1] = 0;
        }
    }

    for (session_no = 0, indiv_sessions = 0, team_sessions = 0; session_no < 4; session_no++) {
        if (sessions[session_no]) {
            option = GetTeamsCurrentTraining(weekday, session_no);
            if (option == TEAM_SKILLS_TRAINING) {
                indiv_sessions++;
            } else {
                team_sessions++;
            }
        }
    }

    if (indiv_sessions > 0) {
        for (plr = 0; plr < 32; plr++) {
            DoIndividualTraining(plr, indiv_sessions, training_effect);
        }
    }

    if (team_sessions > 0) {
        training_effect = (training_effect * coaching_effect) / 100;

        for (session_no = 0; session_no < 4; session_no++) {
            option = GetTeamsCurrentTraining(weekday, session_no);
            if (option != TEAM_SKILLS_TRAINING) {
                DoTeamTrainingSession(option, training_effect);
            }
        }

        CalcTrainingFatigue(weekday, event_type);
        CalcFitness(weekday);
    }
}

/*
================
DoTeamTrainingSession

Advances every eligible squad player's progress in one team training session, scaled by weekly session load, coaching effect, and fatigue, and
triggers stat improvement when the target is reached
================
*/
static void DoTeamTrainingSession(short option, short training_effect)
{
    short plr;
    short sessions_planned;
    short percent_effective = 100;
    short effectiveness;
    PSize player_id;    // our name
    short fatigue;    // our name
    short progress;    // our name
    short index;    // our name

    sessions_planned = GetNumSessionsPlanned(option);
    if (sessions_planned > 6) {
        percent_effective += (sessions_planned - 6) / 2;
        percent_effective = (percent_effective * 6) / sessions_planned;
    }

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id >= 0) {
            if (GetStatusForTeamTrng(plr, 0) == 0) {
                if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
                    if (option != TEAM_NO_TRAINING) {
                        fatigue = PMW_GetFatigue(player_id);
                        if (fatigue > 10) {
                            effectiveness = (percent_effective * (110 - fatigue)) / 100;
                        } else {
                            effectiveness = percent_effective;
                        }

                        progress = ((long) PlrTrngRecord[plr].TeamTrng.ImprovementRate * training_effect *
                                effectiveness) / 10000;
                        index = option - START_TEAM_STD_OPTIONS;
                        PlrTrngRecord[plr].TeamTrng.Progress[index] += progress;
                        if (PlrTrngRecord[plr].TeamTrng.Progress[index] >=
                                PlrTrngRecord[plr].TeamTrng.Improvement[index]) {
                            PlayerHasImproved(plr, 0, 0, option);
                        }
                    }
                }
            }
        }
    }
}

/*
================
AnyTrainingInjuries

Rolls for training injuries among players taking part in both team and individual training, skipped during a leisure break or assault course
================
*/
static void AnyTrainingInjuries(short event_type)
{
    short plr;
    PSize player_id;    // our name

    if (event_type != LEISURE_BREAK && event_type != ASSAULT_COURSE) {
        for (plr = 0; plr < 32; plr++) {
            player_id = GetPlayerIdFromTrainingIndex(plr);
            if (player_id < 0) {
                continue;
            }
            if (GetStatusForTeamTrng(plr, 0) == 0 && GetStatusForPlrTrng(plr, 0) == 0) {
                PlayerInjuries(player_id, 0);
            }
        }
    }
}

/*
================
CalcTrainingFatigue

Updates each squad player's accumulated physical effort and fatigue from today's training sessions, reducing both when resting or on a leisure
break
================
*/
static void CalcTrainingFatigue(short weekday, short event_type)
{
    short plr;
    PSize player_id;
    short session_no;
    short fatigue;
    short team_option;
    short stamina;
    short effort;
    short strain;

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id >= 0) {
            strain = 0;
            stamina = PMW_GetStat(player_id, STAT_STAMINA, 0);
            effort = GetPhysicalEffort(plr);
            fatigue = GetFatigue(player_id);

            if (effort < 0) {
                effort = 0;
            }

            if (event_type != LEISURE_BREAK) {
                if (GetStatusForTeamTrng(plr, 0) == 0) {
                    for (session_no = 0; session_no < 4; session_no++) {
                        team_option = GetTeamsCurrentTraining(weekday, session_no);
                        if (team_option == TEAM_SKILLS_TRAINING) {
                            team_option = GetPlayersCurrentTraining(player_id, 0);
                            if (team_option != PLR_NO_TRAINING) {
                                if (team_option == PLR_PHYSICAL_TRAINING) {
                                    strain += 3;
                                    if (fatigue > 0) {
                                        strain++;
                                    }
                                }
                            } else {
                                strain--;
                            }
                        } else if (team_option >= START_TEAM_STD_OPTIONS && team_option < END_TEAM_STD_OPTIONS) {
                            if (team_option != TEAM_NO_TRAINING) {
                                if (team_option == TEAM_FITNESS_TRAINING) {
                                    strain += 3;
                                    if (fatigue > 0) {
                                        strain++;
                                    }
                                } else if (team_option == TEAM_FIVE_A_SIDE_TRAINING) {
                                    strain += 2;
                                    if (fatigue > 0) {
                                        if (rand() % 150 >= stamina + 25) {
                                            strain++;
                                        }
                                    }
                                }
                            } else {
                                strain--;
                            }
                        }
                    }
                } else {
                    strain = -4;
                }
            } else {
                strain = -4;
            }

            effort += strain - 4;
            SetPhysicalEffort(plr, effort);

            if (effort > 70 && strain > 0) {
                fatigue++;
            } else if (strain < 0) {
                fatigue--;
            }

            SetFatigue(player_id, fatigue);
        }
    }
}

/*
================
CalcFitness

Updates every squad player's fitness from today's fitness sessions, or lowers match fitness during the off-season more than four weeks past the
final day
================
*/
static void CalcFitness(short weekday)
{
    short plr;
    PSize player_id;
    short session_no;
    short fitness;
    short sessions = 0;
    short i;
    short j;
    short stamina;
    short today;
    short plr_index;
    short final_day;    // our name

    for (session_no = 0; session_no < 4; session_no++) {
        if (GetTeamsCurrentTraining(weekday, session_no) == TEAM_FITNESS_TRAINING) {
            sessions++;
        }
    }

    PMW_GetSquad(PMW_FindHumanTeam());
    today = PMW_GetDayNo();
    final_day = PMW_GetFinalDay();

    for (plr = 0; plr < 32; plr++) {
        player_id = Squad[plr];
        if (player_id != -1) {
            plr_index = GetPlayersTrainingIndex(player_id);
            if (plr_index != -1) {
                if (today >= final_day + 28) {
                    fitness = GetMatchFitness(player_id);
                    fitness -= rand() % 3;
                    SetMatchFitness(player_id, fitness);
                } else if (GetStatusForTeamTrng(plr_index, 0) == 0 &&
                        GetFitnessStatus(player_id) != ON_SPECIAL_DIET) {
                    fitness = GetFitness(player_id);
                    stamina = GetStat(player_id, STAT_STAMINA, 0) + 20;
                    if (sessions > 0) {
                        for (i = 0, j = 0; i < sessions; i++, j++) {
                            if (rand() % (150 + j * 25) < stamina + 25) {
                                fitness++;
                            }
                        }
                        SetFitness(player_id, fitness);
                    } else {
                        if (rand() % 150 >= stamina + 25) {
                            fitness--;
                        }
                        SetFitness(player_id, fitness);
                    }
                }
            }
        }
    }
}

/*
================
DoIndividualTraining

Advances a player's individual skills training for the day's sessions, triggering stat improvement once the target is met. If the player is
resting, injured, or has no coach assigned, his training progress deteriorates and prolonged inactivity lowers his mood.
================
*/
static void DoIndividualTraining(short plr_index, short sessions, short training_effect)
{
    PSize player_id;
    short option;
    short improvement_rate;
    short improved;
    short sessions_planned;
    short percent_effective;
    short progress;
    short mood;
    short max_improvement;
    short days_in_trng;
    short day_no;
    short last_day_trained;
    short resting;
    short fatigue;    // our name
    short total_sessions;    // our name

    resting = FALSE;
    player_id = GetPlayerIdFromTrainingIndex(plr_index);
    if (player_id >= 0) {
        day_no = PMW_GetDayNo();
        last_day_trained = GetLastDayTrained(plr_index, 0);

        if (GetStatusForTeamTrng(plr_index, 0) == 0) {
            option = GetPlayersCurrentTraining(player_id, 0);
            days_in_trng = GetNumDaysOnPlrTrng(plr_index, 0);
            if (option == PLR_NO_TRAINING || !GetCoachAssignedToPlayer(player_id)) {
                resting = TRUE;
            } else {
                max_improvement = GetMaxImprovementOnPlrTrng(player_id, 0);
                improved = GetProgressOnPlrTrng(player_id, 0) >= max_improvement;
                improvement_rate = GetActualImprovementRate(player_id, option, training_effect,
                        GetImprovementRateOnPlrTrng(player_id, 0));
                sessions_planned = GetNumSessionsPlanned(TEAM_SKILLS_TRAINING);

                fatigue = PMW_GetFatigue(player_id);
                if (fatigue > 10) {
                    percent_effective = 100 - fatigue;
                } else {
                    percent_effective = 100;
                }

                if (sessions_planned > 6) {
                    percent_effective += (sessions_planned - 6) / 2;
                    percent_effective = (percent_effective * 6) / sessions_planned;
                }

                improvement_rate = (improvement_rate * sessions * percent_effective) / 100;
                progress = GetProgressOnPlrTrng(player_id, 0) + improvement_rate;
                if (progress > max_improvement) {
                    progress = max_improvement;
                }

                total_sessions = GetNumSessionsOnPlrTrng(player_id, 0);
                SetTotalSessionsOnPlrTrng(plr_index, 0, total_sessions + sessions);

                if (!improved) {
                    SetProgressOnPlrTrng(plr_index, 0, progress);
                    if (progress >= max_improvement) {
                        PlayerHasImproved(plr_index, 0, 1, option);
                    } else {
                        SetLastDayTrained(plr_index, 0, day_no);
                    }
                } else {
                    mood = GetPlayerMood(plr_index);
                    if (days_in_trng % 14 == 13) {
                        mood--;
                    }
                    SetPlayerMood(plr_index, mood);
                }
            }
        } else {
            resting = TRUE;
        }

        if (resting) {
            mood = GetPlayerMood(plr_index);
            if ((day_no - last_day_trained) % 14 == 13) {
                mood--;
            }
            SetPlayerMood(plr_index, mood);
            ProgressDeterioration(player_id);
        }
    }
}

/*
================
ProgressDeterioration

Reduces a player's individual training progress by one tenth of his improvement rate, or at least one point
================
*/
static void ProgressDeterioration(PSize player_id)
{
    short deterioration;
    short plr_index;    // our name
    short progress;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index != -1) {
        deterioration = GetImprovementRateOnPlrTrng(player_id, 0) / 10;
        if (deterioration < 1) {
            deterioration = 1;
        }
        progress = GetProgressOnPlrTrng(player_id, 0) - deterioration;
        SetProgressOnPlrTrng(plr_index, 0, progress);
    }
}

/*
================
PlayerHasImproved

Applies the stat gains for a player who has reached an individual or team training milestone. Individual improvements clear the flag that marks
improved players as seen.
================
*/
static void PlayerHasImproved(short plr_index, short type, short programme, short option)
{
    if (programme == 1) {
        TrainingParams.SeenImprovedPlrs = 0;

        if (type == 0) {
            PlrTraining_UpdateStats(plr_index);
        }
    } else {
        TeamTraining_UpdateStats(plr_index, option);
    }
}

/*
================
PlrTraining_UpdateStats

Awards stat gains for a player who completed an individual training milestone, raises his mood and his coach's popularity and improvement, and
chooses a new recommended training option
================
*/
static void PlrTraining_UpdateStats(short plr_index)
{
    short option;
    PSize player_id;
    short change;
    CoachInfoT *coach;
    short happiness;
    short mood;
    short i;
    short max_level;
    short club;
    short squad_size_factor;    // our name
    short max_days;    // our name
    short days_in_trng;    // our name

    club = PMW_FindHumanTeam();
    squad_size_factor = 1;

    if (plr_index >= 0 && plr_index < 32) {
        if ((player_id = GetPlayerIdFromTrainingIndex(plr_index)) >= 0) {
            option = GetPlayersCurrentTraining(player_id, 0);
            max_level = GetMaxImprovementOnPlrTrng(player_id, 0);
            change = 1;

            for (i = 0; i < 2; i++) {
                if (rand() % 10000 <= max_level) {
                    change++;
                }
            }

            switch (option) {
            case PLR_PHYSICAL_TRAINING:
                UpdateTrainingStat(player_id, STAT_PACE, change);
                UpdateTrainingStat(player_id, STAT_POWER, change);
                break;

            case PLR_KEEPING_TRAINING:
                UpdateTrainingStat(player_id, STAT_KEEPING, change);
                if (PMW_GetPositionType(player_id) == PTYPE_KPR) {
                    UpdateTrainingStat(player_id, STAT_HEADING, change);
                    UpdateTrainingStat(player_id, STAT_CONTROL, change);
                }
                break;

            case PLR_HEADING_TRAINING:
                if (PMW_GetPositionType(player_id) == PTYPE_KPR) {
                    UpdateTrainingStat(player_id, STAT_HEADING, (change + 1) / 2);
                } else {
                    UpdateTrainingStat(player_id, STAT_HEADING, change);
                }
                break;

            case PLR_PASSING_TRAINING:
                UpdateTrainingStat(player_id, STAT_PASSING, change);
                break;

            case PLR_SHOOTING_TRAINING:
                UpdateTrainingStat(player_id, STAT_SHOOTING, change);
                break;

            case PLR_TACKLING_TRAINING:
                UpdateTrainingStat(player_id, STAT_TACKLING, change);
                break;

            case PLR_BALL_SKILLS_TRAINING:
                UpdateTrainingStat(player_id, STAT_DRIBBLING, change);
                if (PMW_GetPositionType(player_id) != PTYPE_KPR) {
                    UpdateTrainingStat(player_id, STAT_CONTROL, change);
                }
                break;

            case PLR_FREEKICK_TRAINING:
                UpdateTrainingStat(player_id, STAT_DEADBALL, change);
                UpdateTrainingStat(player_id, STAT_COMPOSURE, (change + 1) / 2);
                break;

            case PLR_PENALTY_TRAINING:
                SetPenaltySkills(club, GetPenaltySkills(club) + 4 / squad_size_factor);
                UpdateTrainingStat(player_id, STAT_COMPOSURE, change);
                UpdateTrainingStat(player_id, STAT_DEADBALL, (change + 1) / 2);
                break;
            }

            mood = GetPlayerMood(plr_index);
            max_days = GetMaxWksOnPlrTrng(player_id, 0) * 7;
            days_in_trng = GetNumDaysOnPlrTrng(plr_index, 0);
            happiness = GetReactionToProgressTime(max_days, 2, days_in_trng);

            if (happiness > 0) {
                SetPlayerMood(plr_index, mood + 2);
            } else {
                SetPlayerMood(plr_index, mood + 1);
            }

            coach = GetCoachAssignedToPlayer(player_id);
            if (coach) {
                SetCoachPopularity(coach, GetCoachPopularity(coach) + 1 + happiness * 3);
                SetCoachImprovement(coach, GetCoachImprovement(coach) + 1);
            }

            PlrTrngRecord[plr_index].RecommendedTrng = RecommendTrngForPlr(player_id);
        }
    }
}

/*
================
TeamTraining_UpdateStats

Applies the club and player stat gains for a completed team training milestone, then resets the player's progress and target for that team
training option
================
*/
static void TeamTraining_UpdateStats(short plr_index, short option)
{
    short club;
    short max_wks;
    short improvement;
    short rate;
    short squad_size_factor;
    PSize player_id;    // our name
    short skill;    // our name
    short change;    // our name

    squad_size_factor = 1;
    club = PMW_FindHumanTeam();
    player_id = GetPlayerIdFromTrainingIndex(plr_index);

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            switch (option) {
            case TEAM_FITNESS_TRAINING:
                UpdateTrainingStat(plr_index, STAT_STAMINA, 1);    // BUG: plr_index instead of player_id
                UpdateTrainingStat(plr_index, 25, 1);    // BUG: again plr_index; SetTrainedStat() has no stat 25 either
                break;

            case TEAM_TACTICS_TRAINING:
                change = 2 / squad_size_factor;    // nothing uses it: there is no skill for tactics
                break;

            case TEAM_FREEKICK_TRAINING:
                skill = GetFreeKickSkills(club);
                change = 2 / squad_size_factor;
                SetFreeKickSkills(club, skill + change);
                break;

            case TEAM_CORNER_TRAINING:
                skill = GetCornerSkills(club);
                change = 2 / squad_size_factor;
                SetCornerSkills(club, skill + change);
                break;

            case TEAM_FIVE_A_SIDE_TRAINING:
                skill = GetTeamWork(club);
                change = 2 / squad_size_factor;
                SetTeamWork(club, skill + change);
                UpdateTrainingStat(plr_index, STAT_VISION, 1);    // BUG: plr_index instead of player_id
                UpdateTrainingStat(plr_index, STAT_INTELLIGENCE, 2);    // BUG: plr_index instead of player_id
                UpdateTrainingStat(plr_index, 24, 1);    // BUG: again plr_index; SetTrainedStat() has no stat 24 either
                break;
            }

            CalcImprovementLevel(plr_index, 0, 3, &max_wks, &improvement, &rate);

            SetTeamTrngImprovementRate(plr_index, rate);
            SetTeamTrngImprovement(plr_index, option, improvement);
            SetTeamTrngProgress(plr_index, option, 0);
        }
    }
}

/*
================
InitTraining

Initialises the training schedule, parameters, squad training records, and empty club coaching slots for a new game, then prepares individual
training for the season
================
*/
void InitTraining(void)
{
    short i;
    short j;
    short improvement;
    short rate;
    short max_wks;
    short club;    // our name

    PMW_GetDayNo();

    TrainingParams.WeekNo = 0;
    TrainingParams.Variation = 0;
    TrainingParams.SameTrngTolerance = 42;
    TrainingParams.CurrentTeamOption = TEAM_NO_TRAINING;
    TrainingParams.CurrentSkillsOption = PLR_NO_TRAINING;
    TrainingParams.SelectedCoach = 0;
    TrainingParams.NewClubCoachId = 8;

    TrainingParams.PlrsAreBored = 0;
    TrainingParams.NotRespondingToTrng = 0;
    TrainingParams.SeenImprovedPlrs = 0;

    club = PMW_FindHumanTeam();
    PMW_GetSquad(club);

    for (i = 0; i < 7; i++) {
        for (j = 0; j < 4; j++) {
            TeamTrainingSchedule[i][j].Planned = TEAM_NO_TRAINING;
            TeamTrainingSchedule[i][j].Trained = TEAM_NO_TRAINING;
        }
    }

    TeamTrainingSchedule[1][0].Planned = TEAM_FITNESS_TRAINING;
    TeamTrainingSchedule[2][0].Planned = TEAM_FITNESS_TRAINING;
    TeamTrainingSchedule[3][0].Planned = TEAM_FITNESS_TRAINING;

    for (i = 0; i < 32; i++) {
        ResetTrainingRecord(i, Squad[i]);

        if (Squad[i] >= 0 && Squad[i] < ACTIVE_PLAYERS) {
            CalcImprovementLevel(i, 0, 3, &max_wks, &improvement, &rate);
            SetTeamTrngImprovementRate(i, rate);

            if ((j = GetPlayersTrainingIndex(Squad[i])) != -1) {
                ResetTrainedStats(&PlrTrngRecord[j].TrainedStats);
            }
        }

        ClearInjuryRecord(i);
        ClearFitnessRecord(i);
    }

    for (i = 0; i < MAX_COACHING_STAFF; i++) {
        ClubCoach[i].CoachId = 0;
        ClubCoach[i].Status = COACH_UNAVAILABLE;
        ClubCoach[i].Skill[0] = COACH_NO_SKILL;
        ClubCoach[i].Skill[1] = COACH_NO_SKILL;
    }

    InitTrainingForSeason();
}

/*
================
InitTrainingForSeason

Resets every squad player's individual training at the start of a season
================
*/
void InitTrainingForSeason(void)
{
    ResetAllIndivTraining();
}

/*
================
ResetAllIndivTraining

Resets individual training and sets mood to OK for every active player in the training records
================
*/
static void ResetAllIndivTraining(void)
{
    short plr;
    PSize player_id;    // our name

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id != -1) {
            SetupNewTrainingForPlayer(player_id, 0);
            SetPlayerMood(plr, TRNG_MOOD_OK);
        }
    }
}

/*
================
SetupInitialAvailableStaff

Populates the eight available coaching slots with five skills or random coaches, a physiotherapist, and a dietician, distributing a pool of forty
grade points across them
================
*/
void SetupInitialAvailableStaff(void)
{
    short agg_grades;
    short max_grade;
    short coach_type[8];
    short i;
    short grade;    // our name
    short num_coaches = 8;    // our name

    for (i = 0; i < num_coaches; i++) {
        UnemployedCoach[i].Status = COACH_UNAVAILABLE;
    }

    for (i = 0; i < 5; i++) {
        if (rand() % 10 == 0) {
            coach_type[i] = RANDOM_COACH;
        } else {
            coach_type[i] = SKILLS_COACH;
        }
    }

    coach_type[i] = PHYSIOTHERAPY;
    coach_type[++i] = DIET_AND_FITNESS;    // BUG: coach_type[7] is left uninitialised

    agg_grades = num_coaches * 5;

    for (i = 0; i < num_coaches; i++) {
        if (agg_grades > 10) {
            max_grade = 10;
        } else if (agg_grades <= 0) {
            max_grade = 1;
        } else {
            max_grade = agg_grades;
        }

        grade = rand() % max_grade + 1;
        CreateRandomCoach(&UnemployedCoach[i], coach_type[i], grade);
        agg_grades -= grade;
    }
}

/*
================
ResetTrainedStats

Clears all twenty trainable stat bonuses in a player's training stats structure
================
*/
static void ResetTrainedStats(PlayerStatsT *trained_stats)
{
    if (trained_stats) {
        trained_stats->Keeping = 0;
        trained_stats->Heading = 0;
        trained_stats->Tackling = 0;
        trained_stats->Passing = 0;
        trained_stats->Shooting = 0;
        trained_stats->Dribbling = 0;
        trained_stats->Deadball = 0;
        trained_stats->Control = 0;
        trained_stats->Pace = 0;
        trained_stats->Agility = 0;
        trained_stats->Power = 0;
        trained_stats->Stamina = 0;
        trained_stats->Resilience = 0;
        trained_stats->Vision = 0;
        trained_stats->Composure = 0;
        trained_stats->Aggression = 0;
        trained_stats->Spirit = 0;
        trained_stats->Intelligence = 0;
        trained_stats->Leadership = 0;
        trained_stats->Consistency = 0;
    }
}

/*
================
ClearInjuryRecord

Resets a player's injury recovery fields and clears the injury flag on his team and individual training status
================
*/
void ClearInjuryRecord(short plr_index)
{
    short status;

    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.RecoveryRate = 0;
        PlrTrngRecord[plr_index].Injury.Progress = 0;
        PlrTrngRecord[plr_index].Injury.Status = INJ_FIT_TO_TRAIN;
        PlrTrngRecord[plr_index].Injury.Setback = 0;
        PlrTrngRecord[plr_index].Injury.ReportFlag = 0;

        if ((status = GetStatusForTeamTrng(plr_index, 0)) & 2) {
            SetStatusForTeamTrng(plr_index, 0, status ^ 2);
        }

        if ((status = GetStatusForPlrTrng(plr_index, 0)) & 2) {
            SetStatusForPlrTrng(plr_index, 0, status ^ 2);
        }
    }
}

/*
================
ClearFitnessRecord

Resets a player's fitness training progress, status, and starting level
================
*/
void ClearFitnessRecord(short plr_index)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Fitness.Progress = 0;
        PlrTrngRecord[plr_index].Fitness.ImprovementRate = 0;
        PlrTrngRecord[plr_index].Fitness.StartLevel = 30;
        PlrTrngRecord[plr_index].Fitness.Status = FULLY_FIT;
        PlrTrngRecord[plr_index].Fitness.ReportFlag = 0;
        PlrTrngRecord[plr_index].Fitness.GettingFat = FALSE;
    }
}

/*
================
InitTrainingForNewPlayer

Allocates a blank training record for a newly signed player and initialises his team improvement rate and trained stats
================
*/
void InitTrainingForNewPlayer(PSize player_id)
{
    short improvement;
    short rate;
    short max_wks;
    short plr_index;    // our name

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if ((plr_index = GetBlankTrngRecord()) != -1) {
            ResetTrainingRecord(plr_index, player_id);
            CalcImprovementLevel(plr_index, 0, 3, &max_wks, &improvement, &rate);
            SetTeamTrngImprovementRate(plr_index, rate);
            ResetTrainedStats(&PlrTrngRecord[plr_index].TrainedStats);
        }
    }
}

/*
================
SetupNewTrainingForPlayer

Switches a player to his flagged individual training option, recording history if he is not injured, recalculating his target and rate, and setting
the last trained day to the coming Monday
================
*/
void SetupNewTrainingForPlayer(PSize player_id, short type)
{
    short plr_index;
    short day_no;
    short day_of_mth;
    short month;
    short weekday;
    short year;
    short option;
    short improvement;
    short rate;
    short max_wks;
    short inj_time;
    short status;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        day_no = PMW_GetDayNo();
        JustGetTheFuckingDate(PMW_GetSeasonNo(), day_no, &weekday, &day_of_mth, &month, &year);

        if (PMW_GetInjuryFlag(player_id)) {
            inj_time = PMW_GetInjuryTime(player_id);
        } else {
            inj_time = 0;
        }

        if (inj_time == 0) {
            RecordHistoryForPlrTrng(plr_index, type);
        }

        option = GetPlayersFlaggedTraining(player_id, type);
        SetPlayersCurrentTraining(plr_index, type, option);

        if (option == PLR_NO_TRAINING) {
            PlrTrngRecord[plr_index].CoachId = 0;
            PlrTrngRecord[plr_index].RecommendedTrng = RecommendTrngForPlr(player_id);
        } else {
            PlrTrngRecord[plr_index].RecommendedTrng = option;
        }

        SetNumDaysOnPlrTrng(plr_index, type, 0);
        PlrTrngRecord[plr_index].TrngType.MaxSessionsPerWk = 0;
        PlrTrngRecord[plr_index].TrngType.TotalSessions = 0;
        CalcPotentialImprovement(plr_index, type, PlrTrngRecord[plr_index].TrngType.CurrentOption,
                &improvement, &rate, &max_wks);
        SetMaxImprovementOnPlrTrng(plr_index, type, improvement);
        SetImprovementRateOnPlrTrng(plr_index, type, rate);
        SetMaxWksOnPlrTrng(plr_index, type, max_wks);
        PlrTrngRecord[plr_index].TrngType.Progress = 0;
        PlrTrngRecord[plr_index].TrngType.ProgressRate = 0;
        PlrTrngRecord[plr_index].History.Chrono++;

        if (option == PLR_NO_TRAINING) {
            status = PlrTrngRecord[plr_index].TrngType.PlrTrngStatus;
            if (status & 1) {
                PlrTrngRecord[plr_index].TrngType.PlrTrngStatus = status ^ 1;
            }
        }

        while (weekday != 2) {
            day_no++;
            weekday = (weekday + 1) % 7;
        }

        PlrTrngRecord[plr_index].TrngType.LastDayTrained = day_no;
    }
}

/*
================
RecordHistoryForPlrTrng

Logs the player's current individual training option, mood, and whether he reached his improvement target in his training history
================
*/
static void RecordHistoryForPlrTrng(short plr_index, short type)
{
    PSize player_id;    // our name
    short option;    // our name

    if ((player_id = GetPlayerIdFromTrainingIndex(plr_index)) >= 0) {
        option = GetPlayersCurrentTraining(player_id, type);
        if (option >= START_PLR_STD_OPTIONS && option < END_PLR_STD_OPTIONS) {
            PlrTrngRecord[plr_index].History.Standard[option].When = PlrTrngRecord[plr_index].History.Chrono;
            PlrTrngRecord[plr_index].History.Standard[option].Memories = PlrTrngRecord[plr_index].Mood;
            if (PlrTrngRecord[plr_index].TrngType.Progress >= PlrTrngRecord[plr_index].TrngType.Improvement) {
                PlrTrngRecord[plr_index].History.Standard[option].Progress = 1;
            } else {
                PlrTrngRecord[plr_index].History.Standard[option].Progress = 0;
            }
        }
    }
}

/*
================
DeleteTrainingRecord

Frees a player's training record slot by resetting it to an empty record
================
*/
void DeleteTrainingRecord(PSize player_id)
{
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        ResetTrainingRecord(plr_index, -1);
    }
}

/*
================
ResetTrainingRecord

Clears a training record slot and binds it to a player (or leaves it empty when new_player_id is invalid), setting his initial training status, team
targets, history, and trained stats
================
*/
void ResetTrainingRecord(short plr_index, PSize new_player_id)
{
    short i;
    short improvement;
    short rate;
    short max_wks;
    short injury_type;

    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].PlayerId = new_player_id;
        PlrTrngRecord[plr_index].History.Chrono = 0;
        PlrTrngRecord[plr_index].Mood = TRNG_MOOD_OK;
        CalcImprovementLevel(plr_index, 0, 3, &max_wks, &improvement, &rate);
        PlrTrngRecord[plr_index].TeamTrng.ImprovementRate = rate;
        PlrTrngRecord[plr_index].AttendedFansForum = 0;
        PlrTrngRecord[plr_index].PlayingUp = 0;
        PlrTrngRecord[plr_index].Psychometer = 0;
        PlrTrngRecord[plr_index].PhysicalEffort = 0;

        if (new_player_id >= 0 && new_player_id < ACTIVE_PLAYERS) {
            PlrTrngRecord[plr_index].RecommendedTrng = RecommendTrngForPlr(new_player_id);

            if (PMW_GetInjuryFlag(new_player_id)) {
                injury_type = PMW_InjuryType(new_player_id);
            } else {
                injury_type = 0;
            }

            if (injury_type == 0) {
                for (i = 0; i < 2; i++) {
                    SetStatusForTeamTrng(plr_index, i, 0);
                    SetStatusForPlrTrng(plr_index, i, 0);
                }
            } else {
                for (i = 0; i < 2; i++) {
                    SetStatusForTeamTrng(plr_index, i, 2);
                    if (i == 0 || IsItLegInjury(injury_type)) {
                        SetStatusForPlrTrng(plr_index, i, 2);
                    } else {
                        SetStatusForPlrTrng(plr_index, i, 0);
                    }
                }
            }
        } else {
            PlrTrngRecord[plr_index].RecommendedTrng = -1;
            for (i = 0; i < 2; i++) {
                SetStatusForTeamTrng(plr_index, i, 2);
                SetStatusForPlrTrng(plr_index, i, 2);
            }
        }

        for (i = 0; i < 7; i++) {
            PlrTrngRecord[plr_index].TeamTrng.Improvement[i] = improvement;
            PlrTrngRecord[plr_index].TeamTrng.Progress[i] = 0;
        }

        PlrTrngRecord[plr_index].TrngType.CurrentOption = PLR_NO_TRAINING;
        PlrTrngRecord[plr_index].TrngType.FlaggedOption = PLR_NO_TRAINING;
        PlrTrngRecord[plr_index].TrngType.MaxWeeks = 0;
        SetNumDaysOnPlrTrng(plr_index, 0, 0);
        PlrTrngRecord[plr_index].TrngType.MaxSessionsPerWk = 0;
        PlrTrngRecord[plr_index].TrngType.TotalSessions = 0;
        PlrTrngRecord[plr_index].TrngType.Improvement = 0;
        PlrTrngRecord[plr_index].TrngType.ImprovementRate = 0;
        PlrTrngRecord[plr_index].TrngType.Progress = 0;
        PlrTrngRecord[plr_index].TrngType.ProgressRate = 0;
        PlrTrngRecord[plr_index].TrngType.LastDayTrained = 0;

        for (i = 0; i < END_PLR_STD_OPTIONS; i++) {
            PlrTrngRecord[plr_index].History.Standard[i].When = 0;
            PlrTrngRecord[plr_index].History.Standard[i].Progress = 0;
            PlrTrngRecord[plr_index].History.Standard[i].Memories = TRNG_MOOD_OK;
        }

        ResetTrainedStats(&PlrTrngRecord[plr_index].TrainedStats);
    }
}

/*
================
SetTeamTrngImprovement

Sets a player's improvement target for one standard team training option
================
*/
static void SetTeamTrngImprovement(short plr_index, short option, short improvement)
{
    short index;    // our name

    if (plr_index >= 0 && plr_index < 32) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            index = option - START_TEAM_STD_OPTIONS;
            PlrTrngRecord[plr_index].TeamTrng.Improvement[index] = improvement;
        }
    }
}

/*
================
SetTeamTrngImprovementRate

Sets a player's improvement rate for team training
================
*/
static void SetTeamTrngImprovementRate(short plr_index, short improvement_rate)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TeamTrng.ImprovementRate = improvement_rate;
    }
}

/*
================
SetTeamTrngProgress

Sets a player's progress for one standard team training option
================
*/
static void SetTeamTrngProgress(short plr_index, short option, short progress)
{
    short index;    // our name

    if (plr_index >= 0 && plr_index < 32) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            index = option - START_TEAM_STD_OPTIONS;
            PlrTrngRecord[plr_index].TeamTrng.Progress[index] = progress;
        }
    }
}

/*
================
SetupNewTrainingForTeam

Copies the planned weekly team training schedule into the active schedule, increases training variation according to how many sessions changed,
and clears the boredom flags once variation reaches 20
================
*/
static void SetupNewTrainingForTeam(void)
{
    short day;
    short session;
    short different = 0;
    short planned;
    short current;    // our name

    for (day = 0; day < 7; day++) {
        for (session = 0; session < 4; session++) {
            planned = GetTeamsFlaggedTraining(day, session);
            current = GetTeamsCurrentTraining(day, session);

            if (planned != current) {
                different++;
            }

            SetTeamsCurrentTraining(day, session, planned);
        }
    }

    TrainingParams.Variation += (different * 100) / 28;

    if (different > 0 && TrainingParams.Variation >= 20) {
        TrainingParams.PlrsAreBored = 0;
        TrainingParams.NotRespondingToTrng = 0;
    }
}

/*
================
ReduceSameTrngTolerance

Counts down the squad's tolerance for repeating the same team training schedule. When tolerance drops below 15, sufficient recent variation resets
it; otherwise it notifies the manager and lowers squad mood.
================
*/
static void ReduceSameTrngTolerance(void)
{
    short boredom = 0;
    short plr;
    short message_day;
    short mood;    // our name

    message_day = PMW_GetDayNo();
    TrainingParams.SameTrngTolerance--;

    if (TrainingParams.SameTrngTolerance < 15) {
        if (TrainingParams.Variation >= 20) {
            if (TrainingParams.Variation >= 70) {
                TrainingParams.SameTrngTolerance = 56;
            } else if (TrainingParams.Variation >= 40) {
                TrainingParams.SameTrngTolerance = 45;
            } else if (TrainingParams.Variation >= 20) {
                TrainingParams.SameTrngTolerance = 35;
            } else {
                TrainingParams.SameTrngTolerance = 24;    // never reached: outer if already requires Variation >= 20
            }

            TrainingParams.Variation = 0;
        } else {
            if (TrainingParams.SameTrngTolerance <= 0 && !TrainingParams.NotRespondingToTrng) {
                boredom = 2;
                BufferMessage(Make_Msg(180), message_day, 0);
                TrainingParams.NotRespondingToTrng = 1;
            } else if (!TrainingParams.PlrsAreBored) {
                boredom = 1;
                BufferMessage(Make_Msg(181), message_day, 0);
                TrainingParams.PlrsAreBored = 1;
            }

            if (boredom > 0) {
                for (plr = 0; plr < 32; plr++) {
                    if (GetPlayerIdFromTrainingIndex(plr) >= 0) {
                        mood = GetPlayerMood(plr);
                        SetPlayerMood(plr, mood - boredom);
                    }
                }
            }
        }
    }
}

/*
================
ReducePsychoLevels

Steps through every squad player's training record and updates his psychometer using one less than its current level
================
*/
static void ReducePsychoLevels(void)
{
    short plr;
    PSize player_id;    // our name
    short psycho;    // our name

    for (plr = 0; plr < 32; plr++) {
        if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
            psycho = GetPsychometer(player_id) - 1;
            SetPsychometer(player_id, psycho, PMW_GetDayNo());
        }
    }
}

/*
================
TeamworkDeterioration

Reduces the human club's teamwork, corner, and free-kick skills by two and penalty skills by one
================
*/
static void TeamworkDeterioration(void)
{
    short club;    // our name
    short skill;    // our name

    club = PMW_FindHumanTeam();
    skill = GetTeamWork(club);
    SetTeamWork(club, skill - 2);
    skill = GetCornerSkills(club);
    SetCornerSkills(club, skill - 2);
    skill = GetFreeKickSkills(club);
    SetFreeKickSkills(club, skill - 2);
    skill = GetPenaltySkills(club);
    SetPenaltySkills(club, skill - 1);
}

/*
================
ReviseImprovementRates

Recalculates each squad player's team training improvement rate
================
*/
static void ReviseImprovementRates(void)
{
    short plr;
    short improvement;
    short rate;
    short max_wks;

    for (plr = 0; plr < 32; plr++) {
        if (GetPlayerIdFromTrainingIndex(plr) >= 0) {
            CalcImprovementLevel(plr, 0, 3, &max_wks, &improvement, &rate);
            SetTeamTrngImprovementRate(plr, rate);
        }
    }
}

/*
================
CountDaysInTraining

Increments a squad player's days in individual training when his training is active
================
*/
static void CountDaysInTraining(short plr_index)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (GetPlayerIdFromTrainingIndex(plr_index) >= 0) {
            if (GetStatusForPlrTrng(plr_index, 0) == 0) {
                PlrTrngRecord[plr_index].TrngType.DaysInTraining++;
            }
        }
    }
}

/*
================
CalcImprovementLevel

Works out a player's target improvement, maximum weeks, and per-session improvement rate from his potential and training mood. For individual
training (training == 1) lower mood extends the target duration; for team training it shortens it by a week when mood is below OK.
================
*/
static void CalcImprovementLevel(short plr_index, short training, short min_wks, short *max_wks,
        short *improvement, short *rate)
{
    short mood;
    short potential;
    short detrimental_factor;
    PSize player_id;
    short sessions;    // our name

    *improvement = 0;
    *rate = 0;
    *max_wks = 0;

    if (plr_index >= 0 && plr_index < 32) {
        if ((player_id = GetPlayerIdFromTrainingIndex(plr_index)) >= 0) {
            detrimental_factor = 0;
            mood = GetPlayerMood(plr_index);

            if (mood < TRNG_MOOD_OK) {
                detrimental_factor = (TRNG_MOOD_OK - mood) * 20;
            }

            potential = PMW_GetStat(player_id, 27, 0);
            potential -= (potential * detrimental_factor) / 100;

            if (potential < 1) {
                potential = 1;
            }

            potential *= 100;
            *improvement = potential;

            if (training == 1) {
                *max_wks = min_wks + TRNG_MOOD_DELIGHTED - mood;
            } else if (mood < TRNG_MOOD_OK) {
                *max_wks = min_wks - 1;
            } else {
                *max_wks = min_wks;
            }

            sessions = *max_wks * 6 + 1;
            *rate = *improvement / sessions;
        }
    }
}

/*
================
FlagPlayerForNewTraining

Sets the next individual training option queued for a player
================
*/
void FlagPlayerForNewTraining(short player_id, short type, short option)
{
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        PlrTrngRecord[plr_index].TrngType.FlaggedOption = option;
    }
}

/*
================
IsPlayerFlaggedForNewTraining

1 if a squad player is to change to another individual training than his current one, 0 if not
================
*/
short IsPlayerFlaggedForNewTraining(short plr_index, short type)
{
    short flag = FALSE;
    PSize player_id;    // our name

    player_id = GetPlayerIdFromTrainingIndex(plr_index);

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if (PlrTrngRecord[plr_index].TrngType.FlaggedOption !=
                PlrTrngRecord[plr_index].TrngType.CurrentOption) {
            flag = TRUE;
        }
    }

    return flag;
}

/*
================
UpdateTrainingStat

Applies a training stat change to a player's trained stats record
================
*/
static void UpdateTrainingStat(short player_id, short stat_type, short change)
{
    SetTrainedStat(player_id, stat_type, change);
}

/*
================
UpdateCoachAvailability

Counts down the remaining days of each available coach, removes those whose availability has expired, and generates replacement staff to keep
eight coaches available. Specialist weights favour hiring physiotherapists and dieticians when few are currently employed or on the market.
================
*/
void UpdateCoachAvailability(void)
{
    short i;
    short j;
    short k;
    short coach_num;
    short num_coaches;
    short new_coaches;
    short staff_chance[3];
    short chance;
    short num_specialists;
    short got_staff[2];
    short random_num;
    short staff_type;
    CoachInfoT *coach;

    for (coach_num = 0, num_coaches = 0; coach_num < 8; coach_num++) {
        if (UnemployedCoach[coach_num].Status == COACH_AVAILABLE) {
            if (UnemployedCoach[coach_num].Days.Available == 0) {
                UnemployedCoach[coach_num].Status = COACH_UNAVAILABLE;
                UnemployedCoach[coach_num].CoachId = 0;
            } else {
                UnemployedCoach[coach_num].Days.Available--;
                num_coaches++;
            }
        }
    }

    if (num_coaches < 8) {
        new_coaches = 8 - num_coaches;

        for (i = 0; i < 2; i++) {
            got_staff[i] = 0;
        }

        got_staff[0] = GetNumAvailableStaff(PHYSIOTHERAPY);
        if (GetCoachFromStaffIndex(PHYSIOTHERAPIST)) {
            got_staff[0]++;
        }

        got_staff[1] = GetNumAvailableStaff(DIET_AND_FITNESS);
        if (GetCoachFromStaffIndex(DIETICIAN)) {
            got_staff[1]++;
        }

        for (i = 0, j = 0; i < new_coaches; i++) {
            for (; j < 8; j++) {
                if (UnemployedCoach[j].Status != COACH_AVAILABLE) {
                    chance = 0;
                    num_specialists = 0;

                    for (k = 0; k < 2; k++) {
                        num_specialists += got_staff[k];

                        if (got_staff[k] == 1) {
                            chance += 1;
                        } else if (got_staff[k] > 1) {
                            chance = 0;
                        } else {
                            chance += 10;
                        }

                        staff_chance[k] = chance;
                    }

                    if (num_specialists < 2) {
                        chance += 10;
                    } else {
                        chance += 20;
                    }

                    staff_chance[2] = chance;

                    if (chance > 0) {
                        random_num = rand() % chance;
                        staff_type = 0;

                        while (staff_type < 3 && random_num >= staff_chance[staff_type]) {
                            staff_type++;
                        }
                    } else {
                        staff_type = 2;
                    }

                    switch (staff_type) {
                    case 0:
                        CreateRandomCoach(&UnemployedCoach[j], PHYSIOTHERAPY, -1);
                        break;

                    case 1:
                        CreateRandomCoach(&UnemployedCoach[j], DIET_AND_FITNESS, -1);
                        break;

                    case 2:
                        CreateRandomCoach(&UnemployedCoach[j], SKILLS_COACH, -1);
                        break;

                    default:
                        CreateRandomCoach(&UnemployedCoach[j], RANDOM_COACH, -1);
                        break;
                    }

                    coach = &UnemployedCoach[j];
                    if (coach) {
                        switch (coach->Skill[0]) {
                        case PHYSIOTHERAPY:
                            got_staff[0]++;
                            break;

                        case DIET_AND_FITNESS:
                            got_staff[1]++;
                            break;
                        }
                    }
                }
            }
        }
    }
}

/*
================
GetNewAvailableCoachId

The lowest number from 1 to 8 that no coach on the market has, or 0 if all eight are taken
================
*/
static short GetNewAvailableCoachId(void)
{
    short ids[8];
    short i;
    short new_id = 0;
    PSize id;    // our name

    for (i = 0; i < 8; i++) {
        ids[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        if ((id = GetCoachId(&UnemployedCoach[i])) > 0 &&
                GetCoachStatus(&UnemployedCoach[i]) == COACH_AVAILABLE) {
            ids[id - 1] = 1;
        }
    }

    for (i = 0; i < 8; i++) {
        if (ids[i] == 0) {
            new_id = i + 1;
            break;
        }
    }

    return new_id;
}

/*
================
GetNumAvailableStaff

Counts available unemployed coaches matching a specialist type, or skills coaches for any other type
================
*/
static short GetNumAvailableStaff(short staff_type)
{
    short coach_num;
    short num_staff = 0;

    for (coach_num = 0; coach_num < 8; coach_num++) {
        if (UnemployedCoach[coach_num].Status == COACH_AVAILABLE) {
            switch (staff_type) {
            case PHYSIOTHERAPY:
            case DIET_AND_FITNESS:
                if (UnemployedCoach[coach_num].Skill[0] == staff_type) {
                    num_staff++;
                }
                break;

            default:
                if (UnemployedCoach[coach_num].Skill[0] >= COACH_PHYSICAL &&
                        UnemployedCoach[coach_num].Skill[0] < NUM_COACH_SKILLS) {
                    num_staff++;
                }
                break;
            }
        }
    }

    return num_staff;
}

/*
================
GetCoachHireStatus

Whether the club can hire a coach: CAN_HIRE_COACH, NO_STAFF_VACANCY, WAGES_TOO_HIGH or WAGE_BILL_EXCEEDS_BUDGET. All staff together may cost a third
of the club's wage budget.
================
*/
short GetCoachHireStatus(CoachInfoT *coach)
{
    short status;
    short coach_num;
    short num_coaches;
    short staff_wage_bill;
    CoachInfoT *temp_coach;
    long wage_demands;
    long wage_budget;
    short i;
    short club;    // our name

    switch (coach->Skill[0]) {
    case PHYSIOTHERAPY:
        if (ClubCoach[PHYSIOTHERAPIST].Status >= COACH_EMPLOYED) {
            status = NO_STAFF_VACANCY;
        } else {
            status = CAN_HIRE_COACH;
        }
        break;

    case DIET_AND_FITNESS:
        if (ClubCoach[DIETICIAN].Status >= COACH_EMPLOYED) {
            status = NO_STAFF_VACANCY;
        } else {
            status = CAN_HIRE_COACH;
        }
        break;

    default:
        for (coach_num = 0, num_coaches = 0; coach_num < 5; coach_num++) {
            if (ClubCoach[coach_num].Status >= COACH_EMPLOYED) {
                num_coaches++;
            }
        }

        if (num_coaches >= 5) {
            status = NO_STAFF_VACANCY;
        } else {
            status = CAN_HIRE_COACH;
        }
        break;
    }

    if (status == CAN_HIRE_COACH) {
        staff_wage_bill = 0;
        club = PMW_FindHumanTeam();
        wage_demands = GetCoachWageDemands(coach);
        wage_budget = PMW_FindClubWageBudget(club) / 3;

        for (i = 0; i < MAX_COACHING_STAFF; i++) {
            if ((temp_coach = GetCoachFromStaffIndex(i))) {
                staff_wage_bill += GetCoachWages(temp_coach);
            }
        }

        if (wage_demands > wage_budget) {
            status = WAGES_TOO_HIGH;
        } else if (wage_demands + staff_wage_bill > wage_budget) {
            status = WAGE_BILL_EXCEEDS_BUDGET;
        }
    }

    return status;
}

/*
================
EmployCoach

Moves a coach into the matching vacant club coaching slot with his demanded wages and contract length in weeks, assigns him a new club coach ID,
and boosts squad mood if the coach is female
================
*/
void EmployCoach(CoachInfoT *coach)
{
    short coach_num = -1;
    short i;

    switch (coach->Skill[0]) {
    case PHYSIOTHERAPY:
        coach_num = PHYSIOTHERAPIST;
        break;

    case DIET_AND_FITNESS:
        coach_num = DIETICIAN;
        break;

    default:
        for (i = 0; i < 5; i++) {
            if (ClubCoach[i].Status < COACH_EMPLOYED) {
                coach_num = i;
                break;
            }
        }
        break;
    }

    if (coach_num >= 0 && coach_num < MAX_COACHING_STAFF) {
        coach->Status = COACH_EMPLOYED;
        coach->CoachId = TrainingParams.NewClubCoachId;
        coach->Wages = coach->WageDemands;
        coach->Contract = coach->ContractDemands * 52;
        coach->Days.Employed = 0;
        ClubCoach[coach_num] = *coach;

        TrainingParams.NewClubCoachId++;
        if (TrainingParams.NewClubCoachId <= 0) {
            TrainingParams.NewClubCoachId = 1;
            while (GetClubCoach(TrainingParams.NewClubCoachId)) {
                TrainingParams.NewClubCoachId++;
            }
        }

        if (coach->Gender == 1) {
            GiveTheLadsABoost();
        }
    }
}

/*
================
GiveTheLadsABoost

Raises the training mood of almost every squad player (49 in 50) by one and sets his morale to three, because PMW_GetMorale() is always 0
================
*/
static void GiveTheLadsABoost(void)
{
    short plr;
    PSize player_id;    // our name

    for (plr = 0; plr < 32; plr++) {
        if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
            if (rand() % 50 > 0) {
                SetPlayerMood(plr, GetPlayerMood(plr) + 1);
                PMW_SetMorale(player_id, PMW_GetMorale(player_id) + 3);
            }
        }
    }
}

/*
================
GetCoachContractSettlement

What it costs to end a coach's contract: his weekly wages for the weeks that are left, or 0 without a coach
================
*/
long GetCoachContractSettlement(CoachInfoT *coach)
{
    long wages = 0;
    short weeks;    // our name

    if (coach) {
        weeks = GetCoachContractWks(coach);
        wages = GetCoachWages(coach) * weeks;
    }

    return wages;
}

/*
================
CanPayUpCoachContract

1 if the club's budget covers the rest of a coach's contract or there is no coach, 0 if not. PMW_FindClubBudget() is always 0, so nothing but 0 can be
paid.
================
*/
short CanPayUpCoachContract(CoachInfoT *coach)
{
    short affordable = TRUE;
    short club;    // our name

    if (coach) {
        club = PMW_FindHumanTeam();
        GetCoachContractWks(coach);
        GetCoachWages(coach);

        if (GetCoachContractSettlement(coach) > PMW_FindClubBudget(club)) {
            affordable = FALSE;
        }
    }

    return affordable;
}

/*
================
TerminateEmployment

Sacks a club coach, adds his contract settlement to staff expenditure, clears him from any assigned players and the current selection, and shifts
squad training mood according to his popularity
================
*/
void TerminateEmployment(CoachInfoT *coach)
{
    short plr;
    short popularity;
    short mood_change;
    short mood;
    short club;    // our name
    short settlement;    // our name

    if (coach) {
        popularity = GetCoachPopularity(coach);
        mood_change = 0;

        if (popularity >= 95) {
            mood_change = -2;
        } else if (popularity >= 75) {
            mood_change = -1;
        } else if (popularity <= 10) {
            mood_change = 1;
        }

        club = PMW_FindHumanTeam();
        settlement = GetCoachContractSettlement(coach);
        ChangeBalance(club, -settlement);
        Finance.Staff += settlement;

        coach->Status = COACH_SACKED;

        for (plr = 0; plr < 32; plr++) {
            if (GetPlayerIdFromTrainingIndex(plr) >= 0) {
                mood = GetPlayerMood(plr);
                if (PlrTrngRecord[plr].CoachId == coach->CoachId) {
                    PlrTrngRecord[plr].CoachId = 0;
                }
                SetPlayerMood(plr, mood + mood_change);
            }
        }

        if (coach->CoachId == TrainingParams.SelectedCoach) {
            TrainingParams.SelectedCoach = 0;
        }
    }
}

/*
================
CoachHasLeft

Marks a coach with his leaving status and clears him from the current selection and any assigned squad players
================
*/
static void CoachHasLeft(CoachInfoT *coach, CoachStatusT reason)
{
    short plr;

    if (coach) {
        coach->Status = reason;

        if (coach->CoachId == TrainingParams.SelectedCoach) {
            TrainingParams.SelectedCoach = 0;
        }

        for (plr = 0; plr < 32; plr++) {
            if (GetPlayerIdFromTrainingIndex(plr) >= 0) {
                if (PlrTrngRecord[plr].CoachId == coach->CoachId) {
                    PlrTrngRecord[plr].CoachId = 0;
                }
            }
        }
    }
}

/*
================
CoachHasImproved

Promotes a coach by one grade up to 10, clears his improvement counter, updates his ambition and contract or wage demands, and queues a notification
message
================
*/
static void CoachHasImproved(CoachInfoT *coach)
{
    short greed;
    short staff_text_no;    // our name

    if (coach) {
        if (coach->CoachId > 0) {
            coach->Improvement = 0;

            if (coach->Grade < 10) {
                coach->Grade++;
                coach->Status = GetCoachAmbition(coach);

                if (coach->Status == COACH_WANTS_MORE_MONEY ||
                        coach->Status == COACH_WANTS_NEW_TERMS) {
                    if (coach->Skill[1] != COACH_NO_SKILL) {
                        greed = 100 + (100 - coach->Loyalty) / 4;
                    } else {
                        greed = 100 + (100 - coach->Loyalty) / 10;
                    }

                    coach->WageDemands = (coach->WageDemands * greed) / 100;

                    if (coach->Status == COACH_WANTS_NEW_TERMS) {
                        coach->ContractDemands = rand() % 2 + 2;
                    }
                } else if (coach->Status == COACH_WANTS_LONGER_CONTRACT) {
                    coach->ContractDemands = rand() % 2 + 1;
                }

                staff_text_no = GetCoachTextNum(coach);
                SetMessage(-1, -1, -1, -1, coach->CoachId, -1, coach->Grade, staff_text_no, -1, -1);
                BufferMessage(Make_Msg(202), PMW_GetDayNo(), 0);
            }
        }
    }
}

/*
================
CheckStaffStatus

Runs the daily status check for all employed coaching staff: counts days employed, checks language learning after a year, counts down contract weeks,
sends retirement or expiry warnings, removes departing staff, and flags unhappy coaches for review every 26 weeks
================
*/
static void CheckStaffStatus(void)
{
    short i;
    CoachInfoT *coach;
    short day_no;
    short day_of_mth;
    short month;
    short weekday;
    short year;
    short staff_text_no;
    short retire_decision;
    short age;
    short base;    // our name

    day_no = PMW_GetDayNo();

    for (i = 0; i < MAX_COACHING_STAFF; i++) {
        if ((coach = GetCoachFromStaffIndex(i))) {
            if (coach->Status >= COACH_EMPLOYED) {
                staff_text_no = GetCoachTextNum(coach);
                coach->Days.Employed++;

                if (coach->Days.Employed == 365) {
                    base = PMW_GetNationBase();

                    if (!DoesCoachSpeakaDaSameLingo(coach, base)) {
                        CoachHasLearntLanguage(coach, base);
                    }
                }

                if (coach->Days.Employed % 7 == 0) {
                    coach->Contract--;

                    if (coach->Contract == 3) {
                        if (coach->Status != COACH_DUE_TO_RETIRE) {
                            age = GetCoachAge(coach);
                            JustGetTheFuckingDate(PMW_GetSeasonNo(), day_no + 21, &weekday, &day_of_mth, &month, &year);

                            if ((coach->Gender == 0 && age > 60) || (coach->Gender == 1 && age > 55)) {
                                for (i = 0, retire_decision = 0; i < 5; i++) {    // BUG: reuses outer loop counter i
                                    if (rand() % 100 >= coach->Loyalty) {
                                        retire_decision++;
                                    }
                                }

                                if (retire_decision >= 4) {
                                    coach->Status = COACH_DUE_TO_RETIRE;
                                    SetMessage(-1, -1, -1, -1, coach->CoachId, -1, staff_text_no, month + 9, day_of_mth, year);

                                    if (coach->Gender == 0) {
                                        BufferMessage(BuildMessage((char *) GetTextAddr(2325)), day_no, 0);
                                    } else {
                                        BufferMessage(BuildMessage((char *) GetTextAddr(2326)), day_no, 0);
                                    }
                                }
                            }

                            if (coach->Status != COACH_DUE_TO_RETIRE) {
                                SetMessage(-1, -1, -1, -1, coach->CoachId, -1, staff_text_no, month + 9, day_of_mth, year);
                                BufferMessage(Make_Msg(194), day_no, 0);
                            }
                        }
                    }

                    if (coach->Contract <= 0) {
                        if (coach->Status == COACH_DUE_TO_RETIRE) {
                            SetMessage(-1, -1, -1, -1, coach->CoachId, -1, staff_text_no, -1, -1, -1);
                            BufferMessage(Make_Msg(199), day_no, 0);
                            CoachHasLeft(coach, COACH_RETIRED);
                        } else {
                            SetMessage(-1, -1, -1, -1, coach->CoachId, -1, staff_text_no, -1, -1, -1);
                            BufferMessage(Make_Msg(195), day_no, 0);
                            CoachHasLeft(coach, COACH_OUT_OF_CONTRACT);
                        }
                    } else if (coach->Contract % 26 == 0 && coach->Days.Employed >= 365) {
                        if (coach->Status == COACH_WANTS_BIGGER_CLUB ||
                                coach->Status == COACH_WANTS_OUT ||
                                coach->Status == COACH_WANTS_MORE_MONEY ||
                                coach->Status == COACH_WANTS_LONGER_CONTRACT ||
                                coach->Status == COACH_WANTS_NEW_TERMS) {
                            coach->AwaitingReview = 1;
                        }
                    }
                }
            }
        }
    }
}

/*
================
DetermineMoodOfStaff

Updates each skills coach's mood, workload, and efficiency from how many players are assigned to him compared with his grade's optimum load and the
club's average
================
*/
static void DetermineMoodOfStaff(void)
{
    short i;
    CoachInfoT *coach;
    short num_plrs;
    short num_coaches = 0;
    short diff;
    short tolerance;
    short plrs_in_trng = 0;
    short avg_plrs;
    short avg_adjust = 0;
    short workload;
    short mood;
    short optimum_plrs;
    short grade;    // our name

    for (i = 0; i < 32; i++) {
        if (GetCoachFromTrainingIndex(i)) {
            plrs_in_trng++;
        }
    }

    for (i = 0; i < 5; i++) {
        if ((coach = GetCoachFromStaffIndex(i))) {
            num_coaches++;

            if (GetCoachGrade(coach) < 6) {
                avg_adjust += 3;
            }
        }
    }

    if (num_coaches > 0) {
        avg_plrs = (plrs_in_trng + avg_adjust) / num_coaches;

        for (i = 0; i < 5; i++) {
            if ((coach = GetCoachFromStaffIndex(i))) {
                num_coaches++;    // guess: nothing reads it any more

                grade = GetCoachGrade(coach);
                mood = GetCoachMood(coach);
                workload = GetCoachWorkload(coach);
                num_plrs = GetNumPlayersWithCoach(coach);

                if (grade >= 6) {
                    optimum_plrs = 8;
                    tolerance = -2;
                } else {
                    optimum_plrs = 5;
                    tolerance = -1;
                }

                diff = num_plrs - optimum_plrs;

                if (diff > 0 || diff < tolerance) {
                    if (abs(diff - avg_plrs) >= 4) {
                        mood -= diff * 5;
                    } else {
                        mood -= (diff * 5) / 2;
                    }
                } else {
                    mood += 5;
                }

                if (diff != 0) {
                    workload += diff;
                } else if (workload > 50) {
                    workload--;
                } else if (workload < 50) {
                    workload++;
                }

                SetCoachWorkload(coach, workload);
                SetCoachMood(coach, mood);
                CalcCoachEfficiency(coach, num_plrs);
            }
        }
    }
}

/*
================
DeterminePopularityOfStaff

Lowers each skills coach's popularity when his assigned players' average training mood is OK or worse, with an extra loyalty-weighted chance to drop
by one
================
*/
static void DeterminePopularityOfStaff(void)
{
    short i;
    short plr;
    CoachInfoT *coach;
    CoachInfoT *temp_coach;
    short plrs_in_trng;
    short total_mood;
    short avg_mood;
    short popularity;

    for (i = 0; i < 5; i++) {
        if ((coach = GetCoachFromStaffIndex(i))) {
            plrs_in_trng = 0;
            total_mood = 0;
            popularity = GetCoachPopularity(coach);

            for (plr = 0; plr < 32; plr++) {
                if ((temp_coach = GetCoachFromTrainingIndex(plr))) {
                    if (coach->CoachId == temp_coach->CoachId) {
                        plrs_in_trng++;
                        total_mood += GetPlayerMood(plr);
                    }
                }
            }

            if (plrs_in_trng > 0) {
                avg_mood = total_mood / plrs_in_trng;
            } else {
                avg_mood = TRNG_MOOD_DELIGHTED;
            }

            if (avg_mood < TRNG_MOOD_OK) {
                popularity -= 2;
            } else if (avg_mood == TRNG_MOOD_OK) {
                popularity--;
            }

            if (rand() % 101 < GetCoachLoyalty(coach)) {
                popularity--;
            }

            SetCoachPopularity(coach, popularity);
        }
    }
}

/*
================
CalcCoachEfficiency

Recalculates a coach's efficiency (at least 20) from his mood and whether his assigned players exceed his grade's optimum load. Pass a negative
num_plrs to count his assigned players automatically.
================
*/
void CalcCoachEfficiency(CoachInfoT *coach, short num_plrs)
{
    short mood;
    short optimum_plrs;
    short group_management;
    short grade;
    short diff;    // our name
    short efficiency;    // our name

    if (coach) {
        mood = GetCoachMood(coach);
        grade = GetCoachGrade(coach);

        if (num_plrs < 0) {
            num_plrs = GetNumPlayersWithCoach(coach);
        }

        if (grade >= 6) {
            optimum_plrs = 8;
        } else {
            optimum_plrs = 5;
        }

        diff = num_plrs - optimum_plrs;

        if (diff > 0) {
            group_management = 100 - (diff * 50) / optimum_plrs;
        } else {
            group_management = 100;
        }

        efficiency = (mood + group_management) / 2;

        if (efficiency < 20) {
            efficiency = 20;
        }

        SetCoachEfficiency(coach, efficiency);
    }
}

/*
================
GetCoachEffectOnPlayer

How well a coach works with a player, in percent, from his popularity, grade and efficiency and whether they share a language; 0 without a coach
================
*/
short GetCoachEffectOnPlayer(CoachInfoT *coach, PSize player_id)
{
    short effectiveness = 0;
    short language_barrier;
    short plr_nation;    // our name
    short popularity;    // our name
    short grade;    // our name

    if (coach) {
        language_barrier = 2;
        GetCoachNationality(coach);
        plr_nation = PMW_GetNationality(player_id);

        if (DoesCoachSpeakaDaSameLingo(coach, plr_nation)) {
            language_barrier = 1;
        }

        popularity = GetCoachPopularity(coach);
        grade = GetCoachGrade(coach);

        effectiveness = ((popularity + 100) * (grade + 2)) / (language_barrier * 40) + 40;
        effectiveness = (effectiveness * GetCoachEfficiency(coach)) / 100;
    }

    return effectiveness;
}

/*
================
GetCoachingEffectOnTeam

The average effect of the club's skills coaches on the team's training, from each one's mood, popularity and grade, or 0 if there are none
================
*/
static short GetCoachingEffectOnTeam(void)
{
    short i;
    short num_staff;
    short effectiveness = 0;
    short mood;    // our name
    short popularity;    // our name
    short grade;    // our name

    for (i = 0, num_staff = 0; i < 5; i++) {
        if (ClubCoach[i].Status >= COACH_EMPLOYED) {
            mood = GetCoachMood(&ClubCoach[i]);
            popularity = GetCoachPopularity(&ClubCoach[i]);
            grade = GetCoachGrade(&ClubCoach[i]);
            effectiveness += ((mood + popularity + 200) * grade) / 40;
            num_staff++;
        }
    }

    if (num_staff > 1) {
        effectiveness /= num_staff;
    }

    return effectiveness;
}

/*
================
GetStaffToPlayerRatio

The players who can train with the team in percent of those that the club's coaches can look after: 8 for a coach of grade 6 or higher, 5 for any
other
================
*/
short GetStaffToPlayerRatio(void)
{
    CoachInfoT *coach;
    short max_plrs = 0;
    short num_plrs = 0;
    short i;
    short ratio;    // our name

    for (i = 0; i < 5; i++) {
        if ((coach = GetCoachFromStaffIndex(i))) {
            if (GetCoachGrade(coach) >= 6) {
                max_plrs += 8;
            } else {
                max_plrs += 5;
            }
        }
    }

    for (i = 0; i < 32; i++) {
        if (GetStatusForTeamTrng(i, 0) == 0) {
            num_plrs++;
        }
    }

    if (max_plrs < 1) {
        max_plrs = 1;
    }

    ratio = (num_plrs * 100) / max_plrs;

    return ratio;
}

/*
================
IsItCoachSpeciality

1 if an individual training option is one of a coach's two specialities, 0 if not
================
*/
short IsItCoachSpeciality(CoachInfoT *coach, short option)
{
    short is_it = FALSE;

    if (coach) {
        switch (option) {
        case PLR_PHYSICAL_TRAINING:
            if (coach->Skill[0] == COACH_PHYSICAL || coach->Skill[1] == COACH_PHYSICAL) {
                is_it = TRUE;
            }
            break;

        case PLR_KEEPING_TRAINING:
            if (coach->Skill[0] == COACH_KEEPING || coach->Skill[1] == COACH_KEEPING) {
                is_it = TRUE;
            }
            break;

        case PLR_HEADING_TRAINING:
            if (coach->Skill[0] == COACH_HEADING || coach->Skill[1] == COACH_HEADING) {
                is_it = TRUE;
            }
            break;

        case PLR_PASSING_TRAINING:
            if (coach->Skill[0] == COACH_PASSING || coach->Skill[1] == COACH_PASSING) {
                is_it = TRUE;
            }
            break;

        case PLR_SHOOTING_TRAINING:
            if (coach->Skill[0] == COACH_SHOOTING || coach->Skill[1] == COACH_SHOOTING) {
                is_it = TRUE;
            }
            break;

        case PLR_TACKLING_TRAINING:
            if (coach->Skill[0] == COACH_TACKLING || coach->Skill[1] == COACH_TACKLING) {
                is_it = TRUE;
            }
            break;

        case PLR_BALL_SKILLS_TRAINING:
            if (coach->Skill[0] == COACH_BALL_SKILLS || coach->Skill[1] == COACH_BALL_SKILLS) {
                is_it = TRUE;
            }
            break;

        case PLR_FREEKICK_TRAINING:
        case PLR_PENALTY_TRAINING:
            if (coach->Skill[0] == COACH_DEADBALL || coach->Skill[1] == COACH_DEADBALL) {
                is_it = TRUE;
            }
            break;
        }
    }

    return is_it;
}

/*
================
GetRandomCoachNationality

The given nation with the given chance in percent, else another nation of the coaches at random, in up to ten attempts
================
*/
static short GetRandomCoachNationality(short nation, short chance)
{
    short foreign;
    short num_nations;
    short found;
    short i;

    num_nations = 0;
    found = nation;

    while (CoachNationalities[num_nations] >= 0) {
        num_nations++;
    }

    foreign = TRUE;
    if (chance > 0) {
        foreign = rand() % 100 >= chance;
    }

    if (foreign) {
        if (num_nations > 1) {
            i = 0;
            do {
                found = CoachNationalities[rand() % num_nations];
                i++;
            } while (found == nation && i < 10);
        }
    }

    return found;
}

/*
================
FindRandomPlayerByNation

A random active player of a nation, from player 2 on, or any random active player if the nation has none
================
*/
PSize FindRandomPlayerByNation(short nation)
{
    PSize player_id;
    PSize num_natives;
    PSize which_native;
    PSize native_picked;
    PSize count;

    for (player_id = 2, num_natives = 0; player_id < ACTIVE_PLAYERS; player_id++) {
        if (GetNationality(player_id) == nation) {
            num_natives++;
        }
    }

    if (num_natives > 0) {
        which_native = rand() % num_natives;

        for (player_id = 2, count = 0; player_id < ACTIVE_PLAYERS; player_id++) {
            if (GetNationality(player_id) == nation) {
                if (count == which_native) {
                    native_picked = player_id;
                    break;
                } else {
                    count++;
                }
            }
        }
    } else {
        native_picked = rand() % (ACTIVE_PLAYERS - 2) + 1;
    }

    return native_picked;
}

/*
================
SetPlayersFlaggedTraining

Queues the next individual training option for a player in his training record
================
*/
void SetPlayersFlaggedTraining(PSize player_id, short type, short option)
{
    short plr_index;

    for (plr_index = 0; plr_index < 32; plr_index++) {
        if (PlrTrngRecord[plr_index].PlayerId == player_id) {
            PlrTrngRecord[plr_index].TrngType.FlaggedOption = option;
        }
    }
}

/*
================
SetPlayersCurrentTraining

Sets a squad player's active individual training option
================
*/
static void SetPlayersCurrentTraining(short plr_index, short type, short option)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TrngType.CurrentOption = option;
    }
}

/*
================
SetStatusForTeamTrng

Sets the team training status flags for a squad player
================
*/
void SetStatusForTeamTrng(short plr_index, short type, short status)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TrngType.TeamTrngStatus = status;
    }
}

/*
================
SetStatusForPlrTrng

Sets the individual training status flags for a squad player
================
*/
void SetStatusForPlrTrng(short plr_index, short type, short status)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TrngType.PlrTrngStatus = status;
    }
}

/*
================
SuspendTraining

Marks a squad player's team and individual training as suspended
================
*/
void SuspendTraining(PSize player_id)
{
    short plr_index;    // our name
    short status;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        status = GetStatusForTeamTrng(plr_index, 0);
        SetStatusForTeamTrng(plr_index, 0, status | 1);
        status = GetStatusForPlrTrng(plr_index, 0);
        SetStatusForPlrTrng(plr_index, 0, status | 1);
        status = GetStatusForTeamTrng(plr_index, 1);
        SetStatusForTeamTrng(plr_index, 1, status | 1);
        status = GetStatusForPlrTrng(plr_index, 1);
        SetStatusForPlrTrng(plr_index, 1, status | 1);
    }
}

/*
================
RecommenceTraining

Clears the suspended flag on a squad player's team and individual training
================
*/
void RecommenceTraining(PSize player_id)
{
    short plr_index;
    short status;

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if ((status = GetStatusForTeamTrng(plr_index, 0)) & 1) {
            SetStatusForTeamTrng(plr_index, 0, status ^ 1);
        }

        if ((status = GetStatusForPlrTrng(plr_index, 0)) & 1) {
            SetStatusForPlrTrng(plr_index, 0, status ^ 1);
        }
    }
}

/*
================
SetProgressOnPlrTrng

Sets a squad player's individual training progress, clamping negative values to zero
================
*/
static void SetProgressOnPlrTrng(short plr_index, short type, short progress)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (type >= 0 && type < 2) {
            if (progress < 0) {
                progress = 0;
            }

            PlrTrngRecord[plr_index].TrngType.Progress = progress;
        }
    }
}

/*
================
SetMaxImprovementOnPlrTrng

Sets a squad player's target improvement for individual training
================
*/
static void SetMaxImprovementOnPlrTrng(short plr_index, short type, short improvement)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (type >= 0 && type < 2) {
            PlrTrngRecord[plr_index].TrngType.Improvement = improvement;
        }
    }
}

/*
================
SetImprovementRateOnPlrTrng

Sets a squad player's per-session improvement rate for individual training
================
*/
static void SetImprovementRateOnPlrTrng(short plr_index, short type, short rate)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (type >= 0 && type < 2) {
            PlrTrngRecord[plr_index].TrngType.ImprovementRate = rate;
        }
    }
}

/*
================
SetMaxWksOnPlrTrng

Sets the target duration in weeks for a squad player's individual training
================
*/
static void SetMaxWksOnPlrTrng(short plr_index, short type, short weeks)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (type >= 0 && type < 2) {
            PlrTrngRecord[plr_index].TrngType.MaxWeeks = weeks;
        }
    }
}

/*
================
SetNumDaysOnPlrTrng

Sets the number of days a squad player has spent on his current individual training
================
*/
static void SetNumDaysOnPlrTrng(short plr_index, short type, short days)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TrngType.DaysInTraining = days;
    }
}

/*
================
SetLastDayTrained

Records the day number on which a squad player last took part in individual training
================
*/
static void SetLastDayTrained(short plr_index, short type, short day_no)
{
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].TrngType.LastDayTrained = day_no;
    }
}

/*
================
SetTotalSessionsOnPlrTrng

Sets the total number of sessions a squad player has completed in his current individual training
================
*/
static void SetTotalSessionsOnPlrTrng(short plr_index, short type, short sessions)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (type >= 0 && type < 2) {
            PlrTrngRecord[plr_index].TrngType.TotalSessions = sessions;
        }
    }
}

/*
================
SetPlayerMood

Sets a squad player's training mood, clamped between 0 and 6
================
*/
static void SetPlayerMood(short plr_index, short mood)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (mood < TRNG_MOOD_PISSED_OFF) {
            mood = TRNG_MOOD_PISSED_OFF;
        } else if (mood > TRNG_MOOD_DELIGHTED) {
            mood = TRNG_MOOD_DELIGHTED;
        }

        PlrTrngRecord[plr_index].Mood = mood;
    }
}

/*
================
SetPsychometer

Adds psycho_pts to a squad player's psychometer, clamped between 0 and 10, and queues an attitude warning when it reaches 10. If the psychometer is
already at 10, it instead drops the player's morale by 5 and training mood by 1.
================
*/
void SetPsychometer(PSize player_id, short psycho_pts, short message_day)
{
    short plr_index;
    short psychometer;
    short change;

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (PlrTrngRecord[plr_index].Psychometer < 10) {
            psychometer = psycho_pts + PlrTrngRecord[plr_index].Psychometer;

            if (psychometer >= 10) {
                psychometer = 10;
                SetMessage(-1, -1, player_id, -1, -1, -1, -1, -1, -1, -1);
                BufferMessage(Make_Msg(203), message_day, 0);
            } else if (psychometer < 0) {
                psychometer = 0;
            }

            PlrTrngRecord[plr_index].Psychometer = psychometer;
        } else {
            change = psycho_pts;

            if (change > 1) {
                change /= 2;
            }

            UpdateTrainingStat(PlrTrngRecord[plr_index].PlayerId, 25, -change);    // SetTrainedStat() has none of these three stats, so nothing changes
            UpdateTrainingStat(PlrTrngRecord[plr_index].PlayerId, 24, -change);
            UpdateTrainingStat(PlrTrngRecord[plr_index].PlayerId, 23, change);
            SetMorale(player_id, GetMorale(player_id) - 5);
            SetPlayerMood(plr_index, GetPlayerMood(plr_index) - 1);
        }
    }
}

/*
================
SetPhysicalEffort

Sets a squad player's accumulated physical effort, clamped between 0 and 100
================
*/
static void SetPhysicalEffort(short plr_index, short effort)
{
    if (plr_index >= 0 && plr_index < 32) {
        if (effort > 100) {
            effort = 100;
        } else if (effort < 0) {
            effort = 0;
        }

        PlrTrngRecord[plr_index].PhysicalEffort = effort;
    }
}

/*
================
SetTeamsFlaggedTraining

Sets the planned team training option for a given weekday and session slot
================
*/
void SetTeamsFlaggedTraining(short weekday, short session, short option)
{
    if (weekday >= 0 && weekday < 7 && session >= 0 && session < 4) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            TeamTrainingSchedule[weekday][session].Planned = option;
        }
    }
}

/*
================
SetTeamsCurrentTraining

Sets the active team training option for a given weekday and session slot
================
*/
static void SetTeamsCurrentTraining(short weekday, short session, short option)
{
    if (weekday >= 0 && weekday < 7 && session >= 0 && session < 4) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            TeamTrainingSchedule[weekday][session].Trained = option;
        }
    }
}

/*
================
AssignCoachToPlayer

Assigns a club coach to a squad player's training record, or unassigns his coach if coach_id is not a valid club coach
================
*/
void AssignCoachToPlayer(PSize player_id, PSize coach_id)
{
    short plr_index;

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (GetClubCoach(coach_id)) {
            PlrTrngRecord[plr_index].CoachId = coach_id;
        } else {
            PlrTrngRecord[plr_index].CoachId = 0;
        }
    }
}

/*
================
SetCoachMood

Sets a coach's mood, clamped between 1 and 100
================
*/
void SetCoachMood(CoachInfoT *coach, short mood)
{
    if (coach) {
        if (mood < 1) {
            mood = 1;
        } else if (mood > 100) {
            mood = 100;
        }

        coach->Mood = mood;
    }
}

/*
================
SetCoachPopularity

Sets a coach's popularity, clamped between 1 and 100
================
*/
void SetCoachPopularity(CoachInfoT *coach, short popularity)
{
    if (coach) {
        if (popularity < 1) {
            popularity = 1;
        } else if (popularity > 100) {
            popularity = 100;
        }

        coach->Popularity = popularity;
    }
}

/*
================
SetCoachImprovement

Sets a coach's improvement counter and promotes him if he is below grade 10 and has reached the threshold for his current grade
================
*/
void SetCoachImprovement(CoachInfoT *coach, short improvement)
{
    short pts[9] = { 25, 26, 27, 28, 29, 33, 36, 39, 42 };

    if (coach) {
        coach->Improvement = improvement;

        if (coach->Grade >= 1 && coach->Grade < 10) {
            if (coach->Improvement >= pts[coach->Grade - 1]) {
                CoachHasImproved(coach);
            }
        }
    }
}

/*
================
SetCoachWorkload

Sets a coach's workload, clamped between 1 and 100
================
*/
void SetCoachWorkload(CoachInfoT *coach, short workload)
{
    if (coach) {
        if (workload < 1) {
            workload = 1;
        } else if (workload > 100) {
            workload = 100;
        }

        coach->Workload = workload;
    }
}

/*
================
SetCoachEfficiency

Sets a coach's efficiency, clamped between 1 and 100
================
*/
void SetCoachEfficiency(CoachInfoT *coach, short efficiency)
{
    if (coach) {
        if (efficiency < 1) {
            efficiency = 1;
        } else if (efficiency > 100) {
            efficiency = 100;
        }

        coach->Efficiency = efficiency;
    }
}

/*
================
SetCoachWages

Sets a coach's weekly wages
================
*/
void SetCoachWages(CoachInfoT *coach, long wages)
{
    if (coach) {
        coach->Wages = wages;
    }
}

/*
================
SetCoachWageDemands

Sets a coach's demanded weekly wages
================
*/
void SetCoachWageDemands(CoachInfoT *coach, long wages)
{
    if (coach) {
        coach->WageDemands = wages;
    }
}

/*
================
SetCoachContractWks

Sets the remaining weeks on a coach's contract
================
*/
void SetCoachContractWks(CoachInfoT *coach, long weeks)
{
    if (coach) {
        coach->Contract = weeks;
    }
}

/*
================
SetCoachContractDemands

Sets a coach's demanded contract length in years
================
*/
void SetCoachContractDemands(CoachInfoT *coach, long years)
{
    if (coach) {
        coach->ContractDemands = years;
    }
}

/*
================
GetPlayersTrainingIndex

The slot (0 to 31) of a player's training record, or -1 if he has none
================
*/
short GetPlayersTrainingIndex(PSize player_id)
{
    short plr;
    short index = -1;

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        for (plr = 0; plr < 32; plr++) {
            if (PlrTrngRecord[plr].PlayerId == player_id) {
                index = plr;
                break;
            }
        }
    }

    return index;
}

/*
================
GetPlayerIdFromTrainingIndex

The player whose training record is in a slot (0 to 31), or -1 if there is no such slot or no active player in it
================
*/
PSize GetPlayerIdFromTrainingIndex(short plr_index)
{
    PSize player_id;

    if (plr_index >= 0 && plr_index < 32) {
        if ((player_id = PlrTrngRecord[plr_index].PlayerId) >= ACTIVE_PLAYERS) {
            player_id = -1;
        }
    } else {
        player_id = -1;
    }

    return player_id;
}

/*
================
GetPlayersFlaggedTraining

The individual training that a player changes to next. Nothing sets the result for a player without a training record.
================
*/
short GetPlayersFlaggedTraining(PSize player_id, short type)
{
    short training;    // BUG: left uninitialised when player_id has no training record
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        training = PlrTrngRecord[plr_index].TrngType.FlaggedOption;
    }

    return training;
}

/*
================
GetPlayersCurrentTraining

A player's current individual training. Nothing sets the result for a player without a training record.
================
*/
short GetPlayersCurrentTraining(PSize player_id, short type)
{
    short training;    // BUG: left uninitialised when player_id has no training record
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        training = PlrTrngRecord[plr_index].TrngType.CurrentOption;
    }

    return training;
}

/*
================
GetPlrsRecommendedTraining

The recommended individual training option for a player, or -1 if the player has no training record
================
*/
short GetPlrsRecommendedTraining(PSize player_id)
{
    short training = -1;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        training = PlrTrngRecord[plr_index].RecommendedTrng;
    }

    return training;
}

/*
================
GetStatusForTeamTrng

What keeps a squad player from training with the team: bit 0 if he is suspended, bit 1 if he is injured, 0 if nothing does. A slot that doesn't exist
counts as suspended.
================
*/
short GetStatusForTeamTrng(short plr_index, short type)
{
    short status = 1;

    if (plr_index >= 0 && plr_index < 32) {
        status = PlrTrngRecord[plr_index].TrngType.TeamTrngStatus;
    }

    return status;
}

/*
================
GetStatusForPlrTrng

What keeps a squad player from his individual training: bit 0 if it is suspended, bit 1 if he is injured, 0 if nothing does. A slot that doesn't exist
counts as suspended.
================
*/
short GetStatusForPlrTrng(short plr_index, short type)
{
    short status = 1;

    if (plr_index >= 0 && plr_index < 32) {
        status = PlrTrngRecord[plr_index].TrngType.PlrTrngStatus;
    }

    return status;
}

/*
================
GetPlayerMood

A squad player's mood about his training, from TRNG_MOOD_PISSED_OFF to TRNG_MOOD_DELIGHTED, or TRNG_MOOD_OK if there is no such slot
================
*/
short GetPlayerMood(short plr_index)
{
    short mood = TRNG_MOOD_OK;

    if (plr_index >= 0 && plr_index < 32) {
        mood = PlrTrngRecord[plr_index].Mood;
    }

    return mood;
}

/*
================
GetPsychometer

A player's psychometer level (0 to 10). Nothing sets the result for a player without a training record.
================
*/
short GetPsychometer(PSize player_id)
{
    short psycho_pts;    // BUG: left uninitialised when player_id has no training record
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        psycho_pts = PlrTrngRecord[plr_index].Psychometer;
    }

    return psycho_pts;
}

/*
================
GetPhysicalEffort

How much effort a squad player's training has cost him (0 to 100), or 0 if there is no such slot
================
*/
short GetPhysicalEffort(short plr_index)
{
    short effort = 0;

    if (plr_index >= 0 && plr_index < 32) {
        effort = PlrTrngRecord[plr_index].PhysicalEffort;
    }

    return effort;
}

/*
================
GetTeamsFlaggedTraining

The team training planned for a session of a weekday, or TEAM_NO_TRAINING if there is no such day or session
================
*/
short GetTeamsFlaggedTraining(short weekday, short session)
{
    short training;

    if (weekday >= 0 && weekday < 7 && session >= 0 && session < 4) {
        training = TeamTrainingSchedule[weekday][session].Planned;
    } else {
        training = TEAM_NO_TRAINING;
    }

    return training;
}

/*
================
GetTeamsCurrentTraining

The team training that takes place in a session of a weekday, or TEAM_NO_TRAINING if there is no such day or session
================
*/
short GetTeamsCurrentTraining(short weekday, short session)
{
    short training;

    if (weekday >= 0 && weekday < 7 && session >= 0 && session < 4) {
        training = TeamTrainingSchedule[weekday][session].Trained;
    } else {
        training = TEAM_NO_TRAINING;
    }

    return training;
}

/*
================
GetNumSessionsTrained

Counts how many sessions in the active weekly team training schedule use a given standard team training option
================
*/
short GetNumSessionsTrained(short option)
{
    short num_sessions = 0;
    short day;
    short session;

    if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
        for (day = 0; day < 7; day++) {
            for (session = 0; session < 4; session++) {
                if (TeamTrainingSchedule[day][session].Trained == option) {
                    num_sessions++;
                }
            }
        }
    }

    return num_sessions;
}

/*
================
GetNumSessionsPlanned

Counts how many sessions in the planned weekly team training schedule use a given standard team training option
================
*/
short GetNumSessionsPlanned(short option)
{
    short num_sessions = 0;
    short day;
    short session;

    if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
        for (day = 0; day < 7; day++) {
            for (session = 0; session < 4; session++) {
                if (TeamTrainingSchedule[day][session].Planned == option) {
                    num_sessions++;
                }
            }
        }
    }

    return num_sessions;
}

/*
================
GetAmountOfRestPlanned

Counts the planned rest sessions across the weekly schedule, weighting each TEAM_NO_TRAINING slot as a full session on days 0 to 4 and half a
session on days 5 and 6
================
*/
short GetAmountOfRestPlanned(void)
{
    short num_sessions = 0;
    short day;
    short session;

    for (day = 0; day < 7; day++) {
        for (session = 0; session < 4; session++) {
            if (TeamTrainingSchedule[day][session].Planned == TEAM_NO_TRAINING) {
                if (day < 5) {
                    num_sessions += 2;
                } else {
                    num_sessions += 1;
                }
            }
        }
    }

    num_sessions /= 2;

    return num_sessions;
}

/*
================
GetNumSessionsPlannedThisDay

Counts how many sessions planned for a given weekday use a given standard team training option
================
*/
short GetNumSessionsPlannedThisDay(short day, short option)
{
    short num_sessions = 0;
    short session;

    if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
        if (day >= 0 && day < 7) {
            for (session = 0; session < 4; session++) {
                if (TeamTrainingSchedule[day][session].Planned == option) {
                    num_sessions++;
                }
            }
        }
    }

    return num_sessions;
}

/*
================
GetCoachInitial

A coach's initial letter, or '\0' without a coach
================
*/
char GetCoachInitial(CoachInfoT *coach)
{
    short initial = '\0';

    if (coach) {
        initial = coach->Initial;
    }

    return initial;
}

/*
================
GetCoachSurname

A coach's surname, or NULL without a coach or if his surname's number is not in the table
================
*/
char *GetCoachSurname(CoachInfoT *coach)
{
    char *surname = NULL;

    if (coach) {
        if (coach->Surname >= 0 && coach->Surname < 6000) {
            surname = SurnameLookUp[coach->Surname];
        }
    }

    return surname;
}

/*
================
GetCoachId

A coach's ID, or 0 without a coach
================
*/
PSize GetCoachId(CoachInfoT *coach)
{
    PSize id = 0;

    if (coach) {
        id = coach->CoachId;
    }

    return id;
}

/*
================
GetCoachAddr

The coach with a number, from the market for 1 to 8 and from the club for higher ones, or NULL if there is none
================
*/
CoachInfoT *GetCoachAddr(PSize coach_id)
{
    CoachInfoT *coach = NULL;
    short i;

    if (coach_id > 8) {
        for (i = 0; i < MAX_COACHING_STAFF; i++) {
            if (ClubCoach[i].CoachId > 0 && ClubCoach[i].CoachId == coach_id) {
                coach = &ClubCoach[i];
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (UnemployedCoach[i].CoachId > 0 && UnemployedCoach[i].CoachId == coach_id) {
                coach = &UnemployedCoach[i];
            }
        }
    }

    return coach;
}

/*
================
GetCoachAssignedToPlayer

The club's coach who trains a player, or NULL if the player has no training record or no coach
================
*/
CoachInfoT *GetCoachAssignedToPlayer(PSize player_id)
{
    CoachInfoT *coach;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        coach = GetClubCoach(PlrTrngRecord[plr_index].CoachId);
    } else {
        coach = NULL;
    }

    return coach;
}

/*
================
GetCoachFromTrainingIndex

The club's coach who trains the player of a training record's slot (0 to 31), or NULL if there is none
================
*/
CoachInfoT *GetCoachFromTrainingIndex(short plr_index)
{
    CoachInfoT *coach;

    if (plr_index >= 0 && plr_index < 32) {
        coach = GetClubCoach(PlrTrngRecord[plr_index].CoachId);
    } else {
        coach = NULL;
    }

    return coach;
}

/*
================
GetCoachFromStaffIndex

The club's coach in a staff slot (0 to 4 skills coaches, 5 physiotherapist, 6 dietician), or NULL if there is none
================
*/
CoachInfoT *GetCoachFromStaffIndex(short coach_no)
{
    CoachInfoT *coach = NULL;

    if (coach_no >= 0 && coach_no < MAX_COACHING_STAFF) {
        if (ClubCoach[coach_no].Status >= COACH_EMPLOYED) {
            coach = &ClubCoach[coach_no];
        }
    }

    return coach;
}

/*
================
GetCoachTextNum

The number of the text for a coach's job: 416 for a physiotherapist, 418 for a dietician, 411 for any other coach, or -1 without a coach
================
*/
short GetCoachTextNum(CoachInfoT *coach)
{
    short text_no = -1;

    if (coach) {
        switch (coach->Skill[0]) {
        case PHYSIOTHERAPY:
            text_no = 416;
            break;

        case DIET_AND_FITNESS:
            text_no = 418;
            break;

        default:
            text_no = 411;
            break;
        }
    }

    return text_no;
}

/*
================
GetNumWeeksOnPlrTrng

The full weeks that a player has spent on his current individual training, or -1 if he has no training record
================
*/
short GetNumWeeksOnPlrTrng(PSize player_id, short type)
{
    short weeks;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        weeks = PlrTrngRecord[plr_index].TrngType.DaysInTraining / 7;
    } else {
        weeks = -1;
    }

    return weeks;
}

/*
================
GetLastDayTrained

The day on which a squad player last had his individual training. Nothing sets the result if there is no such slot.
================
*/
static short GetLastDayTrained(short plr_index, short type)
{
    short day_no;    // BUG: left uninitialised when plr_index is out of range

    if (plr_index >= 0 && plr_index < 32) {
        day_no = PlrTrngRecord[plr_index].TrngType.LastDayTrained;
    }

    return day_no;
}

/*
================
GetApproxWksOnPlrTrng

About how many weeks a player needs to the next improvement with an individual training option: -3 without a coach, -2 without a training record or
any improvement, -1 if no skills sessions are planned
================
*/
short GetApproxWksOnPlrTrng(PSize player_id, short option)
{
    short weeks;
    short plr_index;
    short progress;
    short improvement;
    short sessions_planned;
    short percent_effective;
    short sessions;
    short improvement_rate;
    short max_wks;
    short remaining;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (GetCoachAssignedToPlayer(player_id)) {
            if (option == GetPlayersCurrentTraining(player_id, 0)) {
                improvement_rate = GetImprovementRateOnPlrTrng(player_id, 0);
                improvement = GetMaxImprovementOnPlrTrng(player_id, 0);
                progress = GetProgressOnPlrTrng(player_id, 0);
            } else {
                CalcPotentialImprovement(plr_index, 0, option, &improvement, &improvement_rate, &max_wks);
                progress = 0;
            }

            improvement_rate = GetActualImprovementRate(player_id, option, 100, improvement_rate);
            sessions_planned = GetNumSessionsPlanned(TEAM_SKILLS_TRAINING);
            percent_effective = 100;

            if (sessions_planned > 6) {
                percent_effective += (sessions_planned - 6) / 2;
                percent_effective = (percent_effective * 6) / sessions_planned;
                sessions = sessions_planned + (sessions_planned - 3);
            } else {
                sessions = sessions_planned;
            }

            improvement_rate = (improvement_rate * percent_effective) / 100;
            remaining = improvement - progress;

            if (improvement_rate > 0) {
                if (sessions > 0) {
                    remaining /= improvement_rate;
                    weeks = remaining / sessions + 1;
                } else {
                    weeks = -1;
                }
            } else {
                weeks = -2;
            }
        } else {
            weeks = -3;
        }
    } else {
        weeks = -2;
    }

    return weeks;
}

/*
================
RecommendTrngForPlr

The individual training that a player should do next, from what matters in his position, what he has trained before and which stats are below 100:
PLR_NO_TRAINING if he has no training record, -1 if nothing can improve him
================
*/
short RecommendTrngForPlr(PSize player_id)
{
    short plr_index;
    short option = PLR_NO_TRAINING;
    short plr_type;
    short can_improve;
    short i;
    short j;
    struct {
        short option;
        short when;
        short weighting;
    } prev_trng[10], temp_previous;
    short priority[4][9] = {    // by the player's position: keeper, defender, midfielder, forward
        { PLR_KEEPING_TRAINING, PLR_PHYSICAL_TRAINING, PLR_PASSING_TRAINING, PLR_TACKLING_TRAINING,
            PLR_BALL_SKILLS_TRAINING, PLR_PENALTY_TRAINING, -1, -1, -1 },
        { PLR_TACKLING_TRAINING, PLR_HEADING_TRAINING, PLR_PASSING_TRAINING, PLR_PHYSICAL_TRAINING,
            PLR_BALL_SKILLS_TRAINING, PLR_SHOOTING_TRAINING, PLR_PENALTY_TRAINING, PLR_FREEKICK_TRAINING, -1 },
        { PLR_PHYSICAL_TRAINING, PLR_BALL_SKILLS_TRAINING, PLR_PASSING_TRAINING, PLR_TACKLING_TRAINING,
            PLR_FREEKICK_TRAINING, PLR_SHOOTING_TRAINING, PLR_PENALTY_TRAINING, PLR_HEADING_TRAINING, -1 },
        { PLR_SHOOTING_TRAINING, PLR_PHYSICAL_TRAINING, PLR_HEADING_TRAINING, PLR_BALL_SKILLS_TRAINING,
            PLR_FREEKICK_TRAINING, PLR_PENALTY_TRAINING, PLR_PASSING_TRAINING, PLR_TACKLING_TRAINING, -1 }
    };
    short factor;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        plr_type = PMW_GetPositionType(player_id);

        for (i = 0; i < END_PLR_STD_OPTIONS; i++) {
            prev_trng[i].option = i;
            prev_trng[i].weighting = 0;
            if (PlrTrngRecord[plr_index].History.Standard[i].When > 0) {
                prev_trng[i].when = (int) PlrTrngRecord[plr_index].History.Standard[i].When;
            } else {
                prev_trng[i].when = -1;
            }
        }

        for (i = 0; i < END_PLR_STD_OPTIONS - 2; i++) {
            for (j = i + 1; i < END_PLR_STD_OPTIONS - 1; i++) {    // BUG: tests and increments i instead of j
                if (prev_trng[j].when < prev_trng[i].when) {
                    temp_previous = prev_trng[j];
                    prev_trng[j] = prev_trng[i];
                    prev_trng[i] = temp_previous;
                }
            }
        }

        for (i = 0; i < 9; i++) {
            if (priority[plr_type][i] != -1) {
                for (j = 0, factor = 10; j < END_PLR_STD_OPTIONS; j++) {
                    if (prev_trng[j].option != -1) {
                        if (prev_trng[j].option == priority[plr_type][i]) {
                            prev_trng[j].weighting = (10 - i) * factor;
                            break;
                        } else if (prev_trng[j].when >= 0) {
                            factor--;
                        }
                    }
                }
            } else {
                break;
            }
        }

        for (i = 0; i < END_PLR_STD_OPTIONS - 1; i++) {
            for (j = i + 1; j < END_PLR_STD_OPTIONS; j++) {
                if (prev_trng[j].weighting > prev_trng[i].weighting) {
                    temp_previous = prev_trng[j];
                    prev_trng[j] = prev_trng[i];
                    prev_trng[i] = temp_previous;
                }
            }
        }

        for (i = 0, option = -1; i < END_PLR_STD_OPTIONS && option < 0; i++) {
            can_improve = 0;

            switch (prev_trng[i].option) {
            case PLR_PHYSICAL_TRAINING:
                if (GetStat(player_id, STAT_PACE, 0) < 100) {
                    can_improve++;
                }
                if (GetStat(player_id, STAT_POWER, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_KEEPING_TRAINING:
                if (GetStat(player_id, STAT_KEEPING, 0) < 100) {
                    can_improve++;
                }
                if (plr_type == PTYPE_KPR) {
                    if (GetStat(player_id, STAT_HEADING, 0) < 100) {
                        can_improve++;
                    }
                    if (GetStat(player_id, STAT_CONTROL, 0) < 100) {
                        can_improve++;
                    }
                }
                break;

            case PLR_HEADING_TRAINING:
                if (GetStat(player_id, STAT_HEADING, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_PASSING_TRAINING:
                if (GetStat(player_id, STAT_PASSING, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_SHOOTING_TRAINING:
                if (GetStat(player_id, STAT_SHOOTING, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_TACKLING_TRAINING:
                if (GetStat(player_id, STAT_TACKLING, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_BALL_SKILLS_TRAINING:
                if (GetStat(player_id, STAT_DRIBBLING, 0) < 100) {
                    can_improve++;
                }
                if (plr_type != PTYPE_KPR) {
                    if (GetStat(player_id, STAT_CONTROL, 0) < 100) {
                        can_improve++;
                    }
                }
                break;

            case PLR_FREEKICK_TRAINING:
                if (GetStat(player_id, STAT_DEADBALL, 0) < 100) {
                    can_improve++;
                }
                break;

            case PLR_PENALTY_TRAINING:
                if (GetStat(player_id, STAT_COMPOSURE, 0) < 100) {
                    can_improve++;
                }
                break;
            }

            if (can_improve > 0) {
                option = prev_trng[i].option;
            }
        }
    }

    return option;
}

/*
================
GetMaxWksOnPlrTrng

How many weeks a player's current individual training should take, or -1 if he has no training record
================
*/
short GetMaxWksOnPlrTrng(PSize player_id, short type)
{
    short weeks;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        weeks = PlrTrngRecord[plr_index].TrngType.MaxWeeks;
    } else {
        weeks = -1;
    }

    return weeks;
}

/*
================
GetMaxWksForPersonalDev

How many weeks one of the options for personal development takes, or 0 for any other option
================
*/
short GetMaxWksForPersonalDev(TrainingOptionsT option)
{
    short option_list[5] = { 10, 8, 6, 1, 4 };
    short weeks;

    if (option >= START_PLR_SPEC_OPTIONS && option < END_PLR_SPEC_OPTIONS) {
        weeks = option_list[option - START_PLR_SPEC_OPTIONS];
    } else {
        weeks = 0;
    }

    return weeks;
}

/*
================
GetNumDaysOnPlrTrng

The days that a squad player has spent on his current individual training, or -1 if there is no such slot
================
*/
static short GetNumDaysOnPlrTrng(short plr_index, short type)
{
    short days;

    if (plr_index >= 0 && plr_index < 32) {
        days = PlrTrngRecord[plr_index].TrngType.DaysInTraining;
    } else {
        days = -1;
    }

    return days;
}

/*
================
GetReactionToProgressTime

How a player likes the time that his training took: 2 within max_days, 1 up to tolerance days longer, 0 after that
================
*/
static short GetReactionToProgressTime(short max_days, short tolerance, short days_in_trng)
{
    short happiness;

    if (days_in_trng <= max_days) {
        happiness = 2;
    } else if (days_in_trng <= max_days + tolerance) {
        happiness = 1;
    } else {
        happiness = 0;
    }

    return happiness;
}

/*
================
GetNumSessionsOnPlrTrng

The sessions that a player has had of his current individual training, or -1 if he has no training record
================
*/
short GetNumSessionsOnPlrTrng(PSize player_id, short type)
{
    short sessions;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        sessions = PlrTrngRecord[plr_index].TrngType.TotalSessions;
    } else {
        sessions = -1;
    }

    return sessions;
}

/*
================
GetProgressOnTeamTrng

A player's progress to the next improvement with one of the team's training options, or 0 if he has no training record or there is no such option
================
*/
short GetProgressOnTeamTrng(PSize player_id, short option)
{
    short progress = 0;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            option -= START_TEAM_STD_OPTIONS;
            progress = PlrTrngRecord[plr_index].TeamTrng.Progress[option];
        }
    }

    return progress;
}

/*
================
GetMaxImprovementOnTeamTrng

The progress that a player needs for the next improvement with one of the team's training options, or 0 if he has no training record or there is no
such option
================
*/
short GetMaxImprovementOnTeamTrng(PSize player_id, short option)
{
    short improvement = 0;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (option >= START_TEAM_STD_OPTIONS && option < END_TEAM_STD_OPTIONS) {
            option -= START_TEAM_STD_OPTIONS;
            improvement = PlrTrngRecord[plr_index].TeamTrng.Improvement[option];
        }
    }

    return improvement;
}

/*
================
GetActualImprovementRate

A player's improvement rate in individual training, changed by the effect of the training and of his coach, and doubled if the option is one of the
coach's specialities. Without a coach it stays as it is.
================
*/
short GetActualImprovementRate(PSize player_id, short option, short training_effect, short improvement_rate)
{
    CoachInfoT *coach;
    short coach_effect;    // our name
    short speciality;    // our name

    if ((coach = GetCoachAssignedToPlayer(player_id))) {
        coach_effect = GetCoachEffectOnPlayer(coach, player_id);
        speciality = IsItCoachSpeciality(coach, option) + 1;

        improvement_rate *= speciality;
        improvement_rate = ((long) improvement_rate * training_effect * coach_effect) / 10000;
    }

    return improvement_rate;
}

/*
================
GetProgressOnPlrTrng

A player's progress in his current individual training, or 0 if he has no training record or there is no such type
================
*/
short GetProgressOnPlrTrng(PSize player_id, short type)
{
    short progress = 0;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        if (type >= 0 && type < 2) {
            progress = PlrTrngRecord[plr_index].TrngType.Progress;
        }
    }

    return progress;
}

/*
================
AssessProgressOnPlrTrng

How a player gets on with an individual training option, from NOT_TRAINING to HAS_NOT_STARTED_YET, or -1 if he has no training record
================
*/
short AssessProgressOnPlrTrng(PSize player_id, short option)
{
    short plr_index;
    short progress;
    short assessment = -1;
    short days_trained;
    short improvement;
    short improvement_rate;
    short predicted_progress;
    short progress_rate;
    short max_wks;
    short current_option;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        current_option = GetPlayersCurrentTraining(player_id, 0);

        if (GetStatusForPlrTrng(plr_index, 0) == 0 && current_option != PLR_NO_TRAINING) {
            if (option != current_option) {
                CalcPotentialImprovement(plr_index, 0, current_option, &improvement,
                        &improvement_rate, &max_wks);    // BUG: passes current_option instead of option
                progress = 0;
                days_trained = 0;
            } else {
                progress = GetProgressOnPlrTrng(player_id, 0);
                improvement = GetMaxImprovementOnPlrTrng(player_id, 0);
                days_trained = GetNumDaysOnPlrTrng(plr_index, 0);
            }

            if (progress >= improvement && progress > 0) {
                assessment = CANNOT_IMPROVE_ANY_MORE;
            } else if (progress == 0 && days_trained == 0) {
                assessment = HAS_NOT_STARTED_YET;
            } else if (GetNumSessionsOnPlrTrng(player_id, 0) < 3) {
                assessment = TOO_EARLY_FOR_ASSESSMENT;
            } else {
                improvement_rate = GetImprovementRateOnPlrTrng(player_id, 0);
                GetMaxWksOnPlrTrng(player_id, 0);
                predicted_progress = days_trained * improvement_rate;

                if (predicted_progress > 0) {
                    progress_rate = (progress * 100) / predicted_progress;
                } else {
                    progress_rate = 1;
                }

                if (progress_rate < 5) {
                    assessment = NOT_IMPROVING;
                } else if (progress_rate < 30) {
                    assessment = IMPROVING_SLOWLY;
                } else if (progress_rate < 60) {
                    assessment = IMPROVING_GRADUALLY;
                } else if (progress_rate <= 99) {
                    assessment = MAKING_GOOD_PROGRESS;
                } else {
                    assessment = IMPROVING_RAPIDLY;
                }
            }
        } else {
            assessment = NOT_TRAINING;
        }
    }

    return assessment;
}

/*
================
GetNumImprovedPlayers

The number of squad players who can't improve any more in their individual training and are not to change to another
================
*/
short GetNumImprovedPlayers(void)
{
    short plr;
    short num_plrs = 0;
    PSize player_id;    // our name
    short option;    // our name

    for (plr = 0; plr < 32; plr++) {
        if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
            if (!IsPlayerFlaggedForNewTraining(plr, 0)) {
                option = GetPlayersCurrentTraining(player_id, 0);
                if (AssessProgressOnPlrTrng(player_id, option) == CANNOT_IMPROVE_ANY_MORE) {
                    num_plrs++;
                }
            }
        }
    }

    return num_plrs;
}

/*
================
GetYDOReportTextNo

Always -1
================
*/
short GetYDOReportTextNo(PSize player_id)
{
    return -1;
}

/*
================
GetMaxImprovementOnPlrTrng

The progress that a player needs for the next improvement in his individual training, or 0 if he has no training record
================
*/
short GetMaxImprovementOnPlrTrng(PSize player_id, short type)
{
    short improvement = 0;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        improvement = PlrTrngRecord[plr_index].TrngType.Improvement;
    }

    return improvement;
}

/*
================
GetImprovementRateOnPlrTrng

What a session of individual training adds to a player's progress, or 0 if he has no training record
================
*/
short GetImprovementRateOnPlrTrng(PSize player_id, short type)
{
    short rate = 0;
    short plr_index;    // our name

    if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
        rate = PlrTrngRecord[plr_index].TrngType.ImprovementRate;
    }

    return rate;
}

/*
================
HasPlrImprovedOnPlrTrng

1 if a player has made all the progress that his individual training aims at, 0 if not
================
*/
short HasPlrImprovedOnPlrTrng(PSize player_id, short type)
{
    short improved = FALSE;
    short max_improvement;    // our name

    if (GetPlayersTrainingIndex(player_id) != -1) {
        max_improvement = GetMaxImprovementOnPlrTrng(player_id, type);
        if (GetProgressOnPlrTrng(player_id, type) >= max_improvement) {
            improved = max_improvement > 0;
        }
    }

    return improved;
}

/*
================
GetTrainedStat

What training has added to one of a player's stats, or 0 if he has no training record or the stat can't be trained
================
*/
short GetTrainedStat(PSize player_id, short stat_type)
{
    short stat_val = 0;
    PlayerStatsT *trained_stats;
    short plr_index;    // our name

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
            trained_stats = &PlrTrngRecord[plr_index].TrainedStats;
        } else {
            trained_stats = NULL;
        }

        if (trained_stats) {
            switch (stat_type) {
            case STAT_KEEPING:
                stat_val = trained_stats->Keeping;
                break;

            case STAT_HEADING:
                stat_val = trained_stats->Heading;
                break;

            case STAT_TACKLING:
                stat_val = trained_stats->Tackling;
                break;

            case STAT_PASSING:
                stat_val = trained_stats->Passing;
                break;

            case STAT_SHOOTING:
                stat_val = trained_stats->Shooting;
                break;

            case STAT_DRIBBLING:
                stat_val = trained_stats->Dribbling;
                break;

            case STAT_DEADBALL:
                stat_val = trained_stats->Deadball;
                break;

            case STAT_CONTROL:
                stat_val = trained_stats->Control;
                break;

            case STAT_PACE:
                stat_val = trained_stats->Pace;
                break;

            case STAT_AGILITY:
                stat_val = trained_stats->Agility;
                break;

            case STAT_POWER:
                stat_val = trained_stats->Power;
                break;

            case STAT_STAMINA:
                stat_val = trained_stats->Stamina;
                break;

            case STAT_RESILIENCE:
                stat_val = trained_stats->Resilience;
                break;

            case STAT_VISION:
                stat_val = trained_stats->Vision;
                break;

            case STAT_COMPOSURE:
                stat_val = trained_stats->Composure;
                break;

            case STAT_AGGRESSION:
                stat_val = trained_stats->Aggression;
                break;

            case STAT_SPIRIT:
                stat_val = trained_stats->Spirit;
                break;

            case STAT_INTELLIGENCE:
                stat_val = trained_stats->Intelligence;
                break;

            case STAT_LEADERSHIP:
                stat_val = trained_stats->Leadership;
                break;

            case STAT_CONSISTENCY:
                stat_val = trained_stats->Consistency;
                break;

            case STAT_GREED:
                stat_val = trained_stats->Greed;
                break;

            case STAT_LOYALTY:
                stat_val = trained_stats->Loyalty;
                break;
            }
        }
    }

    return stat_val;
}

/*
================
SetTrainedStat

Adds to what training has given a player in one of his stats, unless the stat gets higher than 100 (what he can do) or 200 (his personality)
================
*/
void SetTrainedStat(PSize player_id, short stat_type, short stat_val)
{
    PlayerStatsT *trained_stats;
    short orig_stat;
    short plr_index;    // our name

    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if ((plr_index = GetPlayersTrainingIndex(player_id)) != -1) {
            trained_stats = &PlrTrngRecord[plr_index].TrainedStats;
        } else {
            trained_stats = NULL;
        }

        orig_stat = PMW_GetStat(player_id, stat_type, 0);

        if (trained_stats) {
            switch (stat_type) {
            case STAT_KEEPING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Keeping += stat_val;
                }
                break;

            case STAT_HEADING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Heading += stat_val;
                }
                break;

            case STAT_TACKLING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Tackling += stat_val;
                }
                break;

            case STAT_PASSING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Passing += stat_val;
                }
                break;

            case STAT_SHOOTING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Shooting += stat_val;
                }
                break;

            case STAT_DRIBBLING:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Dribbling += stat_val;
                }
                break;

            case STAT_DEADBALL:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Deadball += stat_val;
                }
                break;

            case STAT_CONTROL:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Control += stat_val;
                }
                break;

            case STAT_PACE:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Pace += stat_val;
                }
                break;

            case STAT_AGILITY:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Agility += stat_val;
                }
                break;

            case STAT_POWER:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Power += stat_val;
                }
                break;

            case STAT_STAMINA:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Stamina += stat_val;
                }
                break;

            case STAT_RESILIENCE:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Resilience += stat_val;
                }
                break;

            case STAT_VISION:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Vision += stat_val;
                }
                break;

            case STAT_COMPOSURE:
                if (orig_stat + stat_val <= 100) {
                    trained_stats->Composure += stat_val;
                }
                break;

            case STAT_AGGRESSION:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Aggression += stat_val;
                }
                break;

            case STAT_SPIRIT:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Spirit += stat_val;
                }
                break;

            case STAT_INTELLIGENCE:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Intelligence += stat_val;
                }
                break;

            case STAT_LEADERSHIP:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Leadership += stat_val;
                }
                break;

            case STAT_CONSISTENCY:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Consistency += stat_val;
                }
                break;

            case STAT_GREED:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Greed += stat_val;
                }
                break;

            case STAT_LOYALTY:
                if (orig_stat + stat_val <= 200) {
                    trained_stats->Loyalty += stat_val;
                }
                break;
            }
        }
    }
}

/*
================
GetClubCoach

The club's coach with a number, or NULL if there is none
================
*/
CoachInfoT *GetClubCoach(PSize coach_id)
{
    short i;
    CoachInfoT *coach = NULL;

    if (coach_id > 0) {
        for (i = 0; i < MAX_COACHING_STAFF; i++) {
            if (ClubCoach[i].CoachId == coach_id) {
                coach = &ClubCoach[i];
                break;
            }
        }
    }

    return coach;
}

/*
================
GetNumClubCoaches

The number of coaches whom the club employs, with or without the physiotherapist and the dietician
================
*/
short GetNumClubCoaches(short all_staff_flag)
{
    short i;
    short count;
    short max;

    if (all_staff_flag) {
        max = MAX_COACHING_STAFF;
    } else {
        max = 5;
    }

    for (i = 0, count = 0; i < max; i++) {
        if (ClubCoach[i].CoachId > 0) {
            count++;
        }
    }

    return count;
}

/*
================
GetCoachMood

A coach's mood (1 to 100), or 1 without a coach
================
*/
short GetCoachMood(CoachInfoT *coach)
{
    short mood = 1;

    if (coach) {
        mood = coach->Mood;
    }

    return mood;
}

/*
================
GetCoachPopularity

A coach's popularity (1 to 100), or 1 without a coach
================
*/
short GetCoachPopularity(CoachInfoT *coach)
{
    short pop = 1;

    if (coach) {
        pop = coach->Popularity;
    }

    return pop;
}

/*
================
GetCoachImprovement

A coach's count of improvements, or 0 without a coach
================
*/
short GetCoachImprovement(CoachInfoT *coach)
{
    short improvement = 0;

    if (coach) {
        improvement = coach->Improvement;
    }

    return improvement;
}

/*
================
GetCoachLoyalty

A coach's loyalty (1 to 100), or 1 without a coach
================
*/
short GetCoachLoyalty(CoachInfoT *coach)
{
    short loyalty = 1;

    if (coach) {
        loyalty = coach->Loyalty;
    }

    return loyalty;
}

/*
================
GetCoachAmbition

What a coach wants after his promotion, from five throws of the dice each against his loyalty, popularity and mood; COACH_EMPLOYED without a coach. A
loyal coach asks for a longer contract or new terms, any other for a bigger club if his grade is above the club's level, for more money or a way out.
The level is always 1, because PMW_GetClubReputation() is always 0.
================
*/
static short GetCoachAmbition(CoachInfoT *coach)
{
    short loyalty = 0;
    short popularity = 0;
    short mood = 0;
    short i;
    short wants = COACH_EMPLOYED;
    short club_level;
    short club;    // our name

    if (coach) {
        club = PMW_FindHumanTeam();
        club_level = (PMW_GetClubReputation(club) + 10) / 10;

        for (i = 0; i < 5; i++) {
            if (rand() % 100 < coach->Loyalty) {
                loyalty++;
            }

            if (rand() % 100 < coach->Popularity) {
                popularity++;
            }

            if (rand() % 100 < coach->Mood) {
                mood++;
            }
        }

        if (loyalty >= 3) {
            if (mood >= 3 || popularity >= 3) {
                wants = COACH_WANTS_LONGER_CONTRACT;
            } else {
                wants = COACH_WANTS_NEW_TERMS;
            }
        } else {
            if (coach->Grade > club_level) {
                wants = COACH_WANTS_BIGGER_CLUB;
            } else if (mood >= 3 || popularity >= 3) {
                wants = COACH_WANTS_MORE_MONEY;
            } else {
                wants = COACH_WANTS_OUT;
            }
        }
    }

    return wants;
}

/*
================
GetCoachWorkload

A coach's workload (1 to 100), or 1 without a coach
================
*/
short GetCoachWorkload(CoachInfoT *coach)
{
    short workload = 1;

    if (coach) {
        workload = coach->Workload;
    }

    return workload;
}

/*
================
GetCoachEfficiency

A coach's efficiency (1 to 100), or 1 without a coach
================
*/
short GetCoachEfficiency(CoachInfoT *coach)
{
    short efficiency = 1;

    if (coach) {
        efficiency = coach->Efficiency;
    }

    return efficiency;
}

/*
================
GetCoachGrade

A coach's grade (1 to 10), or 1 without a coach
================
*/
short GetCoachGrade(CoachInfoT *coach)
{
    short grade = 1;

    if (coach) {
        grade = coach->Grade;
    }

    return grade;
}

/*
================
GetCoachSpeciality

One of a coach's two specialities (skill_no 0 or 1), or COACH_NO_SKILL without a coach
================
*/
short GetCoachSpeciality(CoachInfoT *coach, short skill_no)
{
    short skill = COACH_NO_SKILL;

    if (coach) {
        skill = coach->Skill[skill_no];
    }

    return skill;
}

/*
================
GetCoachNationality

A coach's nationality, or the human player's nation without a coach
================
*/
short GetCoachNationality(CoachInfoT *coach)
{
    short nation;

    nation = PMW_GetNationBase();

    if (coach) {
        nation = coach->Nationality;
    }

    return nation;
}

/*
================
GetCoachAge

A coach's age in years, or 0 without a coach
================
*/
short GetCoachAge(CoachInfoT *coach)
{
    short age = 0;

    if (coach) {
        age = (PMW_GetYear() - coach->Born) % 100;
    }

    return age;
}

/*
================
GetCoachGender

A coach's gender (0 for male, 1 for female), or 0 without a coach
================
*/
short GetCoachGender(CoachInfoT *coach)
{
    short gender = 0;

    if (coach) {
        gender = coach->Gender;
    }

    return gender;
}

/*
================
GetCoachStatus

A coach's status, or COACH_UNAVAILABLE without a coach
================
*/
short GetCoachStatus(CoachInfoT *coach)
{
    short status = COACH_UNAVAILABLE;

    if (coach) {
        status = coach->Status;
    }

    return status;
}

/*
================
GetCoachContractWks

The weeks that are left of a coach's contract, or 0 without a coach
================
*/
short GetCoachContractWks(CoachInfoT *coach)
{
    short contract = 0;

    if (coach) {
        contract = coach->Contract;
    }

    return contract;
}

/*
================
GetCoachContractDemands

The years for which a coach wants his contract, or 0 without a coach
================
*/
short GetCoachContractDemands(CoachInfoT *coach)
{
    short contract = 0;

    if (coach) {
        contract = coach->ContractDemands;
    }

    return contract;
}

/*
================
GetCoachWages

A coach's weekly wages, or 0 without a coach
================
*/
short GetCoachWages(CoachInfoT *coach)
{
    short wages = 0;

    if (coach) {
        wages = coach->Wages;
    }

    return wages;
}

/*
================
GetCoachWageDemands

The weekly wages that a coach asks for, or 0 without a coach
================
*/
short GetCoachWageDemands(CoachInfoT *coach)
{
    short wages = 0;

    if (coach) {
        wages = coach->WageDemands;
    }

    return wages;
}

/*
================
GetNumCoachLanguages

The number of languages that a coach has learnt (0 to 5), or 0 without a coach
================
*/
short GetNumCoachLanguages(CoachInfoT *coach)
{
    short lingos = 0;
    short i;

    if (coach) {
        for (i = 0; i < 5; i++) {
            if (coach->Languages[i] != -1) {
                lingos++;
            }
        }
    }

    return lingos;
}

/*
================
CoachHasLearntLanguage

The number of languages that a coach still has room for, or 0 without a coach. Neither base nor a new language is looked at.
================
*/
static short CoachHasLearntLanguage(CoachInfoT *coach, short base)
{
    short learnt = 0;
    short i;

    if (coach) {
        for (i = 0; i < 5; i++) {
            if (coach->Languages[i] == -1) {
                learnt++;
            }
        }
    }

    return learnt;
}

/*
================
DoISpeakaYourLingo

Always 0. The loop over a nation's three languages has lost its contents.
================
*/
short DoISpeakaYourLingo(short coach_lingo, short plr_nation)
{
    short i;

    for (i = 0; i < 3; i++) {
    }

    return 0;
}

/*
================
DoesCoachSpeakaDaSameLingo

1 if a coach and a player's nation share a language, 0 if not: the same nation or a coach from the human player's nation will do. The loops over the
languages that the coach has learnt have lost their contents.
================
*/
short DoesCoachSpeakaDaSameLingo(CoachInfoT *coach, short plr_nation)
{
    short parliamo = FALSE;
    short i;
    short j;
    short coach_nation;    // our name

    if (coach) {
        coach_nation = GetCoachNationality(coach);

        if (coach_nation < 111 && plr_nation < 111) {
            if (coach_nation == plr_nation || coach_nation == PMW_GetNationBase()) {
                parliamo = TRUE;
            } else {
                for (i = 0; i < 5; i++) {
                    if (coach->Languages[i] != -1) {
                        for (j = 0; j < 3; j++) {
                        }
                    }
                }
            }
        }
    }

    return parliamo;
}

/*
================
GetNumPlayersWithCoach

The number of squad players whom a coach trains, or 0 without a coach
================
*/
short GetNumPlayersWithCoach(CoachInfoT *coach)
{
    short plr;
    short num_plrs = 0;
    CoachInfoT *temp_coach;

    if (coach) {
        for (plr = 0; plr < 32; plr++) {
            temp_coach = GetCoachFromTrainingIndex(plr);

            if (GetCoachId(coach) == GetCoachId(temp_coach)) {
                num_plrs++;
            }
        }
    }

    return num_plrs;
}

/*
================
GetSizeOfCoachingGroup

The number of squad players who are to train an individual or special option
================
*/
short GetSizeOfCoachingGroup(short option)
{
    short group = 0;
    PSize player_id;
    short plr;

    if (option >= START_PLR_STD_OPTIONS && option < END_PLR_STD_OPTIONS) {
        for (plr = 0; plr < 32; plr++) {
            if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
                if (GetPlayersFlaggedTraining(player_id, 0) == option) {
                    group++;
                }
            }
        }
    } else if (option >= START_PLR_SPEC_OPTIONS && option < END_PLR_SPEC_OPTIONS) {
        for (plr = 0; plr < 32; plr++) {
            if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
                if (GetPlayersFlaggedTraining(player_id, 1) == option) {
                    group++;
                }
            }
        }
    }

    return group;
}

/*
================
GetBlankTrngRecord

A free slot for a training record. If all 32 are taken, the slot of a player who has left the human player's squad, or slot 1 if nobody has.
================
*/
static short GetBlankTrngRecord(void)
{
    short plr_index = -1;
    short i;
    short j;
    short ok;
    short count;
    short club;    // our name

    for (i = 0; i < 32; i++) {
        if (PlrTrngRecord[i].PlayerId == -1) {
            plr_index = i;
            break;
        }
    }

    if (plr_index == -1) {
        club = PMW_FindHumanTeam();
        GetSquad(club);

        for (i = 0; i < 32; i++) {
            ok = FALSE;

            for (j = 0; j < 32; j++) {
                if (Squad[j] == -1) {
                    break;
                }

                if (Squad[j] == PlrTrngRecord[i].PlayerId) {
                    ok = TRUE;
                    break;
                }
            }

            if (ok) {
                for (j = 0, count = 0; j < 32; j++) {
                    count++;
                    if (count >= 2) {
                        plr_index = j;
                        break;
                    }
                }
            } else {
                plr_index = i;
                break;
            }
        }
    }

    return plr_index;
}

/*
================
AIClubCoaching

A day's training of all players of the clubs that the computer runs. They lose match fitness after the season and fitness while they are injured, and
on day 6 they rest, exercise and train skills.
================
*/
static void AIClubCoaching(void)
{
    PSize player_id;
    short fitness;
    short today;
    short final_day;
    short injury_type;
    short rest;
    short exercise;
    short skills;
    short club;
    short age;
    short human_club;
    short fatigue;    // our name
    short percent;    // our name
    int sessions;    // our name

    today = PMW_GetDayNo();
    final_day = PMW_GetFinalDay();
    human_club = PMW_FindHumanTeam();

    for (player_id = 1; player_id < ACTIVE_PLAYERS; player_id++) {
        club = GetClub(player_id);

        if (club < MAX_TEAMS && club != human_club) {
            if (today >= final_day + 28) {
                fitness = GetMatchFitness(player_id);
                fitness -= rand() % 3;
                SetMatchFitness(player_id, fitness);
                continue;
            }

            if (PMW_GetInjuryFlag(player_id)) {
                injury_type = PMW_InjuryType(player_id);
            } else {
                injury_type = 0;
            }

            if (injury_type) {
                fitness = GetFitness(player_id) - (100 - PMW_GetStat(player_id, STAT_STAMINA, 0)) / 10;
                SetFitness(player_id, fitness);
                continue;
            }

            if (GetPosition(player_id) != POSITION_MANAGER) {
                age = GetClubReputation(club);

                if (GetNation(club) != PMW_GetNationBase()) {
                    age = 60;
                } else {
                    age += 15;
                }

                SetTeamWork(club, age * 2);
                SetFreeKickSkills(club, age);
                SetCornerSkills(club, age);
                SetPenaltySkills(club, age);

                if (today == 6) {
                    exercise = 0;
                    rest = 0;
                    skills = 0;

                    fitness = GetFitness(player_id);
                    fatigue = GetFatigue(player_id);

                    if (fatigue) {
                        rest = 5;
                    } else if (fitness < 60) {
                        percent = (fitness * 100) / 60;
                        sessions = percent / 20;
                        exercise = 5 - sessions;
                    }

                    if (club < MAX_TEAMS) {
                        skills = 5;
                    }

                    AITrainingEffect(player_id, rest * 20, exercise * 20, skills * 20);
                }
            }
        }
    }
}

/*
================
AITrainingEffect

What rest, exercise and skills training do to a player of a club that the computer runs: rest takes his fatigue away, exercise makes him fitter, up to
48, and skills training can injure or tire him
================
*/
static void AITrainingEffect(PSize player_id, short rest, short exercise, short skills)
{
    short fatigue;
    short fitness;
    short percent;
    short age;
    short club;
    short training;
    short coach_effect = 1;
    short max_non_match_fitness;
    short efficiency;
    short dietician_effect = 0;
    short psycho_effect = 0;
    short temp_fitness;
    short pos;    // our name

    age = GetAge(player_id);
    club = GetClub(player_id);

    if (GetDietitionContract(club)) {
        dietician_effect = GetDietition(club);
    }

    if (GetPsychoContract(club)) {
        psycho_effect = GetPsycho(club);
    }

    if (GetCoachContract(club)) {
        coach_effect = GetCoach(club) + 1;
    }

    pos = GetPosition(player_id);

    switch (pos) {
    case POSITION_KEEPER:
        if (GetCoachGKContract(club)) {
            coach_effect = GetCoachGK(club) * 2;
        }
        break;

    case 1:
    case 2:
    case 3:
    case 4:
        if (GetCoachDFContract(club)) {
            coach_effect = GetCoachDF(club) * 2;
        }
        break;

    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (GetCoachMDContract(club)) {
            coach_effect = GetCoachMD(club) * 2;
        }
        break;

    case 10:
    case 11:
    case 12:
        if (GetCoachFWContract(club)) {
            coach_effect = GetCoachFW(club) * 2;
        }
        break;
    }

    if (rand() % 30 < coach_effect && exercise) {
        exercise += rand() % coach_effect;
    }

    if (rand() % 30 < coach_effect && skills) {
        skills += rand() % coach_effect;
    }

    fitness = GetFitness(player_id) - (100 - PMW_GetStat(player_id, STAT_STAMINA, 0)) / 10;
    SetFitness(player_id, fitness);

    if (rest) {
        for (percent = 0, efficiency = 0; percent < rest; percent++) {
            training = 20 - psycho_effect;
            if (training > 0) {
                if (rand() % training == 1) {
                    efficiency++;
                }
            }
        }

        if (efficiency > 0) {
            fatigue = GetFatigue(player_id);
            percent = 20 - age;

            if (percent < 0) {
                percent = 0;
            } else {
                percent /= 2;
            }

            percent = rand() % (percent + efficiency) + 1;
            fatigue -= percent;
            SetFatigue(player_id, fatigue);

            if (efficiency >= 5) {
                ChangeMorale(player_id, rand() % 10);
            }
        }
    }

    if (exercise) {
        for (percent = 0, efficiency = 0; percent < exercise; percent++) {
            training = 20 - dietician_effect;
            if (training > 0) {
                if (rand() % training == 1) {
                    efficiency++;
                }
            }
        }

        if (efficiency > 0) {
            max_non_match_fitness = 48;
            fitness = GetFitness(player_id);
            percent = 20 - age;

            if (percent < 0) {
                percent = 0;
            } else {
                percent /= 2;
            }

            percent = (rand() % (percent + 2 + efficiency) + 1) * 5;
            temp_fitness = fitness + percent;

            if (fitness < max_non_match_fitness) {
                if (temp_fitness > max_non_match_fitness) {
                    temp_fitness = max_non_match_fitness;
                }
            }

            SetFitness(player_id, temp_fitness);
        }
    }

    if (skills && player_id >= 2) {
        efficiency = 20 - age;

        if (efficiency >= 2) {
            if (rand() % efficiency >= 2) {
                for (percent = 0, efficiency = 0; percent < skills; percent++) {
                    if (rand() % 20 == 1) {
                        efficiency++;
                    }
                }

                skills = efficiency;
                PlayerInjuries(player_id, 0);

                percent = 0;
                while (skills) {
                    skills--;
                    if (rand() % 5 == 0) {
                        percent++;
                    }
                }

                if (percent) {
                    percent = 100;
                    training = (age * 46815) / 100;

                    if (training < 100 && age) {
                        if (rand() % 30 >= coach_effect && PMW_GetSeasonNo() <= 0) {
                            percent = (percent - training) / 2;

                            if (percent + GetFatigue(player_id) > 15) {
                                SetFatigue(player_id, 15);
                            } else {
                                SetFatigue(player_id, GetFatigue(player_id) + percent);
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
AIAgeTraining

Lowers the teamwork and the free kick, corner and penalty skills of every club but the human player's. In this game the skills are always 0 and can't
be set.
================
*/
void AIAgeTraining(void)
{
    short club;
    short human_club;
    short skill;    // our name

    human_club = PMW_FindHumanTeam();

    for (club = 0; club < MAX_TEAMS; club++) {
        if (club != human_club) {
            skill = GetTeamWork(club);
            skill -= (skill * 35) / 100;
            SetTeamWork(club, skill);

            skill = GetCornerSkills(club);
            skill -= skill / 4;
            SetCornerSkills(club, skill);

            skill = GetPenaltySkills(club);
            skill -= skill / 4;
            SetPenaltySkills(club, skill);

            skill = GetFreeKickSkills(club);
            skill -= skill / 4;
            SetFreeKickSkills(club, skill);
        }
    }
}

/*
================
YouthCoachWork

Lets clubs of the human player's nation turn a player without a club into a youth player. Nothing sets squad_size, and it is the club, not the
player's club, that is compared with TEAM_NONE, so CreateYouthPlayer() is never called.
================
*/
void YouthCoachWork(void)
{
    short club;
    short coach_effect;
    short development_effect;
    short player_id;
    short new_position;
    short base;
    short plr_pos;
    short squad_size;    // BUG: nothing sets squad_size
    short human_club;

    base = PMW_GetNationBase();
    human_club = PMW_FindHumanTeam();
    new_position = rand() % 7;

    for (club = 0; club < 250; club++) {
        if (GetNation(club) == base && GetDivision(club) < 4) {
            if (squad_size < 29) {
                if (club == human_club) {
                    coach_effect = PMW_GetClubReputationFactor(club, base) / 10;
                    development_effect = PMW_GetClubReputationFactor(club, base) / 10;
                } else {
                    coach_effect = GetCoachYouth(club);
                    development_effect = GetYDO(club);
                }

                if (coach_effect > 0) {
                    if (rand() % 120 < coach_effect) {
                        for (player_id = 0; player_id < ACTIVE_PLAYERS; player_id++) {
                            plr_pos = GetPosition(player_id);
                            GetClub(player_id);    // BUG: return value ignored; the test below checks club instead

                            if (club == TEAM_NONE && plr_pos != POSITION_MANAGER && player_id >= 2) {
                                if ((new_position == 0 && plr_pos == POSITION_KEEPER) ||
                                        (new_position != 0 && plr_pos != POSITION_KEEPER)) {
                                    if (squad_size < 31) {
                                        if (FindBidInfo(player_id) == -1) {
                                            CreateYouthPlayer(player_id, club, development_effect);
                                            player_id = ACTIVE_PLAYERS;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
CreateYouthPlayer

Turns a player into a youth player of 16 years for Club, with random stats and an ability curve that depends on Quality, and tells the human player
about him
================
*/
static void CreateYouthPlayer(short Player, short Club, short Quality)
{
    short value;
    short max_quality;    // our name
    short base;    // our name
    short curve;    // our name

    max_quality = Quality * 3;
    value = 50 - max_quality;
    base = rand() % (max_quality + 1);
    curve = (rand() % value + base) * 5 + rand() % 5;

    SetBidCount(Player, 0);
    SetAge(Player, 0);
    SetContract(Player, 12);
    SetBRClause(Player, 0);
    SetRRClause(Player, 0);
    SetIntDuty(Player, 0);

    SetGoals(Player, 0);
    SetApps(Player, 0);
    SetFatigue(Player, 0);
    SetFitness(Player, 30);
    SetCaptain(Player, 0);

    SetReserveFlag(Player, 0);

    SetDisPoints(Player, 0);
    SetSuspended(Player, 0);
    SetIntCaps(Player, 0);
    SetIntGoals(Player, 0);

    SetClub(Player, Club);
    SetPerformance(Player, 0);
    SetTxList(Player, 0);
    SetTxReq(Player, 0);
    SetLoanList(Player, 0);
    SetMorale(Player, 60);
    SetWage(Player, 2);
    SetShirt(Player, 0);
    SetGamesWithoutCard(Player, 0);
    SetExperience(Player, 0);
    SetupPhysicalStats(Player, rand() % 50);
    SetAbilityStats(Player, GetRandomAbilityStats(Player, rand() % 100));
    SetAbilityCurve(Player, curve);
    SetInitial(Player, InitialTable[rand() % 30] - 64);
    SetReputation(Player, 0);
    SetTraining(Player, 0);
    SetOnLoan(Player, 0);
    SetInjuryFlag(Player, 0);
    SetPManager(Player, 0);
    SetManager(Player, 0);
    SetCaretaker(Player, 0);
    SetSaleStatus(Player, 1);

    SetManagersPrice(Player, -1);

    if (GetInjuryFlag(Player)) {
        if (GetInjuryType(Player) == 0) {
            SetInjuryTime(Player, 0);
            SetInjuryType(Player, 0);
            SetInjuryFlag(Player, 0);
        }
    }

    SetMessage(Club, -1, Player, ManagerNo, -1, PMW_GetPositionType(Player) + 300, -1, -1, GetAge(Player) + 16, -1);
    DoWaynesMessageBox(Make_Msg(96), 0, 2, Club, -1);
}

/*
================
DiscColour

How well a player did in the last match, from 0 to 9, as the colour of a disc: Mode 0 for his defending, 1 for his work and keeping the ball, 2 for
his passes, 3 for goals from free kicks, corners and penalties, 4 for his attacking and 5 for his overall performance. Modes outside 0 to 5 leave
the score unset.
================
*/
short DiscColour(short Player, short Team, short Mode)
{
    short points;
    TeamReturnT *Teams;
    PlayerRetInfoT *Plr;

    Teams = GetExitInfo()->TeamReturn;
    Teams += Team;
    Plr = &Teams->PlayerRetInfo[Player];

    switch (Mode) {
    case 0:
        points = 0;
        points += Plr->MatchRecord.ChallengesMade + Plr->MatchRecord.TacklesWon + Plr->MatchRecord.DefensiveHeadersWon +
                Plr->MatchRecord.Clearances + Plr->MatchRecord.Interceptions;
        points -= (Plr->MatchRecord.ChallengesMade - Plr->MatchRecord.TacklesWon) * 4;
        points += Plr->MatchRecord.TacklesWon * 15;
        points += Plr->MatchRecord.DefensiveHeadersWon * 8;
        points += Plr->MatchRecord.Clearances * 6;
        points += Plr->MatchRecord.Interceptions * 8;
        points -= (Plr->MatchRecord.GeneralFouls + Plr->MatchRecord.MinorFouls + Plr->MatchRecord.DirtyFouls +
                Plr->MatchRecord.CynicalFouls) * 4;
        break;

    case 1:
        points = 0;
        points += Plr->MatchRecord.WorkRate / 2;
        points += Plr->MatchRecord.Involvement / 2;
        points += Plr->MatchRecord.GroundCovered / 2;
        points += Plr->MatchRecord.Assists * 10;
        points -= Plr->MatchRecord.GotTackled * 5;
        points -= Plr->MatchRecord.LostPossession * 5;
        break;

    case 2:
        points = 0;
        points += Plr->MatchRecord.CompletedPasses + Plr->MatchRecord.PoorPasses + Plr->MatchRecord.PassesToSpace +
                Plr->MatchRecord.PassesToSpaceComplete + Plr->MatchRecord.PoorCrosses + Plr->MatchRecord.UsefulCrosses;
        points -= (Plr->MatchRecord.PoorPasses - Plr->MatchRecord.PoorCrosses) * 4;
        points += Plr->MatchRecord.CompletedPasses * 10;
        points += Plr->MatchRecord.PassesToSpaceComplete * 10;
        points += Plr->MatchRecord.UsefulCrosses * 10;
        break;

    case 3:
        points = 0;
        points += Plr->MatchRecord.PensScored * 33;
        points += Plr->MatchRecord.FKScored * 33;
        points += Plr->MatchRecord.CornerScored * 33;
        break;

    case 4:
        points = 0;
        points += Plr->MatchRecord.ShotsOnTarget + Plr->MatchRecord.AttackingHeadersWon +
                Plr->MatchRecord.RunsMade + Plr->MatchRecord.Goals;
        points -= Plr->MatchRecord.ShotsOffTarget * 5;
        points -= Plr->MatchRecord.Offsides * 5;
        points += Plr->MatchRecord.Goals * 20;
        points += Plr->MatchRecord.ShotsOnTarget * 10;
        points += Plr->MatchRecord.AttackingHeadersWon * 10;
        points -= (Plr->MatchRecord.ShotsOffTarget + Plr->MatchRecord.Offsides) * 4;
        break;

    case 5:
        points = Plr->MatchRecord.Performance;
        points -= 40;
        if (points < 0) {
            points = 0;
        }
        points = points * 100 / 60;
        break;
    }

    if (points > 99) {
        points = 99;
    }
    if (points < 0) {
        points = 0;
    }
    return points / 10;
}
