// keepers.c -- the goalkeepers: watching the ball, diving, catching and pushing it away, goal kicks and kicks out of the hands

#include "common.h"

short Diving_Style;
short Dive_Dir;

/*
================
keeper_collecting_goalkick

Puts the ball on its place for the goal kick and lets the goalkeeper run to where his run-up begins
================
*/
void keeper_collecting_goalkick(short player)
{
    short run_up;

    if (goalkick_y < CENTRELINE_Y) {
        run_up = -64;
    } else if (goalkick_y >= CENTRELINE_Y) {
        run_up = 64;
    }

    sprite[35].xpos = goalkick_x;
    sprite[35].ypos = goalkick_y;
    zball = 0;
    zero_the_ball();

    if (AmIThere(sprite_xpos, sprite_ypos, goalkick_x, goalkick_y + run_up, 10000) == 0) {
        NewAction(player, ACTION_KEEPER_GOALKICKING);
    } else {
        RunToPoint(player, goalkick_x, goalkick_y + run_up, 0);
    }
}

/*
================
keeper_pick_up

Does nothing
================
*/
void keeper_pick_up(short player)
{
}

/*
================
keeper_drop

Does nothing
================
*/
void keeper_drop(short player)
{
}

/*
================
keeper_goalkicking

The goalkeeper stands at the ball for the goal kick and looks for a team mate to kick it to. The power rises until it is enough for the distance, and
after a while he walks back for his run-up. When his team is behind he hurries.
================
*/
void keeper_goalkicking(short player)
{
    static short target_no;
    static short in_progress;
    static short target_vel;
    short illegal;
    short attempts;
    short direction;
    short quick = 0;
    spinfo *item;

    item = &sprite[player];

    if ((GameOldGoals[team] + gamegoals[team]) - (GameOldGoals[team ^ 1] + gamegoals[team ^ 1]) < 0) {
        quick = 1;
    }

    zball = 0;
    zero_the_ball();

    possession = team;

    if (sprite[36].frame != 13) {
        curlval = 0;
        powerval = 0;
        powermax = -1;
        sprite[36].frame = 13;
        target_no = -1;
        in_progress = 0;
    }

    if (in_progress == 0) {
        attempts = rand() % 5 + 2;
        while (attempts != 0) {
            attempts--;
            target_no++;
            if (target_no >= 10) {
                target_no = 0;
            }
            if (sprite[nearest_order[team][target_no]].realdist < YARD_SCALE * 40 ||
                    sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 75 ||
                    sprite[nearest_order[team][target_no]].ypos < GOALLINE_TOP ||
                    sprite[nearest_order[team][target_no]].ypos > GOALLINE_BOTTOM ||
                    sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT - 300 ||
                    sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT + 300 ||
                    sprite[nearest_order[team][target_no]].disabled != 0 ||
                    nearest_order[team][target_no] == player) {
                illegal = 1;
            } else {
                marker_selected = nearest_order[team][target_no];
                illegal = 0;
            }
        }
        if (illegal != 0) {
            target_no = -1;
        }

        in_progress = rand() % 50 + 10;
        if (quick != 0) {
            in_progress /= 4;
            in_progress++;
        }

        if (marker_selected != -1) {
            sprite[36].xpos = sprite[marker_selected].targetx;
            marker_x = sprite[36].xpos;
            sprite[36].ypos = sprite[marker_selected].targety;
            marker_y = sprite[36].ypos;
        } else {
            sprite[36].xpos = CENTRELINE_X;
            sprite[36].ypos = CENTRELINE_Y;
        }

        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        target_vel = marker_distance / (YARD_SCALE / 2);

        predicted_xpos = CENTRELINE_X;
        predicted_ypos = CENTRELINE_Y;

        direction = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        LookInDirection(player, direction);
    } else {
        direction = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        LookInDirection(player, direction);

        predicted_xpos = CENTRELINE_X;
        predicted_ypos = CENTRELINE_Y;

        if (quick != 0) {
            powerval = target_vel;
        } else if (powerval < target_vel) {
            powerval++;
        }

        if (powerval != target_vel) {
            return;
        }

        in_progress--;
        if (in_progress > 1) {
            return;
        }

        AngleToCoords(direction, (item->Power * 1024 + 0x90000) * 6 / 5, 256);
        goalkick_xv = MoveX;
        goalkick_yv = -MoveY;

        zero_the_ball();

        if (powerval > 100) {
            powerval = 100;
        }
        NewAction(player, ACTION_GOALKICK_WALK_BACK);
        goalkick_zv = powerval * 1152 + 0x10000;

        item->kicked = 0;
        game_timer = 0;
        player_last_touch = player;
        last_team[team] = player;

        powerval = -1;
        powermax = -1;
        marker_selected = -1;
    }
}

/*
================
goalkick_walk_back

Lets the goalkeeper walk back from the ball for his run-up
================
*/
void goalkick_walk_back(short player)
{
    spinfo *item;    // our name
    short dir;    // our name
    short dist;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    zball = 0;
    zero_the_ball();

    if (sprite[36].frame != 12) {
        sprite[36].frame = 12;
        scroll_target = 35;
        ball_with_keeper = 0;
    }

    if (sprite[35].ypos < CENTRELINE_Y) {
        TurnToPoint(player, 128, 0);
    } else {
        TurnToPoint(player, 0, 0);
    }

    dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    AnimationLoop(player, 4, 1, 0);
    MovementWithDirection(player, 36, (dir + 128) & 0xFF, 1);

    dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    if (dist > 78) {
        NewAction(player, ACTION_GOALKICKING);
    }
}

/*
================
goalkicking

The goalkeeper runs up and kicks the ball from the ground
================
*/
void goalkicking(short player)
{
    spinfo *item;

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;

    TurnToPoint(player, item->bdir, 0);
    if (item->frame > 15 && item->frame < 77) {
        MovementWithDirection(player, 84, item->bdir, 1);
    }

    Animation(player, 77, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->MotionFrame > 76 && item->Struck == 0 && item->action != ACTION_KEEPER_WATCHING_GAME) {
        item->Struck = 1;
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;

        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            game_status = STATUS_GAME_IN_PROGRESS;
        }
        item->kicked = 16;
        ball_kicked = 16;

        IngameSFX(3);
        CurlIntelligence(player, -1);

        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
        PredictBounce(120);
    }
}

/*
================
keeper_watching_game

What the goalkeeper does as long as he has no other action: he turns to the ball and stays between it and his goal, comes out for a loose ball, or
begins the save that PredictFlightpath() chooses. A player who isn't his team's goalkeeper is sent back to standing.
================
*/
void keeper_watching_game(short player)
{
    short temp_x;
    short temp_y;
    short direction;
    short keeper_distance;
    short keeper_predicted_distance;
    short temp_distance;
    short temp;
    short timing;
    short angle;
    short action_pending = ACTION_KEEPER_WATCHING_GAME;
    spinfo *item;

    item = &sprite[player];
    if (player != position_swap_table[team][0]) {
        NewAction(player, ACTION_PLAYER_STANDING);
        if (sprite[position_swap_table[team][0]].action < 150) {
            NewAction(position_swap_table[team][0], ACTION_KEEPER_WATCHING_GAME);
        }
    }

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos), 0);
    direction = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    item->bdir = direction;
    item->PlayedInGoal = 1;

    item->timing++;
    timing = item->timing % ((100 - item->Keeping) / 4 + 1);

    item->bdist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

    if (team == which_way) {
        FindDistance(CENTRELINE_X, GOALLINE_TOP, sprite[35].xpos, sprite[35].ypos);
        direction = item->bdir;
        // guess: how far he has to turn to face the ball. Proven is only that the two directions are compared here, for nothing reads angle
        if (item->dir < direction) {
            angle = direction - item->dir;
        } else {
            angle = item->dir - direction;
        }
        if (angle > 128) {
            angle = 256 - angle;
        }
        keeper_predicted_distance = FindDistance(sprite_xpos, sprite_ypos, predicted_xpos, predicted_ypos);
        keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        item->realdist = keeper_distance;
        if (game_status < STATUS_ACTIVATE_THROW_IN && sprite[35].ypos > GOALLINE_TOP) {
            temp = sprite[35].ypos - GOALLINE_TOP;
            temp /= 8;
            temp_y = temp + GOALLINE_TOP;
            temp = 128 - direction;    // the side of the goal that the ball is on
            temp *= 2;
            temp = temp * 85 / 100;
            temp_x = temp + CENTRELINE_X;
        } else {
            temp_y = GOALLINE_TOP + 14;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        }
    } else {
        FindDistance(CENTRELINE_X, GOALLINE_BOTTOM, sprite[35].xpos, sprite[35].ypos);
        direction = item->bdir;
        // guess: how far he has to turn, as above. Nothing reads it
        if (item->dir < direction) {
            angle = direction - item->dir;
        } else {
            angle = item->dir - direction;
        }
        if (angle > 128) {
            angle = 256 - angle;
        }
        keeper_predicted_distance = FindDistance(sprite_xpos, sprite_ypos, predicted_xpos, predicted_ypos);
        keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        sprite[player].realdist = keeper_distance;
        if (game_status < STATUS_ACTIVATE_THROW_IN && sprite[35].ypos < GOALLINE_BOTTOM) {
            temp = GOALLINE_BOTTOM - sprite[35].ypos;
            temp /= 8;
            temp_y = GOALLINE_BOTTOM - temp;
            if (direction < 128) {
                temp = direction;
            } else {
                temp = direction - 256;
            }
            temp *= 2;
            temp = temp * 85 / 100;
            temp_x = temp + CENTRELINE_X;
        } else if (match_portion == 4) {
            temp_y = PENALTY_AREA_TOP + 100;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        } else {
            temp_y = GOALLINE_BOTTOM - 14;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        }
    }

    temp_distance = keeper_distance / 2 + keeper_distance * item->Vision / 200;
    temp_distance = temp_distance / 2 + temp_distance * item->Vision / 200;
    if (timing == 0) {
        action_pending = PredictFlightpath(temp_x, temp_y, player);
    }

    if (game_status < STATUS_WAIT_FOR_THROW && sprite[35].ypos > GOALLINE_TOP && ball_status == 0 && sprite[35].ypos < GOALLINE_BOTTOM &&
            keeper_distance < YARD_SCALE * 50) {
        if ((((predicted_ypos_far > sprite_ypos + 100 && temp_y < CENTRELINE_Y) ||
                (predicted_ypos_far < sprite_ypos - 100 && temp_y >= CENTRELINE_Y)) &&
                action_pending == ACTION_KEEPER_WATCHING_GAME) || (ball_speed < 4 && zball <= 70) ||
                (sprite_ypos > PENALTY_AREA_TOP && temp_y < CENTRELINE_Y) || (sprite_ypos < PENALTY_AREA_BOTTOM && temp_y >= CENTRELINE_Y) ||
                sprite_xpos < PENALTY_AREA_LEFT || sprite_xpos > PENALTY_AREA_RIGHT || action_pending == ACTION_KEEPER_WATCHING_GAME) {
            temp = temp_distance * 70 / (item->Vision + 300);
            if ((temp < sprite[nearest_order[team][0]].realdist && game_status < STATUS_WAIT_FOR_THROW && temp_distance < YARD_SCALE * 35) ||
                    (temp_distance < YARD_SCALE * 12 && game_status < STATUS_WAIT_FOR_THROW &&
                    ((sprite[35].ypos < PENALTY_AREA_TOP && temp_y < CENTRELINE_Y) ||
                    (sprite[35].ypos > PENALTY_AREA_BOTTOM && temp_y >= CENTRELINE_Y)))) {
                if (keeper_distance <= YARD_SCALE || keeper_predicted_distance <= YARD_SCALE) {
                    if (zball <= 70 && ball_speed < 6 && game_status == STATUS_GAME_IN_PROGRESS) {
                        if (((sprite[35].ypos < PENALTY_AREA_TOP - 20 && temp_y < CENTRELINE_Y) ||
                                (sprite[35].ypos > PENALTY_AREA_BOTTOM + 20 && temp_y >= CENTRELINE_Y)) &&
                                sprite[35].xpos < PENALTY_AREA_RIGHT && sprite[35].xpos > PENALTY_AREA_LEFT) {
                            Dive_Dir = item->bdir;
                            item->ChallengesMade++;
                            NewAction(player, ACTION_SMOTHERING);
                            if ((which_way == team && predicted_xpos_close < sprite_xpos) ||
                                    (which_way != team && predicted_xpos_close > sprite_xpos)) {
                                item->Info = 0;
                            } else {
                                item->Info = 1;
                            }
                        } else {
                            NewAction(player, ACTION_CLEARING);
                        }
                    } else if (zball <= 70 && ball_speed < 5 && sprite[nearest_order[team ^ 1][0]].realdist > 32 &&
                            game_status == STATUS_GAME_IN_PROGRESS) {
                        // never reached: the case above takes every ball that is as low and as slow as this
                        if (item->bdist < 5) {
                            NewAction(player, ACTION_KEEPER_STOOPING);
                        } else {
                            item->dir = item->bdir;
                            Movement(player, 125, 1);
                            AnimationLoop(player, 7, 1, 0);
                        }
                    } else if (ball_speed > 4 && zball <= 110 && game_status == STATUS_GAME_IN_PROGRESS) {
                        if (predicted_xpos_close > sprite_xpos) {
                            NewAction(player, ACTION_KEEPER_LEG_BLOCK_RIGHT);
                            item->Info = zball;
                        } else {
                            NewAction(player, ACTION_KEEPER_LEG_BLOCK_LEFT);
                            item->Info = zball;
                        }
                    } else if (zball <= 110 && ball_speed < 5 && sprite[nearest_order[team ^ 1][0]].realdist > 32 &&
                            game_status == STATUS_GAME_IN_PROGRESS) {
                        if (item->bdist < 5) {
                            NewAction(player, ACTION_CLUTCHING);
                        } else {
                            item->dir = item->bdir;
                            Movement(player, 125, 1);
                            AnimationLoop(player, 7, 1, 0);
                        }
                    } else if (game_status == STATUS_GAME_IN_PROGRESS) {
                        if (item->bdist < 5) {
                            if (zball < 70) {
                                NewAction(player, ACTION_KEEPER_STOOPING);
                            } else if (zball < 110) {
                                NewAction(player, ACTION_CLUTCHING);
                            } else if (zball < 140) {
                                NewAction(player, ACTION_KEEPER_JUMP);
                            } else {
                                NewAction(player, ACTION_PUNCHING);
                            }
                            sprite[player].ActionX = prediction_xpos;
                            sprite[player].ActionY = prediction_ypos;
                        } else {
                            item->dir = item->bdir;
                            Movement(player, 125, 1);
                            AnimationLoop(player, 7, 1, 0);
                        }
                    } else {
                        TurnToPoint(player, item->bdir, 0);
                        LookInDirection(player, item->bdir);
                    }
                } else if (((temp_y < CENTRELINE_Y && last_defender[team] - sprite[35].ypos > 0) ||
                        (temp_y >= CENTRELINE_Y && sprite[35].ypos - last_defender[team] > 0)) &&
                        item->bdist < YARD_SCALE * 6 && player_last_touch / 16 != team && zball < 70) {
                    item->dir = item->bdir;
                    Movement(player, 125, 1);
                    AnimationLoop(player, 7, 1, 0);
                } else {
                    KeeperPositioning(player, temp_x, temp_y);
                }
            } else {
                KeeperPositioning(player, temp_x, temp_y);
            }
        } else {
            NewAction(player, action_pending);
            if ((which_way == team && prediction_xpos < sprite_xpos) || (which_way != team && prediction_xpos > sprite_xpos)) {
                item->Info = 0;
            } else {
                item->Info = 1;
            }
            item->dir = item->bdir;
            if (action_pending == ACTION_PUNCHING || action_pending == ACTION_KEEPER_JUMP || action_pending == ACTION_TIPPING) {
                sprite[player].Info = prediction_frames;
            }
        }
    } else if (item->action == ACTION_KEEPER_WATCHING_GAME) {
        angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        item->bdir = angle;
        if (AmIThere(sprite_xpos, sprite_ypos, temp_x, temp_y, 10000) != 0 && temp_y > GOALLINE_TOP && temp_y < GOALLINE_BOTTOM) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, temp_x, temp_y);
            RunToPoint(player, temp_x, temp_y, 0);
        } else {
            if (game_status != STATUS_GAME_IN_PROGRESS) {
                sprite_xpos_long = temp_x << 16;
                sprite_ypos_long = temp_y << 16;
            }
            TurnToPoint(player, item->bdir, 0);
            LookInDirection(player, item->bdir);
        }
    }
}

/*
================
keeper_kick_from_hands

The goalkeeper has the ball in his hands and looks for a team mate to give it to. The power rises until it is enough for the distance, and after a
while he rolls the ball to him, or kicks it up the pitch when it is too far or an opponent is near. When his team is behind he hurries.
================
*/
void keeper_kick_from_hands(short player)
{
    static short target_no;
    static short in_progress;
    short illegal;
    short attempts;
    long angle;
    static short target_vel;
    short quick = 0;
    spinfo *item;
    short direction;    // our name
    short nearest;    // our name
    short dist;    // our name

    item = &sprite[player];

    possession = team;

    if ((GameOldGoals[team] + gamegoals[team]) - (GameOldGoals[team ^ 1] + gamegoals[team ^ 1]) < 0) {
        quick = 1;
    }

    if (sprite[36].frame != 13) {
        powermax = -1;
        powerval = 0;
        sprite[36].frame = 13;
        curlval = 0;
        target_no = -1;
        in_progress = 0;
    }

    if (in_progress == 0) {
        attempts = rand() % 5 + 5;
        while (attempts != 0) {
            attempts--;
            target_no++;
            if (target_no >= 10) {
                target_no = 0;
            }
            if (sprite[nearest_order[team][target_no]].realdist < (20 - quick * 5) * YARD_SCALE ||
                    sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 70 ||
                    sprite[nearest_order[team][target_no]].ypos < GOALLINE_TOP ||
                    sprite[nearest_order[team][target_no]].ypos > GOALLINE_BOTTOM ||
                    (sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT - 300 && quick == 0) ||
                    (sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT + 300 && quick == 0) ||
                    sprite[nearest_order[team][target_no]].disabled != 0 ||
                    nearest_order[team][target_no] == player) {
                illegal = 1;
            } else {
                if (sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT - 400) {
                    attempts /= 2;
                }
                if (sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT + 400) {
                    attempts /= 2;
                }
                marker_selected = nearest_order[team][target_no];
                illegal = 0;
            }
        }
        if (illegal != 0) {
            target_no = -1;
        }

        in_progress = rand() % 50 + 10;
        if (quick != 0) {
            in_progress /= 4;
            in_progress++;
        }

        if (marker_selected != -1) {
            sprite[36].xpos = sprite[marker_selected].targetx;
            marker_x = sprite[36].xpos;
            sprite[36].ypos = sprite[marker_selected].targety;
            marker_y = sprite[36].ypos;
        } else {
            sprite[36].xpos = CENTRELINE_X;
            sprite[36].ypos = CENTRELINE_Y;
        }

        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        direction = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        target_vel = marker_distance / (YARD_SCALE / 2);

        predicted_xpos = CENTRELINE_X;
        predicted_ypos = CENTRELINE_Y;

        TurnToPoint(player, direction, 0);
    } else {
        predicted_xpos = CENTRELINE_X;
        predicted_ypos = CENTRELINE_Y;

        if (quick != 0) {
            powerval = target_vel;
        } else if (powerval < target_vel) {
            powerval++;
        }

        if (powerval != target_vel) {
            return;
        }

        in_progress--;
        if (in_progress > 1) {
            return;
        }

        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[36].xpos, sprite[36].ypos);

        if (powerval > 100) {
            powerval = 100;
        }

        team ^= 1;
        nearest = FindNearestToPoint(sprite[36].xpos, sprite[36].ypos, -1);
        team ^= 1;

        dist = FindDistance(sprite[nearest].xpos, sprite[nearest].ypos, sprite[36].xpos, sprite[36].ypos);

        if (target_vel < 120 && marker_selected != -1 && dist > YARD_SCALE * 16) {
            pass_to = marker_selected;

            if (sprite[35].ypos < CENTRELINE_Y) {
                angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[36].xpos, sprite[36].ypos + 200);
                pass_desty = sprite[pass_to].ypos + 200;
            } else {
                angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[36].xpos, sprite[36].ypos - 200);
                pass_desty = sprite[pass_to].ypos - 200;
            }

            NewAction(player, ACTION_KEEPERBOWLING);
            pass_destx = sprite[pass_to].xpos;

            AngleToCoords(angle, 0x86666, 256);
            goalkick_xv = MoveX;
            goalkick_yv = -MoveY;
            item->Info = angle;

            zero_the_ball();
            goalkick_zv = (powerval + item->Power) * 384 + 0xD000;
        } else {
            NewAction(player, ACTION_DROPKICKING);

            AngleToCoords(angle, item->Power * 8448 / 5 + 0x90000, 256);
            goalkick_xv = MoveX;
            goalkick_yv = -MoveY;

            zero_the_ball();
            goalkick_zv = powerval * 1024 + 0x10000;
        }

        item->kicked = 0;
        game_timer = 0;
        scroll_target = 35;
        player_last_touch = player;
        last_team[team] = player;
        ball_with_keeper = player + 1;
        sprite[35].xpos = sprite_xpos;
        sprite[35].ypos = sprite_ypos;

        if (marker_selected > 0) {
            NewAction(marker_selected, ACTION_PLAYER_RUNNING_TO_BALL);
            controlled_player[team] = marker_selected;
            marker_selected = -1;
        }

        powerval = -1;
        powermax = -1;
        marker_selected = -1;
    }
}

/*
================
dropkicking

The goalkeeper runs forward with the ball while he is in his penalty area, and kicks it up the pitch out of his hands
================
*/
void dropkicking(short player)
{
    spinfo *item;

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;

    if (goalkick_yv < 0) {
        TurnToPoint(player, 0, 0);
        if (item->frame >= 114 && sprite[35].ypos > PENALTY_AREA_BOTTOM && item->frame <= 160) {
            MovementWithDirection(player, 64, 0, 1);
            CentreBall(player);
        }
    } else {
        TurnToPoint(player, 128, 0);
        if (item->frame >= 114 && sprite[35].ypos < PENALTY_AREA_TOP && item->frame <= 160) {
            MovementWithDirection(player, 64, 128, 1);
            CentreBall(player);
        }
    }

    Animation(player, 78, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->MotionFrame == 32 || item->MotionFrame == 84) {
        IngameSFX(8);
    }

    if (item->MotionFrame > 160 && item->Struck == 0 && item->realdist <= 8 && item->action != ACTION_KEEPER_WATCHING_GAME) {
        item->Struck = 1;
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;

        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            game_status = STATUS_GAME_IN_PROGRESS;
        }
        item->kicked = 16;
        ball_kicked = 16;

        IngameSFX(3);
        CurlIntelligence(player, -1);

        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
        PredictBounce(120);
    }

    if (item->action == ACTION_KEEPER_WATCHING_GAME && game_status == STATUS_ACTIVATE_KICK_FROM_HANDS) {
        game_status = STATUS_GAME_IN_PROGRESS;
        ball_with_keeper = 0;
    }
}

/*
================
wait_for_handskicker

The goalkeeper holds the ball and looks up the pitch until he kicks it or rolls it
================
*/
void wait_for_handskicker(short player)
{
    if (sprite[35].ypos < CENTRELINE_Y) {
        TurnToPoint(player, 128, 0);
    } else {
        TurnToPoint(player, 0, 0);
    }

    CentreBall(player);
    zero_the_ball();

    player_last_touch = player;
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
}

/*
================
keeper_jump

The goalkeeper jumps for a high ball. What should follow when he gets there, that he catches it or only pushes it away, never happens.
================
*/
void keeper_jump(short player)
{
    spinfo *item;
    short half;    // our name
    short dir;    // our name

    item = &sprite[player];
    TurnToPoint(player, item->bdir, 0);
    Animation(player, 81, 1, ACTION_KEEPER_WATCHING_GAME);

    item->zpos = item->Heading * 50 / 25 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 25) {
        if (Animation(player, 81, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos,
            item->Heading / 20 + 8, item->Heading / 2 + 140) != 0 && parry_timer == 0) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        if (AmIThereJump(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety,
                item->Heading / 20 + 8, item->Heading / 2 + 140) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        }
    } else if (parry_timer == 0 && item->Struck != 0 && zball > 70 && zball <= sprite[player].Heading / 2 + 140) {
        // BUG: never reached, for NewAction() has set Struck to 0 and only these lines change it; Struck == 0 is meant
        item->Struck++;
        item->ShotsHeld++;

        if (rand() % 100 > item->Keeping) {
            KeeperParry(player, 0);
            ActivateHighLight(1, 200);
            if (player_that_shot != -1) {
                sprite[player_that_shot].ShotsOnTarget++;
                GoodShots[player_that_shot / 16]++;
                player_that_shot = -1;
            }
        } else {
            item->action = ACTION_KEEPER_CAUGHT;
            IngameSFX(1);
            if (player_that_shot != -1) {
                sprite[player_that_shot].ShotsOnTarget++;
                GoodShots[player_that_shot / 16]++;
                player_that_shot = -1;
            }
        }
    }

    if (item->MotionFrame > 70) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
    }
}

/*
================
punching

The goalkeeper jumps for a high ball and punches it away
================
*/
void punching(short player)
{
    spinfo *item;
    short half;    // our name
    short dir;    // our name
    short dist;    // our name

    item = &sprite[player];
    if (Animation(player, 96, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        return;
    }

    item->zpos = item->Heading * 50 / 33 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 33) {
        if (Animation(player, 96, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos,
            item->Heading / 20 + 12, item->Heading / 2 + 140) != 0 && parry_timer == 0) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        TurnToPoint(player, dir, 0);
        if (AmIThereJump(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety,
                item->Heading / 20 + 8, item->Heading / 2 + 140) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        } else {
            predicted_targety = sprite[35].ypos;
        }
    } else if (item->Struck == 0 && zball > 70 && zball <= item->Heading + 140) {
        item->Struck = 1;
        AngleToCoords(item->dir, item->Power / 2 + 50, 256);

        if (rand() % 100 > item->Heading) {
            // Proven is a division of rand() by 7168, the factor of the lines below
            dist = rand() % 7168;    // guess: that `dist` took this value, for nothing reads it
        }

        xvball = MoveX * 7168;
        yvball = -MoveY * 7168;
        zvball = 0xF0000;
        zvball += (rnd_number & 15) * 0xF000;

        IngameSFX(5);
        set_offside_flags(player);
        player_last_touch = player;
        possession = team;
        item->CrossesCleared++;
    }
}

/*
================
tipping

The goalkeeper jumps for a ball that is almost too high for him and tips it over the bar
================
*/
void tipping(short player)
{
    spinfo *item;
    short dir;    // our name

    item = &sprite[player];
    Animation(player, 97, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->Struck == 0 && item->Info < 32) {
        if (Animation(player, 97, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos,
            item->Heading / 20 + 8, item->Heading + 140) != 0 && item->Struck == 0 && item->Info < 33) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        if (AmIThereJump(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety,
                item->Heading / 20 + 8, item->Heading + 140) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        }
    } else if (item->Struck == 0 && zball > 70 && zball <= item->Heading + 140) {
        zvball += 0xA0000;
        parry_timer = 25;
        xvball /= 4;
        yvball /= 4;

        player_last_touch = player;
        possession = team;

        item->ShotsTipped++;
        item->Struck = 1;

        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
            ActivateHighLight(1, 200);
        }
    }
}

/*
================
PredictFlightpath

Lets the ball fly on in advance and gives back the action with which the goalkeeper saves it, or ACTION_KEEPER_WATCHING_GAME when there is nothing to
do. How high the ball will be, how far to the side and in how many frames decide between them. A very fast ball is only pushed away, and so is one
that a weak keeper is unlucky with. With little Intelligence or Vision he misjudges the ball. At a penalty the side is left to chance.
================
*/
short PredictFlightpath(short Targetx, short Targety, short Player)
{
    short action = 0;
    short temp;

    if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
        FakeBallMove(12 + sprite[Player].Agility / 3, sprite_xpos, sprite_ypos, Player, 1);
    } else {
        FakeBallMove(6 + sprite[Player].Agility / 4, sprite_xpos, sprite_ypos, Player, 1);
    }

    if (prediction_distance == 10000) {
        return ACTION_KEEPER_WATCHING_GAME;
    }

    if (prediction_distance < YARD_SCALE * 15 && prediction_frames < 50) {
        if (penalty_timer != 0 && ball_dir != 256 &&
                sprite[position_swap_table[team][0]].action == ACTION_KEEPER_WATCHING_GAME) {
            prediction_ypos = sprite_ypos;
            prediction_xpos = CENTRELINE_X;
            if ((rand() & 1) == 0) {
                Dive_Dir = 192;
                prediction_xpos -= rand() % 120;
            } else {
                Dive_Dir = 64;
                prediction_xpos += rand() % 120;
            }

            prediction_height += rand() % 7;
            prediction_frames = 15;

            sprite[Player].ActionX = prediction_xpos;
            sprite[Player].ActionY = sprite_ypos;
            predicted_targetx = prediction_xpos;
            predicted_targety = sprite_ypos;
        }

        if (rand() % 100 > sprite[Player].Intelligence) {
            prediction_height += rand() % 12;
            prediction_height -= rand() % 12;
        }

        if (rand() % 100 > sprite[Player].Vision) {
            prediction_distance += rand() % 16;
            prediction_distance -= rand() % 16;
        }

        if (rand() % 100 > sprite[Player].Vision) {
            prediction_frames += rand() % 12;
            prediction_frames -= rand() % 12;
        }

        if (rand() % 100 > sprite[Player].Intelligence) {
            prediction_xpos += rand() % 16;
            prediction_xpos -= rand() % 16;
        }

        temp = prediction_ypos;
        if (temp > GOALLINE_BOTTOM || temp < GOALLINE_TOP) {
            temp = sprite_ypos;
        }

        Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);

        if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
            if (prediction_height >= 70 && prediction_height <= 140 + sprite[Player].Keeping / 2 &&
                    abs(prediction_ypos - sprite_ypos) < 64 && prediction_frames >= 7 && prediction_frames <= 25 &&
                    prediction_distance <= 8) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height >= 70 && prediction_height <= 140 + sprite[Player].Keeping / 2 &&
                    prediction_distance < 96 && prediction_frames > 8 && prediction_frames <= 33) {
                action = ACTION_PUNCHING;
            } else if (prediction_height > 30 && prediction_height <= 70 && prediction_distance <= 8 &&
                    prediction_frames >= 4 && prediction_frames < 25) {
                action = ACTION_CLUTCHING;
            } else if (prediction_height <= 30 && prediction_distance <= 8 && prediction_frames >= 4 &&
                    prediction_frames <= 30) {
                action = ACTION_KEEPER_STOOPING;
            } else if (prediction_height > 70 && prediction_height <= 110 && prediction_distance < 40 &&
                    prediction_distance > 8 && prediction_frames > 0 && prediction_frames <= 30) {
                Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 40 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_CLOSE;
                }
            } else if (prediction_height <= 70 && prediction_distance < 40 &&
                    prediction_distance > sprite[Player].Keeping / 20 + 8 && prediction_frames > 0 &&
                    prediction_frames <= 30) {
                Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 40 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_LO_CLOSE;
                }
            }
        } else {
            if (prediction_height > 140 + sprite[Player].Heading / 2 && prediction_distance <= 8 &&
                    prediction_frames > 4 && prediction_frames <= 32) {
                action = ACTION_TIPPING;
            } else if (prediction_height <= 140 + sprite[Player].Heading / 2 && prediction_height > 140 &&
                    prediction_distance < 15 && prediction_frames >= 4 && prediction_frames <= 25 &&
                    prediction_distance <= 8) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height <= 140 + sprite[Player].Heading / 2 && prediction_height > 110 &&
                    prediction_distance <= 8 && prediction_frames >= 4 && prediction_frames <= 25) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height > 110 && prediction_height <= 160 && prediction_distance < 40 &&
                    prediction_distance > 8 && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_HI_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_HI_CLOSE;
                }
            } else if (prediction_height > 110 && prediction_height <= 160 && prediction_distance < 90 &&
                    prediction_distance > 8 && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_HI;
                } else {
                    action = ACTION_KEEPER_DIVE_HI;
                }
            } else if (prediction_height > 70 && prediction_height <= 110 && prediction_distance <= 8 &&
                    prediction_frames >= 4 && prediction_frames < 25) {
                action = ACTION_CLUTCHING;
            } else if (prediction_height > 70 && prediction_height <= 110 && prediction_distance < 40 &&
                    prediction_distance > 8 && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_CLOSE;
                }
            } else if (prediction_height > 70 && prediction_height <= 110 && prediction_distance < 90 &&
                    prediction_distance > 8 && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH;
                } else {
                    action = ACTION_KEEPER_DIVE;
                }
            } else if (prediction_height <= 70 && prediction_distance <= 8 && prediction_frames >= 4 &&
                    prediction_frames <= 30) {
                action = ACTION_KEEPER_STOOPING;
            } else if (prediction_height <= 70 && prediction_distance < 40 &&
                    prediction_distance > sprite[Player].Heading / 20 + 8 && prediction_frames > 0 &&
                    prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_LO_CLOSE;
                }
            } else if (prediction_height <= 70 && prediction_distance < 90 &&
                    prediction_distance > sprite[Player].Heading / 20 + 8 && prediction_frames > 0 &&
                    prediction_frames <= 30) {
                if (ball_speed > 17 || sprite[Player].Keeping < rand() % 100 || prediction_distance >= 70 ||
                        prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO;
                } else {
                    action = ACTION_KEEPER_DIVE_LO;
                }
            }
        }
    }

    if (action != 0) {
        sprite[Player].ActionX = prediction_xpos;
        sprite[Player].ActionY = temp;
        predicted_targetx = prediction_xpos;
        predicted_targety = temp;
        return action;
    }

    return ACTION_KEEPER_WATCHING_GAME;
}

/*
================
DiveChecking

Looks whether a goalkeeper who dives or stretches reaches the ball, and what comes of it: he fumbles it, pushes it away or holds it. A fast ball he
may fumble or only push away, the more often the weaker he is; with Mode 1 he never holds it. Diving_Style is the height at which he dives: 0 in the
middle, 1 low, 2 high.
================
*/
void DiveChecking(short Player, short Mode)
{
    short fingertip;
    short save_xpos;    // our name
    short save_xpos2;
    short save_ypos;    // our name
    short save_ypos2;    // our name
    short dive_coverage;    // our name

    fingertip = 0;
    dive_coverage = sprite[Player].Keeping / 8 + 20;

    AngleToCoords(Dive_Dir, dive_coverage / 2, 256);
    save_xpos = sprite_xpos + MoveX - dive_coverage / 2;
    save_xpos2 = sprite_xpos + MoveX + dive_coverage / 2;
    save_ypos = sprite_ypos - MoveY - dive_coverage / 4;
    save_ypos2 = sprite_ypos - MoveY + dive_coverage / 4;

    if (sprite[35].xpos < save_xpos || sprite[35].xpos > save_xpos2) {
        return;
    }
    if (sprite[35].ypos < save_ypos || sprite[35].ypos > save_ypos2) {
        return;
    }

    if (xvball < 0 && sprite[35].xpos - save_xpos <= 3) {
        fingertip = 1;
    }
    if (xvball > 0 && save_xpos2 - sprite[35].xpos <= 3) {
        fingertip = 1;
    }

    if (ball_status == 0 && sprite[Player].Struck == 0) {
        if ((Diving_Style == 0 && zball >= 35 && zball <= 140) ||
                (Diving_Style == 1 && zball <= 110) ||
                (Diving_Style == 2 && zball >= 70)) {
            sprite[Player].Struck = 1;

            if (rand() % 100 > sprite[Player].Keeping && ball_speed > 7) {
                KeeperError(Player, fingertip);
                sprite[Player].ShotsFumbled++;
                ActivateHighLight(1, 200);
                if (penalty_timer != 0) {
                    sprite[Player].PensSaved++;
                }
                if (player_that_shot != -1) {
                    sprite[player_that_shot].ShotsOnTarget++;
                    GoodShots[player_that_shot / 16]++;
                    player_that_shot = -1;
                }
                ActivateImpetus(3);
                return;
            }

            if ((rand() % 100 > sprite[Player].Agility && ball_speed > 7) || Mode == 1) {
                KeeperParry(Player, fingertip);
                sprite[Player].ShotsParried++;
                ActivateHighLight(1, 200);
                if (player_that_shot != -1) {
                    if (penalty_timer != 0) {
                        sprite[Player].PensSaved++;
                    }
                    GoodShots[player_that_shot / 16]++;
                    sprite[player_that_shot].ShotsOnTarget++;
                    player_that_shot = -1;
                }
                ActivateImpetus(3);
                return;
            }

            if (game_status == STATUS_GAME_IN_PROGRESS) {
                sprite[Player].ShotsHeld++;
                IngameSFX(21);
                if (Diving_Style == 0) {
                    sprite[Player].action = ACTION_KEEPER_SAVE;
                } else if (Diving_Style == 1) {
                    sprite[Player].action = ACTION_KEEPER_SAVE_LO;
                } else {
                    sprite[Player].action = ACTION_KEEPER_SAVE_HI;
                }
                sprite[35].xpos = sprite_xpos;
                sprite[35].ypos = sprite_ypos;
                zero_the_ball();
                ActivateHighLight(1, 200);
                if (player_that_shot != -1) {
                    if (penalty_timer != 0) {
                        sprite[Player].PensSaved++;
                    }
                    sprite[player_that_shot].ShotsOnTarget++;
                    GoodShots[player_that_shot / 16]++;
                    player_that_shot = -1;
                }
            }
        }
    }
}

/*
================
KeeperError

The goalkeeper gets to the ball but doesn't stop it: it goes on slower and higher, or a good one lets it bounce back. FingerTip is 1 if he only
touches it with his fingers.
================
*/
void KeeperError(short Player, short FingerTip)
{
    if (rand() % 100 < sprite[Player].Agility) {
        yvball /= 2;
        yvball = -yvball;
    }

    rnd_number = rand() % 45 + 10;
    xvball = (xvball * rnd_number) / 100;

    rnd_number = rand() % 45 + 10;
    yvball = (yvball * rnd_number) / 100;

    rnd_number = rand() % 50 + 50;
    zvball = (zvball * 100) / rnd_number;

    if (FingerTip != 0) {
        KeeperFingertip(Player);
    }

    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
KeeperParry

The goalkeeper pushes the ball away: it comes back slower and higher. FingerTip is 1 if he only touches it with his fingers.
================
*/
void KeeperParry(short Player, short FingerTip)
{
    IngameSFX(10);
    yvball = -yvball;

    rnd_number = rand() % 30 + 10;
    xvball = (xvball * rnd_number) / 100;

    rnd_number = rand() % 30 + 10;
    yvball = (yvball * rnd_number) / 100;

    rnd_number = rand() % 50 + 50;
    zvball = (zvball * 100) / rnd_number;

    if (FingerTip != 0) {
        KeeperFingertip(Player);
    }

    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
KeeperFingertip

The ball loses speed to the side because the goalkeeper has touched it with his fingers
================
*/
void KeeperFingertip(short Player)
{
    long temp;

    rnd_number = rand() % 50;
    temp = (xvball * rnd_number) / 100;

    if (xvball < 0) {
        xvball = -temp;    // BUG: temp has the sign already, so the ball turns to the other side
    } else {
        xvball = temp;
    }

    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
just_got_ball

What comes after a catch: the goalkeeper kicks the ball out of his hands, or falls onto it when it lies low. In a shootout the next penalty follows.
When the game has been stopped he lets the ball go.
================
*/
void just_got_ball(short player)
{
    spinfo *item;

    item = &sprite[player];
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;

    if (match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY) {
        zero_the_ball();
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        game_timer = 0;
    } else if (zball <= 35) {
        if (ball_status == 0 && match_portion != 4) {
            sprite[35].xpos = sprite_xpos;
            sprite[35].ypos = sprite_ypos;
            zero_the_ball();
            player_last_touch = player;
            Dive_Dir = sprite[player].bdir;
            item->ChallengesMade++;
            NewAction(player, ACTION_SMOTHERING);
            if ((which_way == team && predicted_xpos_close < sprite_xpos) ||
                    (which_way != team && predicted_xpos_close > sprite_xpos)) {
                item->Info = 0;
            } else {
                item->Info = 1;
            }
            handskick_setup();
            possession = team;
        } else {
            ball_with_keeper = 0;
            NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        }
    } else {
        if (ball_status == 0 && match_portion != 4) {
            sprite[35].xpos = sprite_xpos;
            sprite[35].ypos = sprite_ypos;
            zero_the_ball();
            player_last_touch = player;
            NewAction(player, ACTION_WAIT_FOR_HANDSKICKER);
            ball_with_keeper = player + 1;
            handskick_setup();
            possession = team;
        } else {
            ball_with_keeper = 0;
            NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        }
    }
}

/*
================
keeper_caught

The goalkeeper lands with the ball that he has jumped for
================
*/
void keeper_caught(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    ball_with_keeper = player + 1;
    clear_possession(player);
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;

    if (Animation(player, 81, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 70;
        just_got_ball(player);
    }
}

/*
================
keeper_stooping

The goalkeeper bends down for a low ball and picks it up when it is there
================
*/
void keeper_stooping(short player)
{
    spinfo *item;

    item = &sprite[player];
    TurnToPoint(player, item->bdir, 0);
    Animation(player, 80, 2, ACTION_KEEPER_WATCHING_GAME);

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, 110) == 0 && parry_timer == 0) {
        item->action = ACTION_KEEPER_CAUGHT_LOW;
        IngameSFX(1);
        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            player_that_shot = -1;
            item->ShotsHeld++;
        }
    }
}

/*
================
keeper_push_lo_close

The goalkeeper pushes away a low ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_lo_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 1;

    if (item->Info == 0) {
        Animation(player, 88, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 104, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 16 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 24 && item->MotionFrame >= 9) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push_close

The goalkeeper pushes away a ball close to him at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 0;

    if (item->Info == 0) {
        Animation(player, 105, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 106, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 20 && item->MotionFrame >= 5) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 29 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
}

/*
================
keeper_push_hi_close

The goalkeeper pushes away a high ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_hi_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 2;

    if (item->Info == 0) {
        Animation(player, 115, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 93, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 24 && item->MotionFrame >= 2) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 25 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push_lo

The goalkeeper dives and pushes a low ball away. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_lo(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 1;

    if (item->Info == 0) {
        Animation(player, 98, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 99, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 15) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push

The goalkeeper dives and pushes a ball away that comes at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 0;

    if (item->Info == 0) {
        Animation(player, 100, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 101, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 3) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 33 && item->MotionFrame >= 14) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
}

/*
================
keeper_push_hi

The goalkeeper dives and pushes a high ball away. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_hi(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 2;

    if (item->Info == 0) {
        Animation(player, 102, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 103, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 30 && item->MotionFrame >= 8) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_dive_lo

The goalkeeper dives for a low ball. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save_lo() follows.
================
*/
void keeper_dive_lo(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 1;

    if (item->Info == 0) {
        Animation(player, 112, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 92, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_dive

The goalkeeper dives for a ball at the height of his body. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save() follows.
================
*/
void keeper_dive(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 0;

    if (item->Info == 0) {
        Animation(player, 113, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 114, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 8) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
}

/*
================
keeper_dive_hi

The goalkeeper dives for a high ball. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save_hi() follows.
================
*/
void keeper_dive_hi(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 2;

    if (item->Info == 0) {
        Animation(player, 107, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 108, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 31 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_save_lo

The goalkeeper has caught the ball in a low dive: he slides on and gets up with it
================
*/
void keeper_save_lo(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 112, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 92, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_save

The goalkeeper has caught the ball in a dive at the height of his body: he slides on and gets up with it
================
*/
void keeper_save(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 113, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 114, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 8) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_save_hi

The goalkeeper has caught the ball in a high dive: he slides on and gets up with it
================
*/
void keeper_save_hi(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 107, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 108, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 31 && item->MotionFrame >= 13) {
            MovementWithDirection(player, 200, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_dive_lo_close

The goalkeeper drops onto a low ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_lo_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 1;

    if (item->Info == 0) {
        Animation(player, 89, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 90, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 10) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 22 && item->MotionFrame >= 6) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_dive_close

The goalkeeper goes for a ball close to him at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 0;

    if (item->Info == 0) {
        Animation(player, 109, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 110, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 23 && item->MotionFrame >= 10) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 8) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
}

/*
================
keeper_dive_hi_close

The goalkeeper stretches for a high ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_hi_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 2;

    if (item->Info == 0) {
        Animation(player, 111, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 91, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 35 && item->MotionFrame >= 19) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_save_lo_close

The goalkeeper has caught a low ball close to him and gets up with it
================
*/
void keeper_save_lo_close(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 89, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 90, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 10) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 22 && item->MotionFrame >= 6) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_save_close

The goalkeeper has caught a ball close to him at the height of his body and gets up with it
================
*/
void keeper_save_close(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 109, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 110, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 23 && item->MotionFrame >= 10) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 8) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_save_hi_close

The goalkeeper has caught a high ball close to him and gets up with it
================
*/
void keeper_save_hi_close(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        Animation(player, 111, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 91, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) != 0) {
        if (item->Info == 0 && item->MotionFrame < 35 && item->MotionFrame >= 19) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
        if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 7) {
            MovementWithDirection(player, 120, Dive_Dir, 8);
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;
}

/*
================
keeper_save_recovery

The goalkeeper stands again after a save and has the ball in his hands
================
*/
void keeper_save_recovery(short player)
{
    zball = 70;
    just_got_ball(player);
}

/*
================
clearing

The goalkeeper runs to a loose ball and kicks it away with his foot, forwards
================
*/
void clearing(short player)
{
    short dist;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos), 0);
    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 12, 70);

    Movement(player, 64, 1);
    Animation(player, 38, item->Struck + 2, ACTION_KEEPER_WATCHING_GAME);

    if (dist == 0 && item->MotionFrame < 22) {
        CentreBall(player);
        zero_the_ball();
    }

    if (item->MotionFrame >= 22 && item->Struck == 0 && dist == 0) {
        CurlIntelligence(player, -1);
        item->Struck = 1;
        AngleToCoords(item->dir, item->Power * 2 + 120, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;
        zvball = 0x168000 - (rand() % (item->Intelligence + 1)) * 5120;
        player_last_touch = player;
    }
}

/*
================
keeper_caught_backpass_hi

Does nothing
================
*/
void keeper_caught_backpass_hi(short player)
{
}

/*
================
keeper_caught_backpass_mid

Does nothing
================
*/
void keeper_caught_backpass_mid(short player)
{
}

/*
================
keeper_caught_backpass_low

Does nothing
================
*/
void keeper_caught_backpass_low(short player)
{
}

/*
================
clutching

The goalkeeper stands in the way of a ball that comes at him at the height of his chest and catches it, or only pushes it away if he is unlucky and
it is fast
================
*/
void clutching(short player)
{
    spinfo *item;

    item = &sprite[player];
    TurnToPoint(player, item->bdir, 0);
    Animation(player, 116, 2, ACTION_KEEPER_WATCHING_GAME);

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos,
            item->Heading / 20 + 8, item->Heading / 10 + 140) == 0 && parry_timer == 0) {
        if (rand() % 100 > item->Keeping && ball_speed > 7) {
            KeeperParry(player, 0);
            ActivateHighLight(1, 200);
            return;
        }

        item->action = ACTION_KEEPER_CAUGHT_MID;
        IngameSFX(1);

        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
            item->ShotsHeld++;
        }
    }
}

/*
================
smothering

The goalkeeper throws himself onto a loose ball. If an opponent has the ball, has just kicked it or slides at him, the two collide: now and then a
foul by one of them, and somebody is hurt.
================
*/
void smothering(short player)
{
    short maybe;
    spinfo *item;
    short temp;    // our name

    item = &sprite[player];
    if (sprite_xpos != sprite[35].xpos || sprite_ypos != sprite[35].ypos) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    }

    item->realdist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

    if (team == which_way) {
        if (sprite[35].ypos < PENALTY_AREA_TOP && item->frame < 30) {
            Movement(player, 80, 1);
        }
    } else {
        if (sprite[35].ypos > PENALTY_AREA_BOTTOM && item->frame < 30) {
            Movement(player, 80, 1);
        }
    }

    if (item->Info == 0) {
        Animation(player, 94, item->Struck + 2, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 117, item->Struck + 2, ACTION_KEEPER_WATCHING_GAME);
    }

    if (item->frame > 30) {
        item->Struck = 1;
    }

    if (zball <= 35 && item->realdist < 10) {
        CentreBall(player);
        zero_the_ball();
        temp = item->Info;
        NewAction(player, ACTION_SMOTHER_CLAIM);
        item->Info = temp;
        item->frame = item->MotionFrame;

        if (sprite[controlled_player[team ^ 1]].action != ACTION_PLAYER_SLIDE_SHOT &&
                sprite[controlled_player[team ^ 1]].action != ACTION_PLAYER_SLIDE_TACKLE) {
            if (sprite[controlled_player[team ^ 1]].poss != 0 ||
                    sprite[controlled_player[team ^ 1]].kicked != 0) {
                ControlCheck(team ^ 1);
                NewAction(controlled_player[team ^ 1], ACTION_PLAYER_KEEPER_COLLISION);

                if (rand() % 100 > item->Agility && rand() % 3 == 0) {
                    InfoBar(15, 0, 0);
                    item->CynicalFouls++;
                    victim_player = controlled_player[team ^ 1];
                    game_status = STATUS_WAIT_FOR_FOUL;
                    game_timer = 0;
                    freekick_x = sprite_xpos;
                    freekick_y = sprite_ypos;
                    fouling_team = team;
                    fouling_player = player;

                    if (players_lost[team] < 4) {
                        rnd_number = rand() % 300;
                        if (rnd_number < referee_venom) {
                            referee_action = EXTRA_REFEREE_IS_YELLOW;
                        } else if ((rnd_number & 3) == 0) {
                            referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                            sprite[fouling_player].warnings++;
                        }
                    }
                } else {
                    if (rand() % 100 > item->Resilience && rand() % 20 < 10 &&
                            players_lost[team ^ 1] < 4) {
                        InfoBar(15, 0, 0);
                        item->Injured = 1;
                        sprite[controlled_player[team ^ 1]].MinorFouls++;
                        victim_player = player;
                        game_status = STATUS_WAIT_FOR_FOUL;
                        game_timer = 0;
                        freekick_x = sprite_xpos;
                        freekick_y = sprite_ypos;
                        fouling_team = team ^ 1;
                        fouling_player = controlled_player[team ^ 1];
                    }
                    item->TacklesWon++;
                }

                if (rand() % 100 > sprite[controlled_player[team ^ 1]].Resilience) {
                    maybe = rand() % 10 + 100;
                    sprite[controlled_player[team ^ 1]].Pace =
                            sprite[controlled_player[team ^ 1]].Pace * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Passing =
                            sprite[controlled_player[team ^ 1]].Passing * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Shooting =
                            sprite[controlled_player[team ^ 1]].Shooting * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Tackling =
                            sprite[controlled_player[team ^ 1]].Tackling * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Heading =
                            sprite[controlled_player[team ^ 1]].Heading * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Dribble =
                            sprite[controlled_player[team ^ 1]].Dribble * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Power =
                            sprite[controlled_player[team ^ 1]].Power * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Agility =
                            sprite[controlled_player[team ^ 1]].Agility * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Stamina =
                            sprite[controlled_player[team ^ 1]].Stamina * 100 / maybe;
                    sprite[controlled_player[team ^ 1]].Fatigue =
                            sprite[controlled_player[team ^ 1]].Fatigue * maybe / 100;
                    sprite[controlled_player[team ^ 1]].KnocksTaken += maybe - 100;
                }

                IngameSFX(7);
            } else {
                item->TacklesWon++;
            }
        } else {
            if (rand() % 200 < referee_sight) {
                if (CheckBias(team ^ 1) == 0) {
                    InfoBar(15, 0, 0);
                    sprite[controlled_player[team ^ 1]].CynicalFouls++;
                    victim_player = player;
                    game_status = STATUS_WAIT_FOR_FOUL;
                    game_timer = 0;
                    freekick_x = sprite_xpos;
                    freekick_y = sprite_ypos;
                    fouling_team = team ^ 1;
                    fouling_player = controlled_player[team ^ 1];

                    if (players_lost[team ^ 1] < 4) {
                        rnd_number = rand() % 300;
                        if (rnd_number < referee_venom) {
                            referee_action = EXTRA_REFEREE_IS_YELLOW;
                        } else if ((rnd_number & 3) == 0) {
                            referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                            sprite[fouling_player].warnings++;
                        }
                    }
                }

                if (rand() % 100 > item->Resilience && rand() % 20 < 10 &&
                        players_lost[team ^ 1] < 4) {
                    item->Injured = 1;
                }
            }

            item->TacklesWon++;
        }
    }
}

/*
================
smother_claim

The goalkeeper lies on the ball and then gets up with it, if the game hasn't been stopped meanwhile
================
*/
void smother_claim(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 95, 2, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 118, 2, ACTION_KEEPER_WATCHING_GAME);
    }

    CentreBall(player);
    zero_the_ball();
    player_last_touch = player;

    if (item->frame > 30) {
        ball_with_keeper = player + 1;
    }

    zball = 70;
    if (item->action == ACTION_KEEPER_WATCHING_GAME) {
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            just_got_ball(player);
        } else {
            item->poss = 0;
            ball_with_keeper = 0;
        }
    }
}

/*
================
keeper_angry

Does nothing
================
*/
void keeper_angry(short player)
{
}

/*
================
keeper_dismay

Does nothing
================
*/
void keeper_dismay(short player)
{
}

/*
================
keeper_caught_mid

The goalkeeper holds a ball that he has caught in front of his chest
================
*/
void keeper_caught_mid(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    clear_possession(player);
    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;

    if (Animation(player, 116, 2, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 70;
        just_got_ball(player);
    }
}

/*
================
keeper_caught_low

The goalkeeper gets up with a ball that he has picked up from the ground
================
*/
void keeper_caught_low(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    clear_possession(player);
    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zero_the_ball();
    player_last_touch = player;

    if (Animation(player, 80, 2, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 70;
        just_got_ball(player);
    }
}

/*
================
keeperbowling

The goalkeeper rolls the ball out of his hands, to a team mate if one has been chosen
================
*/
void keeperbowling(short player)
{
    spinfo *item;

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
    TurnToPoint(player, item->Info, 0);

    if (item->frame >= 10 && item->frame < 74) {
        if (sprite_ypos > CENTRELINE_Y && sprite[35].ypos > PENALTY_AREA_BOTTOM) {
            MovementWithDirection(player, 64, item->Info, 1);
        } else if (sprite_ypos < CENTRELINE_Y && sprite[35].ypos < PENALTY_AREA_TOP) {
            MovementWithDirection(player, 64, item->Info, 1);
        }
        CentreBall(player);
    }

    if (Animation(player, 79, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        return;
    }

    if (item->MotionFrame >= 74 && item->Struck == 0) {
        item->Struck = 1;
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;
        zball = 140;

        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            game_status = STATUS_GAME_IN_PROGRESS;
        }
        item->kicked = 16;
        ball_kicked = 16;
        possession = team;

        CurlIntelligence(player, -1);
        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
        PredictBounce(120);

        if (pass_to >= 0) {
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            sprite[pass_to].ActionX = BounceX;
            sprite[pass_to].ActionY = BounceY;
        }

        find_ball_dir();
    }
}

/*
================
keeper_leg_block_right

The goalkeeper stops a fast ball close to him with his right leg. It bounces off.
================
*/
void keeper_leg_block_right(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info < 4) {
        Animation(player, 85, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else if (item->Info < 8) {
        Animation(player, 86, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 87, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    item->realdist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

    if (item->realdist <= item->Keeping / 10 + 9 && item->Struck == 0 && zball <= 110) {
        item->Struck = 1;
        item->ShotsParried++;
        KeeperParry(player, 0);

        rnd_number = rand() % 64;
        AngleToCoords((item->dir + 192) & 0xFF, 0x10000, 255);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = rnd_number * 8192 + 0x8000;
        player_last_touch = player;
    }
}

/*
================
keeper_leg_block_left

The goalkeeper stops a fast ball close to him with his left leg. It bounces off.
================
*/
void keeper_leg_block_left(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info < 4) {
        Animation(player, 82, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else if (item->Info < 8) {
        Animation(player, 83, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 84, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    item->realdist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

    if (item->realdist <= item->Keeping / 10 + 9 && item->Struck == 0 && zball <= 110) {
        item->Struck = 1;
        item->ShotsParried++;
        KeeperParry(player, 0);

        rnd_number = rand() % 64;
        AngleToCoords((item->dir + 64) & 0xFF, 0x10000, 255);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = rnd_number * 8192 + 0x8000;
        player_last_touch = player;
    }
}

/*
================
keeper_rolling

Does nothing
================
*/
void keeper_rolling(short player)
{
}

/*
================
keeper_waving_arms1

The goalkeeper waves his arms, the first way, and then goes on with what he did before
================
*/
void keeper_waving_arms1(short player)
{
    Animation(player, 119, 1, sprite[player].saction);
}

/*
================
keeper_waving_arms2

The goalkeeper waves his arms, the second way, and then goes on with what he did before
================
*/
void keeper_waving_arms2(short player)
{
    Animation(player, 120, 1, sprite[player].saction);
}

/*
================
KeeperPositioning

Lets the goalkeeper go to the place between the ball and his goal. A short way he goes sideways and keeps his eyes on the ball, a longer one he runs.
================
*/
void KeeperPositioning(short Player, short Temp_x, short Temp_y)
{
    short direction;
    short angle;
    spinfo *item;
    short dist;    // our name

    item = &sprite[Player];

    if (AmIThere(sprite_xpos, sprite_ypos, Temp_x, Temp_y, 10000) != 0) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, Temp_x, Temp_y);
        dist = FindDistance(sprite_xpos, sprite_ypos, Temp_x, Temp_y);

        if (dist > YARD_SCALE * 20) {
            item->dir = direction;
            AnimationLoop(Player, 8, 1, 0);
            MovementWithDirection(Player, 160, direction, 1);
        } else {
            item->dir = item->bdir;
            if (item->dir < direction) {
                angle = direction - item->dir;
            } else {
                angle = item->dir - direction;
            }
            if (angle > 128) {
                angle = 256 - angle;
            }
            if (angle > 96) {
                AnimationLoopReverse(Player, 9, 1, 0);
                MovementWithDirection(Player, 100, direction, 1);
            } else if (angle > 32) {
                AnimationLoop(Player, 76, 1, 0);
                MovementWithDirection(Player, 64, direction, 1);
            } else {
                AnimationLoop(Player, 6, 1, 0);
                MovementWithDirection(Player, 64, direction, 1);
            }
        }
    } else {
        TurnToPoint(Player, item->bdir, 0);
        AnimationLoop(Player, 76, 0, 0);
    }
}

/*
================
SetUpSmotherAttempt

Begins smothering(), towards the side on which the ball will pass
================
*/
void SetUpSmotherAttempt(short Player)
{
    spinfo *item;

    item = &sprite[Player];
    Dive_Dir = item->bdir;
    item->ChallengesMade++;
    NewAction(Player, ACTION_SMOTHERING);

    if ((which_way == (team ^ 1) && predicted_xpos_close < sprite_xpos) ||
            (which_way != (team ^ 1) && predicted_xpos_close > sprite_xpos)) {
        item->Info = 0;
    } else {
        item->Info = 1;
    }
}
