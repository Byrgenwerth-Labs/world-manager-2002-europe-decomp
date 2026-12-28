// DoDiet (pmw2/fitness.c, 860 bytes): 0 of 215 instructions differ, but the content of one statement can't be seen
//
// OPEN: what stood in the place of the statement "improvement = progress / 100;". The original divides by 100 there (19DCD4, line 615) and nothing
// uses the result, so only the test of the divisor is left. What was divided can't be seen for sure: progress, improvement and progress % 100 give
// the same code, improvement_rate does not (8 of 215 instructions differ), and without the statement 5 differ.
/*
================
DoDiet

Advances a player's special diet by a day, slowed down by poor stamina, poor attitude or age, and ends it with a training recommendation once done
================
*/
static void DoDiet(PSize player_id, CoachInfoT *dietician)
{
    short stamina;
    short attitude;
    short improvement_rate;
    short progress;
    short improvement;
    short i;
    short pies;
    short age_factor;
    short dietician_effect;    // our name
    short recommended;    // our name

    if (GetPlayersTrainingIndex(player_id) != -1) {
        progress = GetDietProgress(player_id);
        improvement_rate = GetDietImprovementRate(player_id) / 4;

        if (dietician) {
            improvement_rate *= 4;
            dietician_effect = GetCoachEffectOnPlayer(dietician, player_id) / 5 + 100;
            improvement = (long) improvement_rate * dietician_effect / 100;
        } else {
            improvement = improvement_rate * 4;
        }

        stamina = GetStat(player_id, STAT_STAMINA, 0);
        attitude = GetStat(player_id, 24, 0);
        age_factor = (PMW_GetAge(player_id) - rand() % 3 >= 33) ? 10 : 0;

        for (i = 0, pies = 0; i < 5; i++) {
            if (rand() % 101 >= stamina) {
                pies++;
            }
        }
        if (pies >= 3) {
            improvement = improvement * (80 - age_factor) / 100;
        }

        for (i = 0, pies = 0; i < 5; i++) {
            if (rand() % 101 >= attitude) {
                pies++;
            }
        }
        if (pies >= 3) {
            improvement = improvement * (60 - age_factor) / 100;
        }

        progress += improvement;
        SetDietProgress(player_id, progress);

        improvement = progress / 100;

        if (progress >= 10000) {
            recommended = GetRecommendedFitnessTrng(player_id);
            switch (recommended) {
            case PLR_PHYSICAL_TRAINING:
                SetFitnessStatus(player_id, PHYSICAL_RECOMMENDED);
                break;
            case YOGA_CLASS:
                SetFitnessStatus(player_id, YOGA_RECOMMENDED);
                break;
            default:
                SetFitnessStatus(player_id, FULLY_FIT);
                break;
            }
            SetDietReportFlag(player_id, 7);
        }
    }
}
