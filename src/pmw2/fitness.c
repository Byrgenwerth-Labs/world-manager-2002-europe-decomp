// fitness.c -- injuries, illnesses and diets of the players in training

#include "common.h"

static void StartDiet(PSize player_id, short dietician_effect);
static void EatAllThePies(PSize player_id, short dietician_effect);
static void DoDiet(PSize player_id, CoachInfoT *dietician);
static short GetInjurySetbackWeeks(short inj_type);
static short GetRecommendedFitnessTrng(PSize player_id);

/*
================
InitInjury

Starts a player's injury record with the daily recovery rate for his time out and marks him injured for training. `inj_type` isn't used.
================
*/
void InitInjury(PSize player_id, short inj_wks, short inj_type)
{
    short inj_days;
    short plr_index;    // our name
    short recovery_rate;    // our name
    short status;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        inj_days = inj_wks * 7;
        if (inj_days <= 0) {
            inj_days = 1;
        }
        recovery_rate = (4000 / inj_days) * 80 / 100;
        SetInjuryRecoveryRate(player_id, recovery_rate);
        SetInjuryProgress(player_id, 0);
        SetInjuryStatus(player_id, INJ_RECOVERING);
        SetInjurySetback(player_id, 0);
        status = GetStatusForTeamTrng(plr_index, 0);
        SetStatusForTeamTrng(plr_index, 0, status | 2);
        status = GetStatusForPlrTrng(plr_index, 0);
        SetStatusForPlrTrng(plr_index, 0, status | 2);
    }
}

/*
================
AssessClubInjuries

Moves each injured player in the training squad a day closer to fitness, with the physio's help or a chance of a setback. Contagious illnesses can
spread, injured players at rest may lose fitness, and a message tells when somebody is ready to train again.
================
*/
void AssessClubInjuries(void)
{
    PSize player_id;
    short grade = 1;
    short recovery_rate;
    CoachInfoT *physio;
    short improvement;
    short inj_wks;
    short inj_days;
    short inj_type;
    short progress;
    short inj_status;
    short resilience;
    short setback;
    short new_setback = 0;    // BUG: never reset to 0 between players
    short physio_report_flag;
    short club;
    short plr;
    PSize patient;
    short remaining;    // our name
    short physio_effect;    // our name
    short fitness;    // our name
    short status;    // our name

    club = PMW_FindHumanTeam();

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id < 0) {
            continue;
        }

        patient = PMW_GetInjuryFlag(player_id) ? player_id : -1;
        if (patient < 0 || patient >= ACTIVE_PLAYERS) {
            continue;
        }

        physio_report_flag = GetPhysioReportFlag(player_id);
        if (physio_report_flag > 0) {
            physio_report_flag--;
            SetPhysioReportFlag(player_id, physio_report_flag);
        }

        inj_status = GetInjuryStatus(player_id);
        if (inj_status >= INJ_LIGHT_TRAINING) {
            resilience = GetStat(player_id, STAT_RESILIENCE, 0);
            progress = GetInjuryProgress(player_id);
            recovery_rate = GetInjuryRecoveryRate(player_id);
            inj_wks = GetInjuryTime(patient);
            inj_type = GetInjuryType(patient);

            setback = GetInjurySetback(player_id);
            if (setback > 0) {
                setback--;
                SetInjurySetback(player_id, setback);
            }

            physio = GetCoachFromStaffIndex(PHYSIOTHERAPIST);
            if (physio) {
                grade = GetCoachGrade(physio);
                GetCoachEfficiency(physio);
            }

            if (inj_status != INJ_SETBACK) {
                if (inj_type >= 8 && setback == 0) {
                    if (rand() % 1000 < grade * 10 && rand() % 200 >= resilience + 99) {
                        new_setback = GetInjurySetbackWeeks(inj_type) * 7;
                    }
                }
            }

            if (new_setback > 0) {
                inj_days = new_setback + inj_wks * 7;
                if (inj_days <= 0) {
                    inj_days = 1;
                }
                remaining = 4000 - progress;
                recovery_rate = (remaining / inj_days) * 80 / 100;
            }

            if (physio && inj_type >= 8) {
                recovery_rate = recovery_rate * 100 / 80;
                physio_effect = GetCoachEffectOnPlayer(physio, player_id) / 5 + 100;
                improvement = (long) recovery_rate * physio_effect / 100;
            } else if (inj_type >= 8) {
                recovery_rate = recovery_rate * 100 / 80;
                improvement = recovery_rate;
            } else {
                improvement = recovery_rate;
                if (SickInjuries[inj_type].Contagious) {
                    AnyDiseaseSpreading(player_id, inj_type);
                }
            }

            progress += improvement;
            SetInjuryProgress(player_id, progress);
            inj_days = 4000 - progress;
            if (recovery_rate > 1) {
                inj_days /= recovery_rate;
            }
            inj_wks = inj_days / 7;

            if (inj_status >= INJ_REST_1_WK) {
                if (rand() % 100 < 30) {
                    fitness = GetFitness(player_id);
                    if (fitness > 0) {
                        fitness--;
                        SetFitness(player_id, fitness);
                    }
                }
            }

            if (progress >= 4000) {
                SetInjuryTime(patient, 0);
                if (physio && resilience <= 30 && InjuryRequiresRehab(inj_type)) {
                    SetInjuryStatus(player_id, INJ_REHAB_RECOMMENDED);
                    SetPhysioReportFlag(player_id, 21);
                } else {
                    SetInjuryStatus(player_id, INJ_READY_TO_RESUME);
                    SetPhysioReportFlag(player_id, 7);
                }

                if (inj_type == 0) {
                    SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, -1, GetAge(player_id) + 16, -1);
                    DoWaynesMessageBox(Make_Msg(56), 0, 2, club, -1);
                } else if (inj_type < 8) {
                    SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, inj_type + 360, GetAge(player_id) + 16, -1);
                    DoWaynesMessageBox(Make_Msg(58), 0, 2, club, -1);
                } else {
                    SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, inj_type + 360, GetAge(player_id) + 16, -1);
                    DoWaynesMessageBox(Make_Msg(57), 0, 2, club, -1);
                }

                SetInjuryType(patient, 0);
                inj_wks = 0;
                status = GetStatusForTeamTrng(plr, 0);
                SetStatusForTeamTrng(plr, 0, status ^ 2);
                status = GetStatusForPlrTrng(plr, 0);
                SetStatusForPlrTrng(plr, 0, status ^ 2);
            } else {
                if (new_setback > 0) {
                    SetInjurySetback(player_id, new_setback);
                    SetInjuryStatus(player_id, INJ_SETBACK);
                    setback = new_setback;
                    SetPhysioReportFlag(player_id, 7);
                }

                if (progress >= 2800) {
                    if (setback == 0) {
                        if (inj_wks >= 4) {
                            SetInjuryStatus(player_id, INJ_REST_2_WKS);
                        } else if (inj_wks >= 3) {
                            SetInjuryStatus(player_id, INJ_REST_1_WK);
                        } else {
                            SetInjuryStatus(player_id, INJ_LIGHT_TRAINING);
                        }
                    }
                }
            }
            SetInjuryTime(patient, inj_wks);
        }

        inj_status = GetInjuryStatus(player_id);
        physio_report_flag = GetPhysioReportFlag(player_id);
        if (physio_report_flag == 0) {
            switch (inj_status) {
            case INJ_READY_TO_RESUME:
                SetInjuryStatus(player_id, INJ_FIT_TO_TRAIN);
                break;
            case INJ_SETBACK:
                SetInjuryStatus(player_id, INJ_RECOVERING);
                break;
            }
        }
    }
}

/*
================
AssessClubFitness

Updates each player's diet and weight each day: unfit players with poor discipline start gaining weight, lose fitness and go on a special diet, and
a finished diet recommends yoga or physical training
================
*/
void AssessClubFitness(void)
{
    PSize player_id;
    CoachInfoT *dietician;
    short dietician_effect;
    short diet_report_flag;
    short plr;
    short i;
    short pies;
    short fitness;    // our name
    short fatigue;    // our name

    dietician = GetCoachFromStaffIndex(DIETICIAN);

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id < 0) {
            continue;
        }

        diet_report_flag = GetDietReportFlag(player_id);
        if (diet_report_flag > 0) {
            diet_report_flag--;
            SetDietReportFlag(player_id, diet_report_flag);
        }

        dietician_effect = GetCoachEffectOnPlayer(dietician, player_id);

        for (i = 0, pies = 0; i < 5; i++) {
            if (rand() % 200 >= dietician_effect + 50) {
                pies++;
            }
        }

        if (!PlrTrngRecord[plr].Fitness.GettingFat) {
            fitness = PMW_GetFitness(player_id);
            fatigue = PMW_GetFatigue(player_id);
            if (fitness <= 90 && fatigue >= 10 && pies >= 3 && PMW_GetInjuryTime(player_id) == 0) {
                PlrTrngRecord[plr].Fitness.GettingFat = TRUE;
            }
        } else {
            switch (GetFitnessStatus(player_id)) {
            case FULLY_FIT:
                EatAllThePies(player_id, dietician_effect);
                break;
            case ON_SPECIAL_DIET:
                DoDiet(player_id, dietician);
                break;
            }
        }

        diet_report_flag = GetDietReportFlag(player_id);
        if (diet_report_flag == 0) {
            switch (GetFitnessStatus(player_id)) {
            case YOGA_RECOMMENDED:
            case YOGA_CLASS:    // BUG: Status has three bits; PHYSICAL_RECOMMENDED was meant
                SetFitnessStatus(player_id, FULLY_FIT);
                break;
            }
        }
    }
}

/*
================
AssessClubHealth

Gives fit players in the training squad a daily chance of falling ill, depending on the dietician and the player's resilience, as long as the squad
has more than 16 players
================
*/
void AssessClubHealth(void)
{
    PSize player_id;
    CoachInfoT *dietician;
    short plr;
    short disease;
    short injury;
    short time;
    short chance;
    short club;    // our name
    short squad_size;    // our name
    short dietician_effect;    // our name

    dietician = GetCoachFromStaffIndex(DIETICIAN);
    club = PMW_FindHumanTeam();
    squad_size = PMW_GetSquadSize(club);

    for (plr = 0; plr < 32; plr++) {
        player_id = GetPlayerIdFromTrainingIndex(plr);
        if (player_id < 0) {
            continue;
        }

        if (PMW_GetInjuryFlag(player_id)) {
            injury = PMW_InjuryType(player_id);
        } else {
            injury = 0;
        }

        if (injury == 0 && GetPhysioReportFlag(player_id) == 0 && GetDietReportFlag(player_id) == 0) {
            dietician_effect = GetCoachEffectOnPlayer(dietician, player_id);
            if (rand() % 100 >= dietician_effect) {
                if (rand() % (GetStat(player_id, STAT_RESILIENCE, 0) + 1) == 0) {
                    disease = rand() % 7 + 1;
                    chance = SickInjuries[disease].Chance;
                    time = SickInjuries[disease].InjuryTime * 2;
                    time = time / 2 + rand() % time;
                    if (chance >= 4) {
                        chance /= 4;
                    }
                    if (rand() % chance == 0) {
                        if (squad_size > 16) {
                            SetInjury(player_id, time, disease, 0);
                        }
                    }
                }
            }
        }
    }
}

/*
================
EatAllThePies

Changes the fitness and fatigue of an overweight player and decides whether to put him on a special diet
================
*/
static void EatAllThePies(PSize player_id, short dietician_effect)
{
    short fitness;
    short pies;
    short need_a_diet = FALSE;
    short plr_index;
    short i;
    short fatigue;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index != -1) {
        fitness = PMW_GetFitness(player_id) - rand() % 5 + 3;    // BUG: without brackets, adds 3 instead of subtracting it
        PMW_SetFitness(player_id, fitness);
        fatigue = PMW_GetFatigue(player_id) + rand() % 5 + 3;
        PMW_SetFatigue(player_id, fatigue);

        if (fitness < 30) {
            need_a_diet = TRUE;
        } else if (fitness < 50) {
            for (i = 0, pies = 0; i < 5; i++) {
                if (rand() % 200 >= dietician_effect + 50) {
                    pies++;
                }
            }
            if (pies >= 3) {
                need_a_diet = TRUE;
            }
        }

        if (need_a_diet) {
            StartDiet(plr_index, dietician_effect);    // BUG: passes plr_index instead of player_id
        }
    }
}

/*
================
StartDiet

Puts a player on a special diet of at least six weeks, scaled to how unfit he is. `dietician_effect` isn't used.
================
*/
static void StartDiet(PSize player_id, short dietician_effect)
{
    short weeks;
    short plr_index;    // our name
    short rate;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index != -1) {
        weeks = PMW_GetFitness(player_id);
        weeks = (100 - weeks) * 2;
        if ((weeks = weeks * 6 / 100) < 6) {
            weeks = 6;
        }

        rate = 10000 / (weeks * 7);
        SetDietImprovementRate(player_id, rate);
        SetDietProgress(player_id, 0);
        PlrTrngRecord[plr_index].Fitness.Status = ON_SPECIAL_DIET;
        PlrTrngRecord[plr_index].Fitness.StartLevel = PMW_GetFitness(player_id);
    }
}

/*
================
SetInjuryRecoveryRate

Sets a training player's daily injury recovery rate
================
*/
void SetInjuryRecoveryRate(PSize player_id, short rate)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.RecoveryRate = rate;
    }
}

/*
================
SetInjuryProgress

Sets a training player's injury recovery progress, out of 4000
================
*/
void SetInjuryProgress(PSize player_id, short progress)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.Progress = progress;
    }
}

/*
================
SetInjuryStatus

Sets a training player's injury status (InjuryStatusT)
================
*/
void SetInjuryStatus(PSize player_id, short status)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.Status = status;
    }
}

/*
================
SetInjurySetback

Sets the remaining days of an injury setback for a training player
================
*/
void SetInjurySetback(PSize player_id, short setback)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.Setback = setback;
    }
}

/*
================
SetPhysioReportFlag

Sets how many days a training player's physio report stays active
================
*/
void SetPhysioReportFlag(PSize player_id, short counter)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Injury.ReportFlag = counter;
    }
}

/*
================
SetDietImprovementRate

Sets a training player's daily progress rate on a special diet
================
*/
void SetDietImprovementRate(PSize player_id, short rate)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Fitness.ImprovementRate = rate;
    }
}

/*
================
SetDietProgress

Sets a training player's special diet progress, out of 10000
================
*/
void SetDietProgress(PSize player_id, short progress)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Fitness.Progress = progress;
    }
}

/*
================
SetFitnessStatus

Sets a training player's fitness status (FitnessStatusT)
================
*/
void SetFitnessStatus(PSize player_id, short status)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Fitness.Status = status;
    }
}

/*
================
SetDietReportFlag

Sets how many days a training player's diet report stays active
================
*/
void SetDietReportFlag(PSize player_id, short counter)
{
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        PlrTrngRecord[plr_index].Fitness.ReportFlag = counter;
    }
}

/*
================
GetInjuryRecoveryRate

A training player's daily injury recovery rate. Left to chance if he isn't in training.
================
*/
short GetInjuryRecoveryRate(PSize player_id)
{
    short rate;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        rate = PlrTrngRecord[plr_index].Injury.RecoveryRate;
    }
    return rate;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetInjuryProgress

A training player's injury recovery progress, out of 4000. Left to chance if he isn't in training.
================
*/
short GetInjuryProgress(PSize player_id)
{
    short progress;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        progress = PlrTrngRecord[plr_index].Injury.Progress;
    }
    return progress;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetInjuryStatus

A training player's injury status (InjuryStatusT). Left to chance if he isn't in training.
================
*/
short GetInjuryStatus(PSize player_id)
{
    short status;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        status = PlrTrngRecord[plr_index].Injury.Status;
    }
    return status;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetInjurySetback

The remaining days of an injury setback for a training player. Left to chance if he isn't in training.
================
*/
short GetInjurySetback(PSize player_id)
{
    short setback;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        setback = PlrTrngRecord[plr_index].Injury.Setback;
    }
    return setback;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetPhysioReportFlag

How many days a training player's physio report stays active. Left to chance if he isn't in training.
================
*/
short GetPhysioReportFlag(PSize player_id)
{
    short flag;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        flag = PlrTrngRecord[plr_index].Injury.ReportFlag;
    }
    return flag;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetDietProgress

A training player's special diet progress, out of 10000. Left to chance if he isn't in training.
================
*/
short GetDietProgress(PSize player_id)
{
    short progress;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        progress = PlrTrngRecord[plr_index].Fitness.Progress;
    }
    return progress;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetDietImprovementRate

A training player's daily progress rate on a special diet. Left to chance if he isn't in training.
================
*/
short GetDietImprovementRate(PSize player_id)
{
    short rate;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        rate = PlrTrngRecord[plr_index].Fitness.ImprovementRate;
    }
    return rate;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetFitnessStatus

A training player's fitness status (FitnessStatusT). Left to chance if he isn't in training.
================
*/
short GetFitnessStatus(PSize player_id)
{
    short status;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        status = PlrTrngRecord[plr_index].Fitness.Status;
    }
    return status;    // BUG: uninitialised if the player isn't in training
}

/*
================
FitnessProblem

1 if a training player is gaining weight, 0 if not. Left to chance if he isn't in training.
================
*/
short FitnessProblem(PSize player_id)
{
    short problem;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        problem = PlrTrngRecord[plr_index].Fitness.GettingFat;
    }
    return problem;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetDietReportFlag

How many days a training player's diet report stays active. Left to chance if he isn't in training.
================
*/
short GetDietReportFlag(PSize player_id)
{
    short flag;
    short plr_index;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        flag = PlrTrngRecord[plr_index].Fitness.ReportFlag;
    }
    return flag;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetDietReportText

The text number for a training player's diet report, from his fitness status, weight problem, fitness and whether the club has a dietician.
Left to chance if he isn't in training.
================
*/
short GetDietReportText(PSize player_id)
{
    short plr_index;
    CoachInfoT *dietician;
    short fitness;
    short text_no;

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        dietician = GetCoachFromStaffIndex(DIETICIAN);
        fitness = PMW_GetFitness(player_id);

        switch (PlrTrngRecord[plr_index].Fitness.Status) {
        case YOGA_RECOMMENDED:
            text_no = 2515;
            break;
        case PHYSICAL_RECOMMENDED:
            text_no = 2501;
            break;
        case FULLY_FIT:
            if (PlrTrngRecord[plr_index].Fitness.GettingFat) {
                text_no = 2502;
            } else if (fitness == 100) {
                text_no = 2503;
            } else if (fitness < 70) {
                text_no = 2523;
            } else {
                text_no = 2505;
            }
            break;
        case ON_SPECIAL_DIET:
            if (dietician) {
                text_no = 2506;
            } else {
                text_no = 2507;
            }
            break;
        }
    }
    return text_no;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetApproxDietWks

Approximate weeks left on a training player's special diet, or a rough estimate from his current fitness if he isn't on one. Left to chance if he
isn't in training.
================
*/
short GetApproxDietWks(PSize player_id)
{
    short weeks;
    CoachInfoT *dietician;
    short improvement_rate;
    short progress;
    short plr_index;    // our name
    short fitness;    // our name

    plr_index = GetPlayersTrainingIndex(player_id);
    if (plr_index >= 0 && plr_index < 32) {
        if (GetFitnessStatus(player_id) == ON_SPECIAL_DIET) {
            progress = GetDietProgress(player_id);
            improvement_rate = GetDietImprovementRate(player_id) / 4;

            dietician = GetCoachFromStaffIndex(DIETICIAN);
            if (dietician) {
                improvement_rate *= 4;
                weeks = GetCoachEffectOnPlayer(dietician, player_id) / 5;    // nothing reads it. DoDiet() raises the rate by that percentage
            } else {
                improvement_rate *= 4;
            }

            if (improvement_rate <= 0) {
                improvement_rate = 1;
            }
            weeks = (10000 - progress) / improvement_rate / 7;
        } else {
            fitness = PMW_GetFitness(player_id);
            weeks = (110 - fitness) / 10;
        }
    }
    return weeks;    // BUG: uninitialised if the player isn't in training
}

/*
================
GetInjurySetbackWeeks

Extra recovery weeks added by a setback for an injury type (8 to 36), or 0 for other types
================
*/
static short GetInjurySetbackWeeks(short inj_type)
{
    short weeks;

    switch (inj_type) {
    case 8:
    case 9:
    case 10:
    case 18:
        weeks = 1;
        break;
    case 11:
    case 12:
    case 13:
    case 16:
    case 21:
    case 22:
    case 23:
    case 30:
    case 31:
    case 33:
    case 34:
    case 35:
        weeks = 2;
        break;
    case 25:
    case 32:
    case 36:
        weeks = rand() % 2 + 2;
        break;
    default:
        weeks = 0;
        break;
    }

    return weeks;
}

/*
================
IsItLegInjury

1 if an injury type is a leg injury, 0 if not
================
*/
short IsItLegInjury(short inj_type)
{
    short leg;

    switch (inj_type) {
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 25:
    case 29:
    case 32:
    case 36:
        leg = TRUE;
        break;
    default:
        leg = FALSE;
        break;
    }

    return leg;
}

/*
================
InjuryRequiresRehab

1 if an injury type calls for rehabilitation after recovery, 0 if not
================
*/
short InjuryRequiresRehab(short inj_type)
{
    short bad;

    switch (inj_type) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 25:
    case 29:
    case 31:
    case 32:
    case 36:
        bad = TRUE;
        break;
    default:
        bad = FALSE;
        break;
    }

    return bad;
}

/*
================
GetRecommendedFitnessTrng

Follow-up training for a player from the lowest of his agility, pace and power: YOGA_CLASS if agility is below 50, PLR_PHYSICAL_TRAINING if pace or
power is, -1 if all three are 50 or higher, or PLR_NO_TRAINING if the club has no dietician
================
*/
static short GetRecommendedFitnessTrng(PSize player_id)
{
    short physical_stat[3];
    short lowest;
    short low_stat = 0;
    short i;
    short training = -1;

    if (GetCoachFromStaffIndex(DIETICIAN)) {
        lowest = physical_stat[0] = GetStat(player_id, STAT_AGILITY, 0);
        physical_stat[1] = GetStat(player_id, STAT_PACE, 0);
        physical_stat[2] = GetStat(player_id, STAT_POWER, 0);

        for (i = 1; i < 3; i++) {
            if (physical_stat[i] < lowest) {
                lowest = physical_stat[i];
                low_stat = i;
            }
        }

        if (lowest < 50) {
            if (low_stat == 0) {
                training = YOGA_CLASS;
            } else {
                training = PLR_PHYSICAL_TRAINING;
            }
        }
    } else {
        training = PLR_NO_TRAINING;
    }

    return training;
}
