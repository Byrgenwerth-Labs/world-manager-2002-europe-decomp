// ball_deflection (ko/ko4_ball.c, 2560 bytes): 93 of 640 instructions differ, most by the register alone
//
// OPEN: every statement and every line agree with the original's, and up to line 1258 so do the instructions. From there on the addresses of the
// global variables have other registers, and the original's 'lui v0, sprite' of line 1319 stands in front of a jump instead of behind it (one
// instruction more). The lines 1279 to 1285, 1290 to 1294 and 1313 have no code; if statements stood there, nothing shows which. Tried, 36 forms:
// the box around the ball as xball - (xpos - 9) and xball - xpos + 9 (101 and 103), the conditions of lines 1256, 1258, 1266 and 1286 in another
// order, FallDirection() with the arms exchanged or as one expression, xvball = yvball = 0 (91), the other orders of the three speeds, one
// condition for keeper and player, one local more or less for the table of deflections, and statements without effect in the gaps.
/*
================
ball_deflection

Checks every outfield player near the ball each frame for deflections, rebounds, ball control, panic clearances and offside
updates. Also counts down the assist, kick and deflection timers.
================
*/
void ball_deflection(void)
{
    short tempx;
    short tempy;
    short count;
    short dir;
    static short ball_deflected = 0;
    static short flicker = 0;
    short found;

    found = 0;

    if (assisted_timer != 0) {
        assisted_timer--;
        if (assisted_timer == 0) {
            player_that_assisted = -1;
        }
    }

    if (ball_kicked > 0) {
        ball_kicked--;
    }

    if (ball_deflected > 0) {
        ball_deflected--;
    }

    for (count = 0; count < 32; count++) {
        sprite[count].poss = 0;

        if (sprite[count].disabled != 0) {
            continue;
        }

        if (sprite[count].kicked > 0) {
            sprite[count].kicked--;
            continue;
        }

        sprite[count].kicked = 0;

        if (sprite[count].ktimer > 0) {
            sprite[count].ktimer--;
        } else {
            sprite[count].ktimer = 0;
        }

        if (found != 0) {
            continue;
        }

        if (ball_deflected > 0) {
            continue;
        }

        if (sprite[count].action >= ACTION_KEEPER_SAVE_RECOVERY) {
            continue;
        }

        if (zball > 140) {
            continue;
        }

        if (sprite[count].xpos < xball - 9 || sprite[count].xpos > xball + 9 ||
                sprite[count].ypos < yball - 9 || sprite[count].ypos > yball + 9) {
            continue;
        }

        tempx = xball + 9 - sprite[count].xpos;
        tempy = yball + 9 - sprite[count].ypos;

        tempx /= 2;
        tempy /= 2;

        if (tempx < 0 || tempx > 10) {
            tempx = 0;
        }
        if (tempy < 0 || tempy > 10) {
            tempy = 0;
        }

        if (sprite[count].action == ACTION_PLAYER_DEFENSIVE_HEADING ||
                sprite[count].action == ACTION_PLAYER_POWER_HEADING ||
                sprite[count].action == ACTION_PLAYER_DOWNWARD_HEADING ||
                sprite[count].action == ACTION_PLAYER_BACK_HEADING ||
                sprite[count].action == ACTION_PLAYER_DIRECTIONAL_HEADING ||
                sprite[count].action == ACTION_PLAYER_CUSHION_HEADING ||
                sprite[count].action == ACTION_PLAYER_LAYOFF ||
                sprite[count].action == ACTION_PLAYER_DIVE_HEADING ||
                sprite[count].action == ACTION_PLAYER_VOLLEYING ||
                sprite[count].action == ACTION_PLAYER_RUN_VOLLEY ||
                sprite[count].action == ACTION_PLAYER_SPRINT_VOLLEY ||
                sprite[count].action == ACTION_PLAYER_OVERHEAD_KICKING) {
            continue;
        }

        if (ball_dir != 256 && player_with_ball != count) {
            if (ball_speed < 12 && ball_speed != 0 && zball <= 110 &&
                    (sprite[count].action == ACTION_PLAYER_LAYOFF ||
                        sprite[count].action == ACTION_PLAYER_CHESTING)) {
                zvball = -5 * 65536;
                xvball >>= 2;
                yvball >>= 2;
            } else if ((ball_speed > 10 || zball > 110) && count != player_passed_to) {
                dir = ball_deflection_table[tempy][tempx];
                xvball = (xvball * deflection_x_result[dir]) / 150;
                yvball = (yvball * deflection_y_result[dir]) / 150;
                ball_deflected = 4;
                player_last_touch = count;

                if (ball_speed > 11 && zball >= 110 && sprite[count].action < ACTION_PLAYER_DOUBLE_DRIBBLE) {
                    if (FallDirection(sprite[count].dir, ball_dir) == ACTION_PLAYER_FALLEN_FORWARDS) {
                        sprite[count].action = ACTION_PLAYER_FALLEN_BACKWARDS;
                    } else {
                        sprite[count].action = ACTION_PLAYER_FALLEN_FORWARDS;
                    }
                }
            } else if (ball_deflected == 0 && ball_speed < 10 && zball < 140 && zball >= 70) {
                player_last_touch = count;

                AngleToCoords(sprite[count].dir, 3 * 65536, 256);
                tempx = sprite[count].xpos + MoveX;
                tempy = sprite[count].ypos - MoveY;

                dir = FindDirection256(sprite[35].xpos, sprite[35].ypos, tempx, tempy);

                AngleToCoords(dir, 3 * 65536, 256);

                xvball = MoveX;
                yvball = -MoveY;
                zvball = -65536;
            } else if (zball <= 30 && ball_speed <= 10) {
                xvball = 0;
                yvball = 0;
                ball_kicked = 0;
            }
        }

        if (sprite[count].action == ACTION_PLAYER_HOOKED_BALL ||
                sprite[count].action == ACTION_PLAYER_FALLEN_FORWARDS ||
                sprite[count].action == ACTION_PLAYER_OVERHEAD_KICKING ||
                sprite[count].action == ACTION_PLAYER_SLIDE_TACKLE ||
                sprite[count].action == ACTION_PLAYER_SLIDE_SHOT ||
                sprite[count].action == ACTION_PLAYER_TAKES_DIVE ||
                sprite[count].action == ACTION_PLAYER_FALLEN_BACKWARDS ||
                sprite[count].action == ACTION_PLAYER_HOOK_TACKLE_2 ||
                sprite[count].action == ACTION_PLAYER_HOOKED_BALL ||
                sprite[count].action == ACTION_PLAYER_DIRTY_TACKLE ||
                sprite[count].action == ACTION_PLAYER_WAITING_FOR_TOUCH ||
                sprite[count].action == ACTION_PLAYER_DIVE_HEADING) {
            continue;
        }

        if (ball_with_keeper != 0 && ball_with_keeper != count + 1) {
            continue;
        }
        if (ball_with_player != 0 && ball_with_player != count + 1) {
            continue;
        }

        if (zball <= 70) {
            if (sprite[player_last_touch].poss != 0) {
                continue;
            }

            if ((player_last_touch != count && sprite[count].action < ACTION_PLAYER_CROSSED_LEFT) ||
                    (sprite[count].Control > rand() % 100 &&
                        (sprite[count].action == ACTION_PLAYER_RUNNING_TO_BALL ||
                            sprite[count].action == ACTION_PLAYER_DRIBBLED ||
                            sprite[count].action == ACTION_PLAYER_DOUBLE_DRIBBLE))) {
                NewAction(count, ACTION_PLAYER_RUNNING_TO_BALL);
                ClrRunIntelligence(count / 16, count);

                if (sprite[count].Right == 3) {
                    sprite[count].frame = 27;
                } else if (sprite[count].Left == 3) {
                    sprite[count].frame = 11;
                } else {
                    sprite[count].frame = 27;
                }

                if (zball <= 70) {
                    if (SafeToStop(count) && gamegoals[count / 16] > gamegoals[(count / 16) ^ 1] &&
                            rand() % 200 < sprite[count].Composure) {
                        zero_the_ball();
                        NewAction(count, ACTION_PLAYER_FOOT_ON_BALL);
                        sprite[count].inertia = 0;
                    }
                }
            }

            sprite[count].poss = 1;
            zvball = 0;
            if (sprite[count].action == ACTION_PLAYER_DRIBBLED ||
                    sprite[count].action == ACTION_PLAYER_DOUBLE_DRIBBLE) {
                NewAction(count, ACTION_PLAYER_RUNNING_TO_BALL);
                ClrRunIntelligence(count / 16, count);
            }
        }

        if (game_status > STATUS_GAME_IN_PROGRESS) {
            continue;
        }

        NewTouch(count);
        found++;
        if (sprite[count].action < ACTION_PLAYER_CROSSED_LEFT && zball < 70) {
            zero_the_ball();
            if (CheckForKeyClearance(count) == 1) {
                if (GetRandOf(sprite[count].Composure, 100) < sprite[count].Composure) {
                    dir = FindDirection256(sprite[count].xpos, sprite[count].ypos, CENTRELINE_X, CENTRELINE_Y);
                } else {
                    dir = sprite[count].dir;
                }
                SetUpPanic(count, dir);
            }
        }

        if ((sprite[count].action == ACTION_PLAYER_KICKED ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_SHOT ||
                sprite[count].action == ACTION_PLAYER_RUNNING_SHOT ||
                sprite[count].action == ACTION_PLAYER_RUN_KICK_RIGHT ||
                sprite[count].action == ACTION_PLAYER_RUN_KICK_LEFT ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_KICK_RIGHT ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_KICK_LEFT ||
                sprite[count].action == ACTION_PLAYER_RUN_PASS_RIGHT ||
                sprite[count].action == ACTION_PLAYER_RUN_PASS_LEFT ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_PASS_RIGHT ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_PASS_LEFT ||
                sprite[count].action == ACTION_PLAYER_PASS_RIGHT ||
                sprite[count].action == ACTION_PLAYER_PASS_LEFT ||
                sprite[count].action == ACTION_PLAYER_PASSED ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_PASS ||
                sprite[count].action == ACTION_PLAYER_RUNNING_PASS ||
                sprite[count].action == ACTION_PLAYER_CROSSED_LEFT ||
                sprite[count].action == ACTION_PLAYER_CROSSED_RIGHT ||
                sprite[count].action == ACTION_PLAYER_DRIBBLED ||
                sprite[count].action == ACTION_PLAYER_DOUBLE_DRIBBLE ||
                sprite[count].action == ACTION_PLAYER_DRIBBLE_BACKHEEL ||
                sprite[count].action == ACTION_PLAYER_RUN_BACKHEEL ||
                sprite[count].action == ACTION_PLAYER_SKIPPING ||
                sprite[count].action == ACTION_PLAYER_BACKHEELED) &&
                ball_with_keeper == 0 && ball_with_player == 0) {
            AngleToCoords(sprite[count].dir, 4, 256);
            xball = sprite[count].xpos + MoveX;
            yball = sprite[count].ypos - MoveY;
        }

        if (count >= 16) {
            team = 1;
            check_offside_flags(count);
            set_offside_flags(count);
            possession = 1;
            last_team[1] = count;
        } else {
            team = 0;
            check_offside_flags(count);
            set_offside_flags(count);
            possession = 0;
            last_team[0] = count;
        }
    }
}
