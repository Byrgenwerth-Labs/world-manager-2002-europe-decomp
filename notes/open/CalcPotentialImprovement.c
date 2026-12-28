// CalcPotentialImprovement (pmw2/training.c, 596 bytes): 0 of 149 instructions differ, but three statements are guesses
//
// The instructions show that there was more here than is left of it: a test of most_recent with something behind it that has gone (195A54 to
// 195A64, lines 2343 to 2347), and a test at line 2389 (195AA4) of something that is always 0. The three statements marked as guesses give the same
// code, but others do, too, and the records have neither not_done nor progress. A test of memories or of a member that can't be negative or above
// its size comes to 10 to 20 differences, progress alone to 5.
/*
================
CalcPotentialImprovement

Adjusts a player's training mood from his history with the chosen option and calculates his target improvement, rate, and maximum weeks for
standard individual training
================
*/
void CalcPotentialImprovement(short plr_index, short type, short option, short *improvement, short *rate, short *max_wks)
{
    short i;
    short when = 10;
    short memories;
    short mood;
    short most_recent = -1;
    short not_done;    // our name
    short progress;    // our name

    *improvement = 0;
    *rate = 0;
    *max_wks = 0;

    if (plr_index >= 0 && plr_index < 32) {
        if (GetPlayerIdFromTrainingIndex(plr_index) >= 0) {
            if (option != PLR_NO_TRAINING) {
                mood = GetPlayerMood(plr_index);

                if (type == 0) {
                    if (option >= START_PLR_STD_OPTIONS && option < END_PLR_STD_OPTIONS) {
                        if (PlrTrngRecord[plr_index].History.Standard[option].When > 0) {
                            when = PlrTrngRecord[plr_index].History.Chrono -
                                    PlrTrngRecord[plr_index].History.Standard[option].When;
                            memories = PlrTrngRecord[plr_index].History.Standard[option].Memories =
                                    PlrTrngRecord[plr_index].Mood;    // his mood of today: what was stored is lost

                            for (i = 0; i < END_PLR_STD_OPTIONS; i++) {
                                progress = 0;    // our guess
                                if (PlrTrngRecord[plr_index].History.Standard[i].When > most_recent) {
                                    most_recent = PlrTrngRecord[plr_index].History.Standard[i].When;
                                }
                            }

                            if (most_recent < 0) {
                                not_done = TRUE;
                            } else {
                                not_done = FALSE;
                            }

                            if (!not_done) {
                                if (when > 0) {
                                    i = 0;    // our guess
                                }
                            }
                        } else {
                            not_done = TRUE;
                        }
                    } else {
                        not_done = TRUE;
                    }
                } else {
                    not_done = TRUE;
                }

                if (!not_done) {
                    if (when < 4) {
                        if (when < 2) {
                            mood -= 2;
                        } else {
                            mood -= 1;
                        }

                        if (memories < TRNG_MOOD_OK) {
                            mood--;
                        }
                    } else if (progress) {    // our guess: always 0 here
                        mood++;
                        if (memories > TRNG_MOOD_OK) {
                            mood++;
                        }
                    }

                    SetPlayerMood(plr_index, mood);
                    GetPlayerMood(plr_index);
                }

                if (type == 0) {
                    CalcImprovementLevel(plr_index, 1, 2, max_wks, improvement, rate);
                }
            }
        }
    }
}
