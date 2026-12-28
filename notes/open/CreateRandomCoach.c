// CreateRandomCoach (pmw2/training.c, 1632 bytes): 16 of 408 instructions differ
//
// The loop over the nation's three languages (line 3707) has lost its contents, about ten lines: they must have set num_lingos, because the
// original doesn't know that it is still 0 in the next loop (1965A8, 1965C0), which this compiler works out before the loops. Storing a language
// that is always 0 or -1 and counting it doesn't bring that back: such a test disappears too early.
/*
================
CreateRandomCoach

Generates a new available coach or specialist with random name, age, nationality, grade, languages, skills, contract demands, mood, and
popularity. If grade is outside 1 to 10 a random grade in that range is picked; does nothing when no available coach ID is free.
================
*/
void CreateRandomCoach(CoachInfoT *coach, short coach_type, short grade)
{
    char *initials = "ABCDEFGHIJKLMNOPRSTVW";
    short num_skills = 1;
    short greed;
    short type;
    short found;
    short lingo;
    short num_lingos;
    short i;
    short j;
    short base;
    short skills[8] = {
        COACH_PHYSICAL, COACH_DEADBALL, COACH_KEEPING, COACH_HEADING,
        COACH_PASSING, COACH_SHOOTING, COACH_TACKLING, COACH_BALL_SKILLS
    };
    PSize coach_id;    // our name
    PSize player;    // our name

    if ((coach_id = GetNewAvailableCoachId()) > 0) {
        coach->CoachId = coach_id;
        coach->Initial = initials[rand() % 21];
        base = PMW_GetNationBase();
        coach->Nationality = GetRandomCoachNationality(base, 85);
        player = FindRandomPlayerByNation(coach->Nationality);
        coach->Surname = (short) PlayerPermanent[player].Surname;    // BUG: the address of the name, not its number in SurnameLookUp[]
        coach->Born = PMW_GetYear() - 36 - rand() % 20;
        coach->Status = COACH_AVAILABLE;
        coach->Improvement = 0;
        coach->AwaitingReview = 0;

        if (grade < 1 || grade > 10) {
            coach->Grade = rand() % 10 + 1;
        } else {
            coach->Grade = grade;
        }

        for (i = 0; i < 5; i++) {
            coach->Languages[i] = -1;
        }

        for (i = 0, num_lingos = 0; i < 3; i++) {
            if (!DoesCoachSpeakaDaSameLingo(coach, base)) {
                if (rand() % 3 == 0) {
                    for (i = 0; i < 3; i++) {    // a loop over the nation's languages; its contents are missing
                    }
                }
            }
        }

        for (i = 0; i < 2; i++) {
            if (num_lingos >= 4) {
                break;
            }

            if (rand() % 5 == 0) {
                lingo = GetRandomCommonLanguage();

                for (j = 0, found = FALSE; j < num_lingos; j++) {
                    if (coach->Languages[j] == lingo) {
                        found = TRUE;
                        break;
                    }
                }

                if (!found) {
                    coach->Languages[num_lingos] = lingo;
                    num_lingos++;
                }
            }
        }

        coach->Wages = 0;
        coach->Contract = 0;
        coach->ContractDemands = rand() % 2 + 2;
        coach->Loyalty = rand() % 100 + 1;
        coach->Workload = 50;
        coach->Efficiency = 100;
        coach->Days.Available = (rand() % 3 + 1) * 7;
        coach->Skill[1] = COACH_NO_SKILL;

        switch (coach_type) {
        case RANDOM_COACH:
            type = rand() % 17;
            break;

        case PHYSIOTHERAPY:
            type = 0;
            break;

        case DIET_AND_FITNESS:
            type = 1;
            break;

        default:
            type = 3;
            break;
        }

        if (type == 0) {
            coach->Skill[0] = PHYSIOTHERAPY;
        } else if (type == 1) {
            coach->Skill[0] = DIET_AND_FITNESS;
        } else {
            coach->Skill[0] = skills[rand() % 8];

            if (rand() % 4 == 0) {
                coach->Skill[1] = skills[rand() % 8];

                if (coach->Skill[1] == coach->Skill[0]) {
                    coach->Skill[1] = COACH_NO_SKILL;
                } else if (coach->Skill[0] == COACH_KEEPING) {
                    switch (coach->Skill[1]) {
                    case COACH_HEADING:
                    case COACH_SHOOTING:
                    case COACH_TACKLING:
                    case COACH_BALL_SKILLS:
                        coach->Skill[1] = COACH_NO_SKILL;
                        break;

                    default:
                        num_skills = 2;
                        break;
                    }
                } else {
                    num_skills = 2;
                }
            }
        }

        if (num_skills >= 2) {
            greed = 100 + (100 - coach->Loyalty) / 4;
            coach->ContractDemands--;
        } else {
            greed = 100 + (100 - coach->Loyalty) / 10;
        }

        coach->WageDemands = (coach->WageDemands * greed) / 100;
        coach->Gender = 0;
        coach->Popularity = 75;

        if (coach->Skill[0] == PHYSIOTHERAPY || coach->Skill[0] == DIET_AND_FITNESS) {
            coach->Mood = 100;

            if (rand() % 5 == 0) {
                coach->Gender = 1;
                coach->Popularity += 10;
            }
        } else {
            coach->Mood = 75;
        }
    }
}
