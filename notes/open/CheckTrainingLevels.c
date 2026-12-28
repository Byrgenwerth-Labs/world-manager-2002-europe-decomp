// CheckTrainingLevels (menus/j_mn6.c, 1188 bytes): 2 of 297 instructions differ
//
// OPEN: the `li a1,100` of line 1088 and the `move a0,v0` behind the call of line 1086 have changed places (14C21C, 14C220). Tried: the three
// statements in every order, 100 in an expression of its own or in av_fitness, level - and -= , the tests turned round, i counted down first, other
// recorded locals or one of our own for the result, an int, the limit as a conditional expression, two structs instead of one. The loop at the end is
// empty in the original as well (lines 1206 to 1256).
/*
================
CheckTrainingLevels

The advice for the week's training: up to three numbers of messages in message[], -1 where there is none. FALSE if the club has no coach. The loop at
the end, over the skills that need more training, is empty, so there is never any advice for one of them.
================
*/
static short CheckTrainingLevels(short *message)
{
    short club;
    short plrs_not_fatigued;
    short av_fitness;
    short total_fitness;
    short plr;
    PSize player_id;
    short squad_size;
    short num_plrs;
    struct {
        short option;
        short level;
    } training[7], temp;
    short problems;
    short rest_sessions;
    short i;
    short j;
    short msg;
    short got_staff = TRUE;

    club = ViewSquad;

    for (i = 0; i < 3; i++) {
        message[i] = -1;
    }

    if (GetNumClubCoaches(0) > 0) {
        i = GetNumSessionsTrained(TEAM_SKILLS_TRAINING);
        training[0].option = TEAM_SKILLS_TRAINING;
        training[0].level = 100;

        if (i > 6) {
            training[0].level -= (i - 6) * 25;
            if (training[0].level < 0) {
                training[0].level = 0;
            }
        }

        plrs_not_fatigued = 0;
        av_fitness = 100;
        total_fitness = 0;
        squad_size = 0;
        num_plrs = 0;
        training[1].option = TEAM_NO_TRAINING;
        training[1].level = 100;
        training[2].option = TEAM_FITNESS_TRAINING;
        training[2].level = 100;

        for (plr = 0; plr < 32; plr++) {
            if ((player_id = GetPlayerIdFromTrainingIndex(plr)) >= 0) {
                if (GetStatusForTeamTrng(plr, 0) == 0) {
                    if (PMW_GetFatigue(player_id) < 25) {
                        plrs_not_fatigued++;
                    }
                    total_fitness += PMW_GetFitness(player_id);
                    num_plrs++;
                }
                squad_size++;
            }
        }

        if (plrs_not_fatigued <= 16) {
            training[1].level -= (squad_size - plrs_not_fatigued) * 10;
            if (training[1].level < 0) {
                training[1].level = 0;
            }
        }

        if (num_plrs > 0) {
            av_fitness = total_fitness / num_plrs;
        }
        if (av_fitness < 90) {
            training[2].level -= (90 - av_fitness) * 10;
            if (training[2].level < 0) {
                training[2].level = 0;
            }
        }

        training[3].option = TEAM_TACTICS_TRAINING;    // BUG: training[3].level is never set

        training[4].option = TEAM_FREEKICK_TRAINING;
        training[4].level = GetFreeKickSkills(club) * 100 / 60;
        training[5].option = TEAM_CORNER_TRAINING;
        training[5].level = GetCornerSkills(club) * 100 / 60;
        training[6].option = TEAM_FIVE_A_SIDE_TRAINING;
        training[6].level = GetTeamWork(club) * 100 / 60;

        for (i = 0; i < 6; i++) {
            for (j = i + 1; j < 7; j++) {
                if (training[i].level > training[j].level) {
                    temp = training[i];
                    training[i] = training[j];
                    training[j] = temp;
                }
            }
        }

        for (i = 0, problems = 0; i < 7; i++) {
            if (training[i].level < 40) {
                problems++;
            }
        }

        rest_sessions = GetNumSessionsPlanned(TEAM_NO_TRAINING);

        msg = 0;
        if (problems >= 4) {
            if (rest_sessions >= 7) {
                message[msg] = 216;
                msg++;
            }
        }

        if (problems == 0) {
            if (rest_sessions >= 7) {
                message[msg] = 216;
            } else {
                message[msg] = 213;
            }
            msg++;
        }

        for (i = 0; i < problems && msg < 3; msg++, i++) {
        }
    } else {
        got_staff = FALSE;
    }

    return got_staff;
}
