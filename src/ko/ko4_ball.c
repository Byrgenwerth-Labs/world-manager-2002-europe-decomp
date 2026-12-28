// ko4_ball.c -- how the ball flies, bounces and rolls, and what happens where it meets the lines, the goals, the boards and the players

#include "common.h"

post_action_func post_table[] =
        { post_angle, post_angle, post_angle_square, post_square, post_angle_square, post_angle, post_angle };
bar_action_func bar_table[] =
        { bar_underside, bar_underside, bar_lower_square, bar_square, bar_upper_square, bar_top, bar_top };
int xball_long;
int yball_long;
int zball_long;

/*
================
init_ball

Puts the ball on the centre spot, at rest
================
*/
void init_ball(void)
{
    sprite[35].xpos = CENTRELINE_X;
    sprite[35].ypos = CENTRELINE_Y;
    zero_the_ball();
    zball = 0;
}

/*
================
zero_the_ball

Stops the ball, with all its spin
================
*/
void zero_the_ball(void)
{
    xvball = 0;
    yvball = 0;
    zvball = 0;
    curl_z = 0;
    curl_x = 0;
    curl_y = 0;
}

/*
================
exec_ball

Moves the ball for one frame: how it flies, what it hits, who plays it, and where it will be soon.
The place is worked out in xball and yball and written back to sprite[35], the ball, at the end.
================
*/
void exec_ball(void)
{
    if (corner_timer > 0) {
        corner_timer--;
    }
    if (bar_timer > 0) {
        bar_timer--;
    }
    if (net_timer > 0) {
        net_timer--;
    }

    xball = sprite[35].xpos;
    yball = sprite[35].ypos;
    animate_ball();
    calc_ball_move();
    xball2 = xball;
    yball2 = yball;
    boundary_checks();
    find_ball_dir();
    ball_deflection();
    predict_ball_pos();

    if (ball_with_keeper != 0) {
        zball = 0;
    }

    sprite[35].xpos = xball;
    sprite[35].ypos = yball;
    sprite[35].xpos_long = xball_long;
    sprite[35].ypos_long = yball_long;
}

/*
================
calc_ball_move

Moves the ball by its speed, with the spin, the wind and the air, and lets it bounce on the ground. It goes from the old
place to the new one in steps of one, so that it can't jump over a goalpost or a line. xball2 and yball2 are the place on
this way; boundary_checks sets struck when the ball hits something there, and then the way ends.
================
*/
void calc_ball_move(void)
{
    int xvball_temp;
    int yvball_temp;
    int zvball_temp;
    int xball_temp;
    int yball_temp;
    int zball_temp;
    short i;
    short xdiff;
    short ydiff;
    int l_xdiff_temp;
    int l_ydiff_temp;
    int l_xdiff_count;
    int l_ydiff_count;

    l_xdiff_temp = 0;
    l_ydiff_temp = 0;

    xball_long = (xball_long & 0xFFFF) + xball * 65536;
    yball_long = (yball_long & 0xFFFF) + yball * 65536;
    zball_long = (zball_long & 0xFFFF) + zball * 65536;

    xvball_temp = xvball;
    yvball_temp = yvball;
    zvball_temp = zvball;
    xball_temp = xball_long;
    yball_temp = yball_long;
    zball_temp = zball_long;

    if ((zball == 0 && ball_kicked == 0 && curl_timer != 0) || ball_with_player != 0) {
        curl_timer = 0;
        curl_x = 0;
        curl_y = 0;
        curl_z = 0;
    }

    if (curl_timer != 0) {
        curl_timer--;
        xvball_temp += curl_x;
        yvball_temp += curl_y;
        zvball_temp += curl_z;
    }

    if (zball >= 30 && ball_with_keeper == 0 && ball_with_player == 0) {
        xvball_temp += wind_x;
        yvball_temp += wind_y;
    }

    xvball_temp = (xvball_temp * air_friction) / 1000;
    xvball = xvball_temp;
    yvball_temp = (yvball_temp * air_friction) / 1000;
    yvball = yvball_temp;

    zvball_temp -= ball_acceleration;
    zball_temp += zvball_temp;

    if (zball_temp < 0) {
        if (abs(zvball_temp / 65536) >= 6) {
            IngameSFX(9);
        } else if (abs(zvball_temp / 65536) >= 3) {
            IngameSFX(8);
        }

        if (bounce_marker != 0) {
            sprite[36].xpos = OFF_SCREEN;
            sprite[36].ypos = OFF_SCREEN;
            bounce_marker = 0;
        }

        zvball_temp = -zvball_temp;
        zball_temp += zvball_temp;

        zvball_temp = (zvball_temp * ground_elasticity_times_1000) / 1000;
        xvball_temp = (xvball_temp * ground_friction_times_1000) / 1000;
        yvball_temp = (yvball_temp * ground_friction_times_1000) / 1000;
    }

    xball_temp += xvball_temp;
    yball_temp += yvball_temp;

    if (xvball_temp > -4095 && xvball_temp < 4095) {
        xvball_temp = 0;
    }
    if (yvball_temp > -4095 && yvball_temp < 4095) {
        yvball_temp = 0;
    }

    xvball = xvball_temp;
    yvball = yvball_temp;
    zvball = zvball_temp;

    zball_long = zball_temp;
    zball = zball_temp / 65536;

    xball2 = sprite[35].xpos;
    yball2 = sprite[35].ypos;

    xdiff = (xball_temp / 65536) - sprite[35].xpos;
    ydiff = (yball_temp / 65536) - sprite[35].ypos;

    if (abs(xdiff) > abs(ydiff)) {
        if (ydiff != 0) {
            l_xdiff_temp = (abs(xdiff) << 12) / abs(ydiff);
        } else {
            l_xdiff_temp = abs(xdiff);
        }
    } else {
        if (xdiff != 0) {
            l_ydiff_temp = (abs(ydiff) << 12) / abs(xdiff);
        } else {
            l_ydiff_temp = abs(ydiff);
        }
    }

    if (l_xdiff_temp != 0 && l_xdiff_temp > l_ydiff_temp) {
        l_xdiff_count = l_xdiff_temp;
        for (i = 0; i < abs(xdiff); i++) {
            if ((i << 12) < l_xdiff_count) {
                if (xdiff > 0) {
                    xball2++;
                } else {
                    xball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    i = abs(xdiff);
                }
            } else {
                l_xdiff_count += l_xdiff_temp;
                if (xdiff > 0) {
                    xball2++;
                } else {
                    xball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    i = abs(xdiff);
                } else {
                    if (ydiff > 0) {
                        yball2++;
                    } else {
                        yball2--;
                    }
                    struck = 0;
                    boundary_checks();
                    if (struck != 0) {
                        xball_temp = xball2 * 65536;
                        yball_temp = yball2 * 65536;
                        i = abs(xdiff);
                    }
                }
            }
        }
    } else {
        l_ydiff_count = l_ydiff_temp;
        for (i = 0; i < abs(ydiff); i++) {
            if ((i << 12) < l_ydiff_count) {
                if (ydiff > 0) {
                    yball2++;
                } else {
                    yball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    i = abs(ydiff);
                }
            } else {
                l_ydiff_count += l_ydiff_temp;
                if (ydiff > 0) {
                    yball2++;
                } else {
                    yball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    i = abs(ydiff);
                } else {
                    if (xdiff > 0) {
                        xball2++;
                    } else {
                        xball2--;
                    }
                    struck = 0;
                    boundary_checks();
                    if (struck != 0) {
                        xball_temp = xball2 * 65536;
                        yball_temp = yball2 * 65536;
                        i = abs(ydiff);
                    }
                }
            }
        }
    }

    xball_long = xball_temp;
    yball_long = yball_temp;
    zball_long = zball_temp;
    xball = xball_temp / 65536;
    yball = yball_temp / 65536;
    zball = zball_temp / 65536;
}

/*
================
find_ball_dir

Works out ball_dir and ball_speed from the speed of the ball along the ground. A still ball has the direction 256, unless the
player who last touched it holds it, in which case it takes that player's direction.
================
*/
void find_ball_dir(void)
{
    if (xvball != 0 || yvball != 0) {
        ball_dir = FindDirection256(0, 0, xvball / 4096, yvball / 4096);
        ball_speed = abs(xvball) / 65536 + abs(yvball) / 65536;
    } else {
        ball_dir = 256;
        ball_speed = 0;
        if (sprite[player_last_touch].poss != 0) {
            ball_dir = sprite[player_last_touch].dir;
            if (sprite[player_last_touch].action != ACTION_PLAYER_FOOT_ON_BALL) {
                ball_speed = 5;
            }
        }
    }
}

/*
================
boundary_checks

Checks what the ball at xball2, yball2 meets: boards, corner flags, touchlines, goal lines and posts. When the ball leaves
the pitch it sets up a throw-in, a goal kick or a corner, and ends a shootout kick when it stops or rebounds.
================
*/
void boundary_checks(void)
{
    short temp;

    GetEnterInfo();

    if (xvball == 0 && yvball == 0) {
        if (player_with_ball != -1 && sprite[player_with_ball].action != ACTION_PLAYER_KICKED &&
                sprite[player_with_ball].action != ACTION_PLAYER_DRIBBLE_SHOT &&
                sprite[player_with_ball].action != ACTION_PLAYER_RUNNING_SHOT) {
            shot_frame = -1;
        } else if (player_with_ball == -1) {
            shot_frame = -1;
        }
    }

    if ((match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY && game_status != STATUS_ALL_LEAVE_PITCH &&
                (yvball > 0 || (parry_timer != 0 && yvball >= 0))) ||
            (game_status < STATUS_ACTIVATE_PENALTY && game_status != STATUS_ALL_LEAVE_PITCH && yvball >= 0 && ball_speed == 0 &&
                sprite[35].ypos > GOALLINE_TOP && match_portion == 4)) {
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        game_timer = 0;
    }

    temp = 0;
    check_for_boards();
    check_for_flags();

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (xball2 < TOUCHLINE_LEFT || xball2 > TOUCHLINE_RIGHT) {
            temp = 1;
        }
        if (yball2 < GOALLINE_TOP - 2) {
            temp = 2;
        }
        if (yball2 > GOALLINE_BOTTOM + 2) {
            temp = 3;
        }
    }

    if (temp == 0) {
        if (yball2 < GOALLINE_TOP + 2 || yball2 > GOALLINE_BOTTOM - 2) {
            post_checking();
        }
    }

    switch (temp) {
    case 1:
        if (xball2 < CENTRELINE_X) {
            throw_in_x = TOUCHLINE_LEFT;
        } else {
            throw_in_x = TOUCHLINE_RIGHT;
        }

        throw_in_y = yball2;
        if (yball2 < GOALLINE_TOP) {
            throw_in_y = GOALLINE_TOP + 1;
        }
        if (yball2 > GOALLINE_BOTTOM) {
            throw_in_y = GOALLINE_BOTTOM - 1;
        }

        ball_status = 2;
        game_status = STATUS_WAIT_FOR_THROW;
        if (sprite[35].xpos < CENTRELINE_X) {
            sprite[33].action = EXTRA_LINESMAN1_IS_FLAG_THROW;
        } else {
            sprite[34].action = EXTRA_LINESMAN2_IS_FLAG_THROW;
        }

        game_timer = 0;
        throw_in_touch = player_last_touch;
        possession = (throw_in_touch / 16) ^ 1;
        if (ball_speed < 9) {
            if (sprite[throw_in_touch].poss != 0) {
                AngleToCoords(sprite[throw_in_touch].dir, 25, 256);
                xvball = MoveX << 12;
                yvball = -MoveY << 12;
                sprite[throw_in_touch].poss = 0;
                sprite[throw_in_touch].kicked = 16;
            }
        }
        break;

    case 2:
        if (ball_status == 0 && game_status == STATUS_GAME_IN_PROGRESS && ball_with_keeper == 0) {
            if (xball2 < GOALPOST_RIGHT + 60 && xball2 > GOALPOST_LEFT - 60 && zball < 180) {
                IngameSFX(10);
                ActivateHighLight(1, 200);
            }

            if (match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY) {
                game_status = STATUS_ACTIVATE_SHOOTOUT;
                game_timer = 0;
            }

            if (zball >= 164 || xball2 < GOALPOST_LEFT - 3 || xball2 > GOALPOST_RIGHT + 3) {
                if (which_way == 0) {
                    if (player_last_touch < 16) {
                        corner_setup();
                    } else {
                        goalkick_setup();
                    }
                } else {
                    if (player_last_touch >= 16) {
                        corner_setup();
                    } else {
                        goalkick_setup();
                    }
                }
            }
        }
        post_checking();
        break;

    case 3:
        if (ball_status == 0 && game_status == STATUS_GAME_IN_PROGRESS && ball_with_keeper == 0) {
            if (xball2 < GOALPOST_RIGHT + 60 && xball2 > GOALPOST_LEFT - 60 && zball < 180) {
                ActivateHighLight(1, 200);
                IngameSFX(10);
            }

            if (match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY) {
                game_status = STATUS_ACTIVATE_SHOOTOUT;
                game_timer = 0;
            }

            if (zball >= 164 || xball2 < GOALPOST_LEFT - 3 || xball2 > GOALPOST_RIGHT + 3) {
                if (which_way != 0) {
                    if (player_last_touch < 16) {
                        corner_setup();
                    } else {
                        goalkick_setup();
                    }
                } else {
                    if (player_last_touch >= 16) {
                        corner_setup();
                    } else {
                        goalkick_setup();
                    }
                }
            }
        }
        post_checking();
        break;
    }
}

/*
================
handskick_setup

The goalkeeper has the ball and will kick it out of the hands, from where it is now
================
*/
void handskick_setup(void)
{
    goalkick_x = xball;
    goalkick_y = yball;
    game_status = STATUS_WAIT_FOR_KICK_FROM_HANDS;
    game_timer = 0;
    goalkick_touch = player_last_touch;
}

/*
================
goalkick_setup

The ball is out over the goal line: sets up a goal kick for the defending team, updates manager tactics, and gives momentum
when a shot only just missed the goal
================
*/
void goalkick_setup(void)
{
    short wide_dist;
    short hi_dist;

    GetEnterInfo();

    ball_with_keeper = 0;
    ball_status = 2;
    goalkick_x = xball2;
    goalkick_y = yball2;
    ManagerTactics();
    game_status = STATUS_WAIT_FOR_GOALKICK;
    game_timer = 0;
    goalkick_touch = player_last_touch;

    if (yball2 < CENTRELINE_Y) {
        if (which_way == 0) {
            possession = 0;
        } else {
            possession = 1;
        }
    } else {
        if (which_way != 0) {
            possession = 0;
        } else {
            possession = 1;
        }
    }

    if (player_that_shot != -1) {
        wide_dist = 0;
        hi_dist = 0;

        if (xball2 < GOALPOST_LEFT) {
            wide_dist = GOALPOST_LEFT - xball2;
        } else if (xball2 > GOALPOST_RIGHT) {
            wide_dist = xball2 - GOALPOST_RIGHT;
        } else if (zball > 160) {
            hi_dist = zball - 160;
        }

        player_that_shot = -1;
    }

    // BUG: wide_dist and hi_dist are uninitialised when player_that_shot == -1, and wide_dist stays 0 on a shot over the bar
    if (wide_dist < 10) {
        ActivateImpetus(1);
    } else if (hi_dist < 5 && hi_dist != 0) {
        ActivateImpetus(1);
    }
}

/*
================
corner_setup

The ball is out over the goal line: sets up a corner for the attacking team, updates manager tactics, and gives momentum
================
*/
void corner_setup(void)
{
    GetEnterInfo();

    ball_with_keeper = 0;
    ball_status = 2;
    corner_x = xball2;
    corner_y = yball2;
    game_status = STATUS_WAIT_FOR_CORNER;
    ManagerTactics();
    game_timer = 0;
    corner_touch = player_last_touch;

    if (yball2 < CENTRELINE_Y) {
        if (which_way == 0) {
            possession = 1;
        } else {
            possession = 0;
        }
    } else {
        if (which_way != 0) {
            possession = 1;
        } else {
            possession = 0;
        }
    }

    ActivateImpetus(2);
}

/*
================
post_checking

Keeps a ball that has scored inside the net and an out-of-play ball outside it, and checks a ball at the goal for goalpost,
crossbar and net hits. When a live ball crosses the goal line under the bar, it awards the goal and works out the shot's
distance and speed.
================
*/
void post_checking(void)
{
    short deflection;
    short dir;    // our name
    short xdiff;    // our name
    short ydiff;    // our name

    deflection = -1;

    if (ball_status == 1) {
        if (zball >= 164) {
            zball = 163;
            hit_top_net();
        }
        if (xball2 < GOALPOST_LEFT + 3) {
            struck++;
            xball2 = GOALPOST_LEFT + 3;
            side_netting();
        }
        if (xball2 > GOALPOST_RIGHT - 3) {
            struck++;
            xball2 = GOALPOST_RIGHT - 3;
            side_netting();
        }
        if (yball2 < GOALLINE_TOP - 35) {
            struck++;
            yball2 = GOALLINE_TOP - 35;
            side_netting();
        }
        if (yball2 > GOALLINE_BOTTOM + 35) {
            struck++;
            yball2 = GOALLINE_BOTTOM + 35;
            side_netting();
        }
    }

    if (ball_status == 2) {
        if (yball2 < CENTRELINE_Y) {
            if (xball2 > GOALPOST_LEFT - 3 && xball2 < CENTRELINE_X && yball2 > GOALLINE_TOP - 35 &&
                    zball < 157 && xvball > 0) {
                struck++;
                xball2 = GOALPOST_LEFT - 3;
                hit_side_net_in();
            } else if (xball2 < GOALPOST_RIGHT + 3 && xball2 > CENTRELINE_X && yball2 > GOALLINE_TOP - 35 &&
                    zball < 157 && xvball < 0) {
                struck++;
                xball2 = GOALPOST_RIGHT + 3;
                hit_side_net_in();
            }

            if (yball2 > GOALLINE_TOP - 35 && xball2 > GOALPOST_LEFT - 3 && xball2 < GOALPOST_RIGHT + 3 &&
                    zball < 157) {
                struck++;
                yball2 = GOALLINE_TOP - 35;
            } else if (yball2 > GOALLINE_TOP - 35 && xball2 > GOALPOST_LEFT - 3 && xball2 < GOALPOST_RIGHT + 3) {
                if (zball < 163) {
                    zball = 163;
                    hit_top_net_in();
                    return;
                }
            }
        } else {
            if (xball2 > GOALPOST_LEFT - 3 && xball2 < CENTRELINE_X && yball2 < GOALLINE_BOTTOM + 35 &&
                    zball < 157 && xvball > 0) {
                struck++;
                xball2 = GOALPOST_LEFT - 3;
                hit_side_net_in();
            } else if (xball2 < GOALPOST_RIGHT + 3 && xball2 > CENTRELINE_X && yball2 < GOALLINE_BOTTOM + 35 &&
                    zball < 157 && xvball < 0) {
                struck++;
                xball2 = GOALPOST_RIGHT + 3;
                hit_side_net_in();
            }

            if (yball2 < GOALLINE_BOTTOM + 35 && xball2 > GOALPOST_LEFT - 3 && xball2 < GOALPOST_RIGHT + 3 &&
                    zball < 157) {
                struck++;
                yball2 = GOALLINE_BOTTOM + 35;
            } else if (yball2 < GOALLINE_BOTTOM + 35 && xball2 > GOALPOST_LEFT - 3 && xball2 < GOALPOST_RIGHT + 3) {
                if (zball < 163) {
                    zball = 163;
                    hit_top_net_in();
                    return;
                }
            }
        }
    }

    if (zball >= 164 || xball2 < GOALPOST_LEFT - 3 || xball2 > GOALPOST_RIGHT + 3 ||
            yball2 < GOALLINE_TOP - 35 || yball2 > GOALLINE_BOTTOM + 35) {
        return;
    }
    if (xball2 < GOALPOST_LEFT + 3) {
        if (yball2 < GOALLINE_TOP - 2 || yball2 > GOALLINE_BOTTOM + 2) {
            deflection = 0;
            if (xvball > 0) {
                side_netting();
            }
        } else {
            deflection = (GOALPOST_LEFT + 3) - xball2;
            post(deflection);
        }
    } else if (xball2 > GOALPOST_RIGHT - 3) {
        if (yball2 < GOALLINE_TOP - 2 || yball2 > GOALLINE_BOTTOM + 2) {
            deflection = 0;
            if (xvball < 0) {
                side_netting();
            }
        } else {
            deflection = xball2 - (GOALPOST_RIGHT - 3);
            post(deflection);
        }
    }

    if (yball2 < GOALLINE_TOP - 2 || yball2 > GOALLINE_BOTTOM + 2) {
        if ((game_status == STATUS_GAME_IN_PROGRESS || game_status == STATUS_ACTIVATE_SHOOTOUT) &&
                ball_with_keeper == 0 && ball_status == 0 && zball < 157) {
            if (shot_frame != -1 && frame_count != shot_frame) {
                dir = FindDirection256(xball2, yball2, shot_from_x, shot_from_y);
                xdiff = xball2 - shot_from_x;
                xdiff = abs(xdiff);
                ydiff = yball2 - shot_from_y;
                ydiff = abs(ydiff);

                AngleToCoords(dir, xdiff, 256);
                strike_distance = abs(MoveX);
                AngleToCoords(dir, ydiff, 256);
                strike_distance += abs(MoveY);

                strike_distance /= YARD_SCALE;
                strike_speed = frame_count - shot_frame;
                strike_speed = ((strike_distance * 1000) / strike_speed) / 9;
            } else {
                strike_speed = -1;
                strike_distance = -1;
            }

            ActivateHighLight(0, 200);
            game_status = STATUS_WAIT_FOR_GOAL;
            ActivateImpetus(6);
            game_timer = 0;
            ball_status = 1;
            if (match_portion == 4) {
                IngameSFX(23);
                pen_gamegoals[which_way ^ 1]++;
                goal_timer = 100;
            }
        }
    }

    if (deflection >= 0) {
        return;
    }
    if (yball2 < GOALLINE_TOP - 2 || yball2 > GOALLINE_BOTTOM + 2) {
        net();
    }
    if (zball < 157) {
        return;
    }
    deflection = zball - 157;
    bar(deflection);
}

/*
================
net

Stops a rising ball at the roof of the net after a goal, bounces a falling ball off the top of the net, and rebounds a ball
off the back netting while wobbling the net
================
*/
void net(void)
{
    if (zball >= 157) {
        if (ball_status == 1) {
            if (zvball >= 0) {
                zvball = 0;
            }
        } else if (ball_status == 0) {
            if (zvball < 0) {
                zvball = abs(zvball) / 2;
            }
        }
    } else if (yball2 <= GOALLINE_TOP - 21 || yball2 >= GOALLINE_BOTTOM + 21) {
        struck++;
        TriggerGoalNets();
        if (yvball < 0) {
            yvball = -yvball;
            yvball >>= 5;
        } else {
            yvball >>= 5;
            yvball = -yvball;
        }
    }
}

/*
================
side_netting

Rebounds the ball off the side netting at a quarter of its side speed. If the ball is no longer in play and deep in the goal,
it also rebounds off the back netting and wobbles the net.
================
*/
void side_netting(void)
{
    if (xvball < 0) {
        xvball = -xvball;
        xvball >>= 2;
        struck++;
    } else {
        xvball >>= 2;
        xvball = -xvball;
        struck++;
    }

    if (ball_status != 0) {
        if (yball2 <= GOALLINE_TOP - 21 || yball2 >= GOALLINE_BOTTOM + 21) {
            struck++;
            TriggerGoalNets();
            if (yvball < 0) {
                yvball = -yvball;
                yvball >>= 2;
            } else {
                yvball >>= 2;
                yvball = -yvball;
            }
        }
    }
}

/*
================
post

Rebounds a free ball off a goalpost using post_table[deflection], triggers a highlight, sound and momentum, and starts the
cooldown timer
================
*/
void post(short deflection)
{
    if (ball_with_player == 0 && ball_with_keeper == 0 && bar_timer == 0) {
        ActivateHighLight(1, 200);
        struck++;
        post_table[deflection]();
        if (bar_timer == 0) {
            IngameSFX(6);
            bar_timer = 200;
            ActivateImpetus(5);
        }
    }
}

/*
================
bar

Rebounds a free ball off the crossbar using bar_table[deflection], triggers a highlight, sound and momentum, and starts the
cooldown timer
================
*/
void bar(short deflection)
{
    if (ball_with_player == 0 && ball_with_keeper == 0 && bar_timer == 0) {
        ActivateHighLight(1, 200);
        struck++;
        bar_table[deflection]();
        IngameSFX(6);
        bar_timer = 200;
        ActivateImpetus(5);
    }
}

/*
================
post_angle

The ball clips the edge of a goalpost: halves its speed and turns its flight by a right angle
================
*/
void post_angle(void)
{
    long temp;    // our name

    yvball /= 2;
    xvball /= 2;

    if (yball2 < CENTRELINE_Y) {
        temp = -xvball;
        xvball = yvball;
        yvball = temp;
    } else {
        temp = -yvball;
        yvball = xvball;
        xvball = temp;
    }
}

/*
================
post_angle_square

The ball hits a goalpost between the edge and the middle: halves its speed along the pitch and reverses it sideways at a
quarter of its side speed
================
*/
void post_angle_square(void)
{
    long temp;

    yvball /= 2;
    xvball /= 2;

    if (xvball < 0) {
        temp = -xvball;
        temp /= 2;
        xvball = temp;
    } else {
        xvball /= 2;
        xvball = -xvball;
    }
}

/*
================
bar_underside

The ball hits the crossbar from below and flies down, harder the faster it was
================
*/
void bar_underside(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x3C0000) {
        temp = 0x3C0000;
    }
    zvball = -(temp / 2);
    bar_top2();
}

/*
================
bar_lower_square

The ball hits the lower half of the crossbar and flies down and back
================
*/
void bar_lower_square(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x3C0000) {
        temp = 0x3C0000;
    }
    zvball = -(temp / 4);
    bar_upper2();
}

/*
================
bar_square

The ball hits the middle of the crossbar and comes straight back with half its speed
================
*/
void bar_square(void)
{
    if (yvball < 0) {
        yvball = -yvball;
        yvball /= 2;
    } else {
        yvball /= 2;
        yvball = -yvball;
    }
}

/*
================
post_square

The ball hits a goalpost in the middle and comes back along the pitch with half its speed
================
*/
void post_square(void)
{
    if (yvball < 0) {
        yvball = -yvball;
        yvball /= 2;
    } else {
        yvball /= 2;
        yvball = -yvball;
    }
}

/*
================
bar_upper_square

The ball hits the upper half of the crossbar and flies up a little and back
================
*/
void bar_upper_square(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x3C0000) {
        temp = 0x3C0000;
    }
    zvball = temp / 16;
    bar_upper2();
}

/*
================
bar_top

The ball hits the crossbar from above and jumps up
================
*/
void bar_top(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x3C0000) {
        temp = 0x3C0000;
    }
    zvball = temp / 8;
    bar_top2();
}

/*
================
bar_upper2

The crossbar takes two thirds of the speed of a ball that flies towards the goal or away from it, and sends it back into the
pitch if it is in front of the goal line
================
*/
void bar_upper2(void)
{
    if (yball2 < CENTRELINE_Y) {
        yvball /= 3;
        if (yball2 > GOALLINE_TOP) {
            yvball = -yvball;
        }
    } else {
        yvball /= 3;
        if (yball2 < GOALLINE_BOTTOM) {
            yvball = -yvball;
        }
    }
}

/*
================
bar_top2

The crossbar takes three quarters of the speed of a ball that hits its top or its underside. Chance decides whether the ball
goes on or comes back.
================
*/
void bar_top2(void)
{
    if (yball2 < CENTRELINE_Y) {
        yvball /= 4;
        if ((rand() & 1) == 0) {
            yvball = -yvball;
        }
    } else {
        yvball /= 4;
        if ((rand() & 1) == 0) {
            yvball = -yvball;
        }
    }
}

/*
================
ClrRunIntelligence

Hands ball chasing for Team over to Player, calling off teammates who are further from the ball. Starts Player running to
the ball in open play and switches Team's controlled player to Player.
================
*/
void ClrRunIntelligence(short Team, short Player)
{
    short count;

    for (count = Team * 16; count < (Team * 16) + 16; count++) {
        if (sprite[count].action == ACTION_PLAYER_RUNNING_TO_BALL && count != Player &&
                sprite[count].realdist > sprite[Player].realdist) {
            ShouldIStayOrShouldIGo(count, 1);
        }
    }

    if (sprite[Player].action < ACTION_PLAYER_ALERT_DEFEND && game_status == STATUS_GAME_IN_PROGRESS) {
        NewAction(Player, ACTION_PLAYER_RUNNING_TO_BALL);
    }

    if (controlled_player[Team] != Player && sprite[controlled_player[Team]].action < ACTION_PLAYER_DRIBBLED) {
        ShouldIStayOrShouldIGo(controlled_player[Team], 1);
        controlled_player[Team] = Player;
    }
}

/*
================
predict_ball_pos

Works out where the ball will be in a short, a middle and a longer time if it goes on like this, while it is in play
================
*/
void predict_ball_pos(void)
{
    if (game_status < STATUS_WAIT_FOR_THROW) {
        predicted_xpos_close = sprite[35].xpos + (xvball / 10000);
        predicted_xpos = sprite[35].xpos + (xvball / 3000);
        predicted_xpos_far = sprite[35].xpos + (xvball / 750);
        predicted_ypos_close = sprite[35].ypos + (yvball / 10000);
        predicted_ypos = sprite[35].ypos + (yvball / 3000);
        predicted_ypos_far = sprite[35].ypos + (yvball / 750);
    }
}

/*
================
CentreBall

Stops the ball and places it in front of the player, sliding it smoothly when the player has a foot on the ball or is
turning on it
================
*/
void CentreBall(short player)
{
    zero_the_ball();

    if (sprite[player].action == ACTION_PLAYER_FOOT_ON_BALL ||
            sprite[player].action == ACTION_PLAYER_BALL_STOP_TURN_LEFT ||
            sprite[player].action == ACTION_PLAYER_BALL_STOP_TURN_RIGHT) {
        sprite[player].inertia = 0;
        AngleToCoords((sprite[player].dir - 10) & 0xFF, 8, 256);
        SlideToPoint(35, sprite[player].xpos + MoveX, sprite[player].ypos - MoveY);
    } else {
        AngleToCoords(sprite[player].dir, 4, 256);
        sprite[35].xpos = sprite[player].xpos + MoveX;
        sprite[35].ypos = sprite[player].ypos - MoveY;
    }
}

/*
================
check_for_boards

Rebounds a ball that hits the advertising boards (below height 70) or the stadium walls at a sixth of its speed, kicking it
vertically and playing a sound
================
*/
void check_for_boards(void)
{
    if (yvball < 0 && ball_with_keeper == 0 && ball_with_player == 0) {
        if (yball2 == BOARD_TOP && zball < 70) {
            yvball = -(yvball / 6);
            zvball += yvball;
            IngameSFX(2);
            struck++;
        } else if (yball2 == STADIUM_TOP) {
            yvball = -(yvball / 6);
            zvball += yvball;
            IngameSFX(2);
            struck++;
        }
    } else {
        if (yball2 == BOARD_BOTTOM && zball < 70) {
            yvball = -(yvball / 6);
            zvball += yvball;
            IngameSFX(2);
            struck++;
        } else if (yball2 == STADIUM_BOTTOM) {
            yvball = -(yvball / 6);
            zvball += yvball;
            IngameSFX(2);
            struck++;
        }
    }

    if (xvball < 0 && ball_with_keeper == 0 && ball_with_player == 0) {
        if (xball2 == BOARD_LEFT && zball < 70) {
            xvball = -(xvball / 6);
            zvball += xvball;
            IngameSFX(2);
            struck++;
        } else if (xball2 == STADIUM_LEFT) {
            xvball = -(xvball / 6);
            zvball += xvball;
            IngameSFX(2);
            struck++;
        }
    } else {
        if (xball2 == BOARD_RIGHT && zball < 70) {
            xvball = -(xvball / 6);
            zvball += xvball;
            IngameSFX(2);
            struck++;
        } else if (xball2 == STADIUM_RIGHT) {
            xvball = -(xvball / 6);
            zvball += xvball;
            IngameSFX(2);
            struck++;
        }
    }
}

/*
================
check_for_flags

A low ball that hits one of the corner flags comes back at a sixth of its speed and plays a sound
================
*/
void check_for_flags(void)
{
    if (yvball < 0 && ball_with_keeper == 0 && ball_with_player == 0) {
        if (yball2 <= GOALLINE_TOP + 2 && yball2 >= GOALLINE_TOP - 2 && zball < 110 &&
                xball2 <= TOUCHLINE_LEFT + 2 && xball2 >= TOUCHLINE_LEFT - 2) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            IngameSFX(2);
            struck++;
        } else if (yball2 <= GOALLINE_TOP + 2 && yball2 >= GOALLINE_TOP - 2 && zball < 110 &&
                xball2 <= TOUCHLINE_RIGHT + 2 && xball2 >= TOUCHLINE_RIGHT - 2) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            IngameSFX(2);
            struck++;
        }
    } else {
        if (yball2 <= GOALLINE_BOTTOM + 2 && yball2 >= GOALLINE_BOTTOM - 2 && zball < 110 &&
                xball2 <= TOUCHLINE_LEFT + 2 && xball2 >= TOUCHLINE_LEFT - 2) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            IngameSFX(2);
            struck++;
        } else if (yball2 <= GOALLINE_BOTTOM + 2 && yball2 >= GOALLINE_BOTTOM - 2 && zball < 110 &&
                xball2 <= TOUCHLINE_RIGHT + 2 && xball2 >= TOUCHLINE_RIGHT - 2) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            IngameSFX(2);
            struck++;
        }
    }
}

/*
================
hit_back_net

Does nothing, and nobody calls it
================
*/
void hit_back_net(void)
{
}

/*
================
hit_top_net

Does nothing
================
*/
void hit_top_net(void)
{
}

/*
================
hit_top_net_in

Does nothing
================
*/
void hit_top_net_in(void)
{
}

/*
================
hit_side_net

Does nothing, and nobody calls it
================
*/
void hit_side_net(void)
{
}

/*
================
hit_side_net_in

Does nothing
================
*/
void hit_side_net_in(void)
{
}
