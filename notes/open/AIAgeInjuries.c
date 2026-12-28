// AIAgeInjuries (pmw2/fitness.c, 752 bytes): 0 of 188 instructions differ, but what four tests did can't be seen
//
// OPEN: the original works out rand() % 3 (line 699) and rand() % 40 (line 703) and uses neither, and the lines 704 to 730 have no code. Both numbers
// must have been tested with something under them that left nothing. The result of `inj_type < 8` is worked out there as well (19DE98), far in front
// of its use on line 742, so it was tested in between, and twice: with one such test 8 of 188 instructions differ in their registers, without any 91.
// What stood under the tests can't be seen, and `inj_type >= 8` in the second matches as well. The records show that it isn't right yet: they have a
// register for physio_effect ($s0), and here it has none. Tried for that: physio_effect as a counter, as a sum with either random number and as the
// result of `inj_type < 8`, and injury_length set under the tests: 2 to 196 differ.
/*
================
AIAgeInjuries

Takes the injuries of the other clubs' players away day by day, with a message when one is fit again
================
*/
void AIAgeInjuries(void)
{
    PSize player_id;
    short injury_length;
    short physio_effect;
    short human_club;
    short club;
    short inj_type;
    PSize patient;

    human_club = PMW_FindHumanTeam();

    for (player_id = 1; player_id < ACTIVE_PLAYERS; player_id++) {
        club = GetClub(player_id);
        if (club == human_club) {
            continue;
        }

        if (PMW_GetInjuryFlag(player_id)) {
            patient = player_id;
            inj_type = PMW_InjuryType(player_id);
        } else {
            patient = -1;
            inj_type = 0;
        }

        if (inj_type > 0) {
            injury_length = GetInjuryTime(player_id);
            if (injury_length > 0) {    // BUG: backwards test; takes away the injuries that still have time to run
                SetInjuryType(player_id, 0);
            } else {
                if (GetPhysioContract(club)) {
                    physio_effect = GetPhysio(club);
                } else {
                    physio_effect = 0;
                }
                if (GetFaithContract(club)) {
                    if (rand() % 3 == 0) {
                    }
                }
                if (inj_type < 8) {
                    if (physio_effect > 0) {
                        physio_effect = 0;
                    }
                }
                if (rand() % 40 < physio_effect) {
                }
                if (inj_type < 8) {
                    if (physio_effect > 0) {
                        physio_effect = 0;
                    }
                }

                SetInjuryTime(patient, injury_length);
                if (injury_length <= 0) {
                    if (club < MAX_TEAMS) {
                        if (inj_type == 0) {    // never reached: inj_type > 0 above
                            SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, -1, GetAge(player_id) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(56), 0, 2, club, -1);
                        } else if (inj_type < 8) {
                            SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, inj_type + 360,
                                GetAge(player_id) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(58), 0, 2, club, -1);
                        } else {
                            SetMessage(club, -1, player_id, -1, -1, -1, PMW_GetPositionType(player_id) + 300, inj_type + 360,
                                GetAge(player_id) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(57), 0, 2, club, -1);
                        }
                    }
                    SetInjuryTime(patient, 0);
                    SetInjuryType(patient, 0);
                }
            }
        }
    }
}
