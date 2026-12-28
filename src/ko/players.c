// players.c -- what the players do: a function for each action, and the table that player_actions() picks them from

#include "common.h"

action_func action_table[] = {
    player_standing, player_tactical, player_alert_defend, unused, player_running_to_ball, player_foot_on_ball,
    player_run_foot_on_ball, player_dribble_turn1r, player_dribble_turn2r, player_dribble_turn3r,
    player_dribble_turn4, player_dribble_turn1l, player_dribble_turn2l, player_dribble_turn3l, player_intercept,
    player_dribbled, player_double_dribble, player_receiving, player_crossed_left, player_throwing,
    player_cornerkicking, player_collecting_throw, player_collecting_corner, player_collecting_goal,
    player_collecting_kickoff, player_kickoff_wait, player_kickoff_receive, player_kickoff_pass,
    player_hook_tackle, player_passed, player_leaving, player_needs_bath, player_clean_tackle,
    player_fallen_backwards, player_backheeled, throwing, corner_taking, player_skipping, player_subbed_off,
    player_subbed_on, player_sub_reset, throw_walk_back, throwing_short, spfk_walk_back, fk_walk_back,
    corner_walk_back, player_defensive_heading, player_power_heading, player_downward_heading, player_chesting,
    player_overhead_kicking, player_dive_heading, player_kicked, player_collecting_ball, player_awaiting_freekick,
    player_taking_freekick, player_slide_tackle, player_waiting_for_touch, player_spfk_wall, player_taking_spfk,
    player_taking_penalty, player_awaiting_penalty, player_awaiting_corner, player_milling, player_picking_up_ball,
    player_dropping_ball, player_run_backheel, corner_signalling, corner_runup, player_celebration,
    player_run_to_scorer, spfk_taking, player_takes_dive, player_fallen_forwards, player_flick_heel,
    player_crossed_right, player_throw_receiver, player_running_pass, player_running_shot, player_jumping_chest,
    player_volleying, player_dribble_shot, player_directional_heading, player_run_volley, player_sprint_volley,
    player_preparing_penalty, player_cushion_heading, player_back_heading, player_layoff, player_hook_tackle,
    player_hooked_ball, player_pull_shirt, unused, player_stumble, fk_taking, pen_taking, player_corner_defend,
    player_curl_shot, player_run_curl_shot, player_handball, player_calling, player_limber1,
    player_keeper_collision, player_run_short, player_disapointed1, player_slide_shot, player_side_foot_shot,
    player_run_side_foot_shot, player_throw_back_short, player_dribble_pass, player_dribble_backheel,
    stop_ball_push, player_ball_stop_turn_left, player_ball_stop_turn_right, player_react_left, player_react_right,
    player_dirty_tackle, unused, unused, unused, unused, unused, unused, player_pass_right, player_pass_left,
    player_dribble_pass_right, player_dribble_pass_left, player_run_pass_right, player_run_pass_left,
    player_dribble_kick_right, player_dribble_kick_left, player_run_kick_right, player_run_kick_left,
    player_lollypop1_right, player_lollypop1_left, unused, unused, unused, unused, unused, unused, unused, unused,
    unused, unused, unused, unused, unused, unused, unused, keeper_save_recovery, unused, keeper_watching_game,
    keeper_kick_from_hands, wait_for_handskicker, keeper_jump, keeper_dive, keeper_dive_lo_close, keeper_caught,
    keeper_save, keeper_dive_close, dropkicking, goalkicking, clearing, punching, tipping, keeper_dive_lo,
    keeper_save_lo, keeper_pick_up, keeper_drop, keeper_stooping, keeper_dive_hi_close, keeper_caught_backpass_hi,
    clutching, unused, smothering, keeper_rolling, keeper_angry, keeper_dismay, keeper_caught_mid,
    keeper_caught_low, smother_claim, keeper_dive_hi, keeper_save_hi, keeper_leg_block_right,
    keeper_leg_block_left, keeper_goalkicking, keeper_collecting_goalkick, goalkick_walk_back, keeperbowling,
    keeper_waving_arms1, keeper_waving_arms2, keeper_caught_backpass_mid, keeper_caught_backpass_low, unused,
    keeper_push_lo, keeper_push, keeper_push_hi, keeper_push_lo_close, keeper_push_close, keeper_push_hi_close,
    keeper_save_lo_close, keeper_save_close, keeper_save_hi_close
};
ADataT ActionData[] = {
    { 1, 1, 0 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 0, 0, 0 },
    { 0, 1, 1 },
    { 0, 1, 0 },
    { 0, 1, 0 },
    { 0, 1, 1 },
    { 0, 1, 0 },
    { 0, 1, 0 },
    { 0, 1, 0 },
    { 0, 1, 1 },
    { 0, 1, 0 },
    { 0, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 0 },
    { 0, 2, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 1, 2, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 0, 2, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 1, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 1, 2, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 2, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 2, 0 },
    { 1, 2, 0 },
    { 1, 1, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 1, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 0, 0, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 2, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 1, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 1, 0 },
    { 0, 2, 0 },
    { 0, 2, 0 },
    { 1, 0, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 1, 1, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 0, 0, 0 },
    { 1, 2, 0 },
    { 0, 2, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 0, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 1, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 1, 2, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};

/*
================
player_info

Turns the heads of a quarter of the players, a new quarter with each step of intelligence_cycle: they look at the ball when their action lets them,
and straight ahead otherwise. Then notes for their team how far back its last man stands, which the offside rule needs; the goalkeeper doesn't
count, and neither does anybody beside the pitch.
================
*/
void player_info(void)
{
    short count;
    short from;
    short to;
    short last_man;
    short loop;
    spinfo *item;

    switch (intelligence_cycle) {
    case 0:
        from = 0;
        to = 8;
        break;
    case 1:
        from = 16;
        to = 24;
        break;
    case 2:
        from = 8;
        to = 16;
        break;
    case 3:
        from = 24;
        to = 32;
        break;
    }

    find_player_with_ball();

    for (count = from; count < to; count++) {
        item = &sprite[count];

        if (item->disabled == 0) {
            item->bdir = FindDirection256(item->xpos, item->ypos, sprite[35].xpos, sprite[35].ypos);

            if (ActionData[item->action].HeadTurn) {
                PlayerLookatObject(count, 35, 16);
            } else {
                PlayerTurnHead(count, 0, 255);
            }
        }
    }

    team = from / 16;
    if (team == which_way) {
        last_man = 10000;
    } else {
        last_man = 0;
    }

    for (loop = 1; loop < 11; loop++) {
        count = position_swap_table[team][loop];

        if (team == which_way) {
            if (sprite[count].ypos < last_man && sprite[count].disabled == 0 &&
                    sprite[count].xpos < TOUCHLINE_RIGHT && sprite[count].xpos > TOUCHLINE_LEFT) {
                last_man = sprite[count].ypos;
            }
        } else {
            if (sprite[count].ypos > last_man && sprite[count].disabled == 0 &&
                    sprite[count].xpos < TOUCHLINE_RIGHT && sprite[count].xpos > TOUCHLINE_LEFT) {
                last_man = sprite[count].ypos;
            }
        }
    }

    last_defender[team] = last_man;
}

/*
================
player_actions

Moves all players on: each does what his action says. Before that it is drawn by lot which foot he can use this time and whether he can kick
straight, so that nobody is without both feet. A player who has been sent off is taken off the pitch here.
================
*/
void player_actions(void)
{
    short count;
    spinfo *item;

    all_in_position = 0;
    team = 0;

    for (count = 0; count < 32; count++) {
        item = &sprite[count];

        if (count == 16) {
            team = 1;
        }

        if (item->disabled == 0 && item->red_card_flag == 0 && item->yellow_card_flag < 2) {
            sprite_xpos = item->xpos;
            sprite_ypos = item->ypos;
            sprite_xpos_long = item->xpos_long;
            sprite_ypos_long = item->ypos_long;

            if (rand() % 3 < item->Right) {
                item->RightLogic = 1;
            } else {
                item->RightLogic = 0;
            }

            if (rand() % 3 < item->Left) {
                item->LeftLogic = 1;
            } else {
                item->LeftLogic = 0;
            }

            if (rand() % 3 < item->Centre) {
                item->CentreLogic = 1;
            } else {
                item->CentreLogic = 0;
            }

            if (item->LeftLogic + item->RightLogic == 0) {
                item->RightLogic = 1;
            }

            action_table[item->action](count);

            item->xpos_long = sprite_xpos_long;
            item->ypos_long = sprite_ypos_long;
            item->xpos = sprite_xpos_long / 65536;
            item->ypos = sprite_ypos_long / 65536;

            if (game_status == STATUS_GAME_IN_PROGRESS) {
                Register_Player(count);
            }
        } else if ((item->disabled || item->yellow_card_flag >= 2 || item->red_card_flag) && referee_action == 0) {
            if (item->disabled == 0) {
                ManagerTactics();
            }
            item->xpos_long = 0;
            item->ypos_long = 0;
            item->xpos = 0;
            item->ypos = 0;
            item->action = ACTION_PLAYER_STANDING;
            item->disabled = 1;
            item->MotionNum = -1;
        }

        if (ball_with_keeper == count + 1 && item->disabled) {
            ball_with_keeper = 0;
        }
        if (ball_with_player == count + 1 && item->disabled) {
            ball_with_player = 0;
        }
    }
}

/*
================
unused

Does nothing. It stands in action_table[] for the actions that no player has.
================
*/
void unused(short player)
{
}

/*
================
player_standing

The player stands and turns to the ball. Every 16 frames he thinks about where he should be. A goalkeeper goes back to his own action.
================
*/
void player_standing(short player)
{
    spinfo *item;

    item = &sprite[player];

    if ((player == position_swap_table[0][0] || player == position_swap_table[1][0]) && game_status != STATUS_ACTIVATE_REFEREE) {
        item->action = ACTION_KEEPER_WATCHING_GAME;
        return;
    }

    item->timer++;
    if (item->timer % 16 == 0) {
        if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000)) {
            ShouldIStayOrShouldIGo(player, 1);
            return;
        }
        ShouldIStayOrShouldIGo(player, 0);
    }

    if (abs(item->dir - item->bdir) < 16 || abs(item->dir - item->bdir) > 240) {
        TurnToPoint(player, item->bdir, 0);
        AnimationLoop(player, 0, 1, 0);
    } else {
        TurnToPoint(player, item->bdir, 0);
        AnimationLoop(player, 0, 1, 0);
    }
}

/*
================
player_tactical

The player goes to the place that his team's tactic gives him: backwards when it is near and right behind him, otherwise running, and slower the
nearer he is
================
*/
void player_tactical(short player)
{
    short dist;
    short direction;
    short speed;    // our name
    spinfo *item;

    item = &sprite[player];

    dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000);
    if (dist > 5) {
        item->timer++;
        if (item->timer % 16 == 0) {
            ShouldIStayOrShouldIGo(player, 1);
            if (item->action == ACTION_PLAYER_RUNNING_TO_BALL) {
                return;
            }
        }

        all_in_position++;
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);

        if ((abs(item->dir - ((direction + 128) & 0xFF)) < 16 || abs(item->dir - ((direction + 128) & 0xFF)) > 240) && dist < 125) {
            AnimationLoop(player, 9, 1, 0);
            MovementWithDirection(player, 100, direction, 1);
        } else {
            TurnToPoint(player, direction, 0);
            if (dist > 32) {
                AnimationLoop(player, 7, 1, 0);
                Movement(player, 125, 1);
            } else if (dist > 16) {
                AnimationLoop(player, 6, 1, 0);
                Movement(player, 64, 1);
            } else {
                speed = dist * 100 / 16;
                speed = speed * 64 / 100;
                AnimationLoop(player, 6, 1, 0);
                Movement(player, speed, 1);
            }
        }
    } else {
        NewAction(player, ACTION_PLAYER_STANDING);
    }
}

/*
================
player_running_to_ball

The player runs after the ball. With the ball at his foot he dribbles; otherwise he thinks about whether to stay and whether to head it, and then
runs to where the ball will be, or defends while an opponent has it.
================
*/
void player_running_to_ball(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (ball_with_keeper || game_status >= STATUS_WAIT_FOR_THROW || game_status == STATUS_WAIT_FOR_FOUL) {
        player_tactical(player);
        return;
    }

    if (item->poss || (item->kicked && possession == team)) {
        DribbleToPoint(player);
        if (item->action != ACTION_PLAYER_RUNNING_TO_BALL) {
            return;
        }
    } else {
        ShouldIStayOrShouldIGo(player, 1);
        if (item->action != ACTION_PLAYER_RUNNING_TO_BALL) {
            return;
        }

        HeadingDecisions(player);
        if (item->action != ACTION_PLAYER_RUNNING_TO_BALL) {
            return;
        }

        if (possession == team || (ball_dir == 256 && sprite[controlled_player[team ^ 1]].realdist >= 10)) {
            RunToPoint(player, predicted_xpos_close, predicted_ypos_close, 0);
        } else {
            RunToDefend(player);
            item->WorkRate++;
        }
    }

    item->GroundCovered++;

}

/*
================
player_foot_on_ball

The player stands with his foot on the ball and decides what to do with it: pass to somebody or into space, low or high, cross, hit it anywhere in
a panic, or push it on and dribble. The longer he waits, the sooner he panics. Without the ball he goes back to his place.
================
*/
void player_foot_on_ball(short player)
{
    short direction;
    short pass;
    short dribble_ease;
    short def_dribble;
    short distance;
    short facing;    // our name
    spinfo *item;
    static short panic = 0;

    item = &sprite[player];

    if (item->Struck == 0) {
        panic = 0;
    }

    item->facing = FindIdealDirection(player, 0, team);

    item->Info++;
    if (item->poss) {
        if (Animation(player, 18, 5, 4) == 0) {
            return;
        }

        CentreBall(player);

        if (item->MotionFrame < 2) {
            return;
        }

        item->frame -= 5;

        if (SafeToStop(player) == 0 || item->Info > 200) {
            pass = CheckForPass(player, 1);
            if (pass != -3) {
                if (pass < 0) {
                    SetUpPass(player, pass, 0, 0);
                    return;
                }
                SetUpPass(player, pass, sprite[pass].xpos, sprite[pass].ypos);
                return;
            }

            pass = CheckForSpacePass(player, 0);
            if (pass != -3) {
                SetUpSpacePass(player, pass);
                return;
            }

            pass = CheckForHighPass(player);
            if (pass != -3) {
                SetUpHighPass(player, pass);
                return;
            }

            pass = CheckForHighSpacePass(player);
            if (pass != -3) {
                SetUpHighSpacePass(player, pass);
                return;
            }

            if (SafeToDribble(player, item->facing, &distance) < 0 || item->Info > 50) {
                if (goal_distance > 1600 && item->Position < 5) {
                    SetUpPanic(player, item->dir);
                    return;
                }

                if (GetRandOf(item->Intelligence, 100) < GetStatMutate(player, item->Intelligence) || panic) {
                    if (GetRandOf(item->Intelligence, 100) < GetStatMutate(player, item->Intelligence)) {
                        SetUpCross(player, -1, 0, 0, -1);
                        return;
                    }
                    item->facing = FindIdealDirection(player, 1, team);
                    SetUpPanic(player, item->facing);
                    return;
                }

                if (item->Struck == 0) {
                    item->Hesitated++;
                    item->Struck++;
                    panic++;
                }
            }
        }

        if (panic > 60 || item->Info > 200) {
            item->facing = FindIdealDirection(player, 1, team);
            SetUpPanic(player, item->facing);
            return;
        }

        direction = SafeToDribble(player, item->facing, &distance);

        def_dribble = goal_distance / 5;
        def_dribble -= 200;
        if (def_dribble < 0) {
            def_dribble = 0;
        }

        facing = item->facing;
        dribble_ease = abs(direction - facing);
        if (dribble_ease > 128) {
            dribble_ease = 256 - dribble_ease;
        }

        dribble_ease += def_dribble / 2;
        dribble_ease *= 2;

        if (dribble_ease > 128 && item->dir == direction) {
            if (abs(facing - direction) < 128) {
                NewAction(player, ACTION_STOP_BALL_PUSH);
                item->frame = 1;
            }
        } else {
            TurnToPoint(player, facing, 0);

        }
    } else {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
stop_ball_push

The player who has stopped the ball pushes it on in the direction in which he can dribble best, once he has turned that way. After 50 frames, or
when he has lost the ball, he goes back to his place.
================
*/
void stop_ball_push(short player)
{
    short distance;
    short ideal_direction;
    short direction;    // our name
    spinfo *item;
    static short panic;

    item = &sprite[player];

    if (item->Info == 0) {
        panic = 0;
        item->Info++;
    }

    panic++;
    ideal_direction = FindIdealDirection(player, 0, team);

    if (item->MotionFrame < 1) {
        item->MotionFrame = 1;
    }

    if (item->timer == 0) {
        direction = SafeToDribble(player, ideal_direction, &distance);
        if (direction >= 0) {
            item->facing = direction;
        }
    } else {
        item->timer++;
        if (item->timer > 30) {
            item->timer = 0;
        }
    }

    if (item->dir == item->facing || item->kicked) {
        if (item->poss || item->kicked) {
            if (Animation(player, 18, 5, 4) == 0) {
                return;
            }
            if (sprite[player].MotionFrame > 13 && item->Struck == 0) {
                PushVelocity(item->dir, player, 2);
            }
            item->kicked = 2;
        } else {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    } else {
        TurnToPoint(player, item->facing, 0);
        if (possession != team || item->poss == 0) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    }

    if (panic > 50) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_ball_stop_turn_left

The player turns to the left with the ball at his feet, one step of his direction in each frame, until he faces where he wants to go
================
*/
void player_ball_stop_turn_left(short player)
{
    spinfo *item;

    item = &sprite[player];

    CentreBall(player);
    Animation(player, 0, 1, ACTION_PLAYER_FOOT_ON_BALL);
    if (item->action == ACTION_PLAYER_FOOT_ON_BALL) {
        item->frame = 1;
    }
    if (item->dir != item->facing) {
        item->dir = (item->dir - 1) & 0xFF;
    }
}

/*
================
player_ball_stop_turn_right

The player turns to the right with the ball at his feet, one step of his direction in each frame, until he faces where he wants to go
================
*/
void player_ball_stop_turn_right(short player)
{
    spinfo *item;

    item = &sprite[player];

    CentreBall(player);
    Animation(player, 0, 1, ACTION_PLAYER_FOOT_ON_BALL);
    if (item->action == ACTION_PLAYER_FOOT_ON_BALL) {
        item->frame = 1;
    }
    if (item->dir != item->facing) {
        item->dir = (item->dir + 1) & 0xFF;
    }
}

/*
================
player_run_foot_on_ball

The running player stops the ball with his foot. Without the ball he goes back to his place.
================
*/
void player_run_foot_on_ball(short player)
{
    spinfo *item;

    item = &sprite[player];

    item->facing = FindIdealDirection(player, 0, team);

    if (item->poss) {
        Animation(player, 17, 5, ACTION_PLAYER_FOOT_ON_BALL);
        if (item->MotionFrame >= 16) {
            CentreBall(player);
        }
        if (item->action == ACTION_PLAYER_FOOT_ON_BALL) {
            item->frame = 1;
        }
    } else {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribbled

The player runs on after the ball that he has just pushed on, and again as long as nobody else has touched it
================
*/
void player_dribbled(short player)
{
    spinfo *item;

    item = &sprite[player];

    Movement(player, 125, 4);

    if (Animation(player, 7, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        if (player_last_touch == player) {
            NewAction(player, ACTION_PLAYER_DRIBBLED);
        } else {
            item->frame = 0;
        }
    }
}

/*
================
player_kicked

The player shoots at shot_destx, shot_desty. When his foot reaches the ball it flies off, the harder the stronger he is and the better he shoots,
and the shot counts for the statistics when the goal is less than 36 yards away.
================
*/
void player_kicked(short player)
{
    short ideal;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);

    if (item->Info == 0) {
        if (Animation(player, 34, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 37, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (((item->MotionFrame > 27 && item->MotionFrame < 37 && item->Info == 0) ||
            (item->MotionFrame > 26 && item->MotionFrame < 36 && item->Info == 1)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 2 + 120 + item->Shooting / 2, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = rand() % (GetStatMutate(player, sprite[player].Intelligence) + 1) * 256 + 0x8000;
        } else {
            FindIdealDirection(player, 1, team);
            if (GetRandOf(item->Shooting, 100) < item->Shooting) {
                ideal = YARD_SCALE * 25 - goal_distance;
                if (ideal < 0) {
                    ideal = 0;
                }
                ideal *= 50;
                zvball = 0x1D000 - ideal - rand() % (GetStatMutate(player, item->Intelligence) + 1) * 512;
            } else if (goal_distance <= YARD_SCALE * 40) {
                zvball = 0x1D000 - rand() % (GetStatMutate(player, item->Intelligence) + 100) * 256;
            } else {
                zvball = rand() % (GetStatMutate(player, item->Intelligence) + 100) * 256 + 0x1D000;
                xvball = xvball * 60 / 100;
                yvball = yvball * 60 / 100;
            }
        }
        zvball = zvball * 10;

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_passed

The player passes the ball to pass_destx, pass_desty. How hard and how high it goes depends on the distance and on the kind of pass, which stands in
his Info: 2 is a high one. When his foot reaches the ball the pass counts for the statistics, and pass_to, if there is somebody, goes to receive it.
================
*/
void player_passed(short player)
{
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty), 0);

    if (item->Info == 2) {
        if (Animation(player, 22, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 19, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (((item->MotionFrame > 15 && item->MotionFrame < 25 && item->Info != 2) ||
            (item->MotionFrame > 30 && item->MotionFrame < 40 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 120 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 140 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0xA000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_crossed_left

The player crosses the ball with his left foot. Info says how: 0 standing, 1 running, 2 sprinting, and the faster he is, the longer he slides on
with the ball. The cross curls and goes high, or low when the receiver is bad with his head or a clever player finds him in front of the goal.
================
*/
void player_crossed_left(short player)
{
    short low = 0;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 31, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else if (item->Info == 1) {
        if (Animation(player, 32, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 29) {
            item->timer += 2;
            if (item->timer < 125) {
                Movement(player, 125 - item->timer, -10);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 33, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 23) {
            item->timer += 3;
            if (item->timer < 160) {
                Movement(player, 160 - item->timer, -20);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 24 && item->MotionFrame < 34 && item->Info == 0) ||
            (item->MotionFrame > 28 && item->MotionFrame < 38 && item->Info == 1) ||
            (item->MotionFrame > 22 && item->MotionFrame < 32 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        if (pass_distance * 2 > 2100) {
            pass_distance = 1050;
        }

        curl_z = 0;
        curl_y = 0;
        curl_x = 0;

        if (sprite[player].dir >= 64 && sprite[player].dir <= 192) {
            curl_y = -6000;
        } else {
            curl_y = 6000;
        }

        if (item->Info == 0) {
            curl_timer = 10;
        } else if (item->Info == 1) {
            curl_timer = 20;
        } else {
            curl_timer = 30;
        }

        if (sprite_ypos > CENTRELINE_Y) {
            if (GOALLINE_BOTTOM - sprite_ypos < curl_timer * 2) {
                curl_timer = (GOALLINE_BOTTOM - sprite_ypos) / 2;
            }
        } else {
            if (sprite_ypos - GOALLINE_TOP < curl_timer * 2) {
                curl_timer = (sprite_ypos - GOALLINE_TOP) / 2;
            }
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            if (rand() % 100 > sprite[pass_to].Heading) {
                low = 1;
            } else if (pass_desty < PENALTY_AREA_BOTTOM && pass_desty > PENALTY_AREA_TOP) {
                low = GetRandOf(item->Intelligence, 100) < GetStatMutate(player, item->Intelligence);
            }
        }

        if (low == 0) {
            pass_desty -= curl_y * curl_timer / 1500;

            if (GetRandOf(item->Passing, 100) < item->Passing) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 70 + 0x14000, 2500 - pass_distance * 2);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * (rand() % 70 + 20) + 0x1A000, 2500 - pass_distance * 2);
            }

            if (rand() % 5 == 0) {
                zvball -= rand() % 50 * 5120;
            }
        } else {
            curl_y = 0;
            curl_timer = 0;

            if (pass_desty < PENALTY_AREA_BOTTOM && pass_desty > PENALTY_AREA_TOP) {
                if (pass_desty < CENTRELINE_Y) {
                    pass_desty -= rand() % 75 + 150;
                } else {
                    pass_desty += rand() % 75 + 150;
                }
                ball_to_point(pass_destx, pass_desty, pass_distance * 90 + 0x4000 + rand() % 4 * 4096, 3100 - pass_distance * 28 / 10);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * (rand() % 70 + 20) + 0xD000 + rand() % 4 * 4096, 3100 - pass_distance * 3);
            }
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        player_crossed_to = pass_to;
        player_that_crossed = player;

        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
        team_crosses[team]++;
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_crossed_right

The player crosses the ball with his right foot. Info says how: 0 standing, 1 running, 2 sprinting, and the faster he is, the longer he slides on
with the ball. The cross curls and goes high, or low when the receiver is bad with his head or a clever player finds him in front of the goal.
================
*/
void player_crossed_right(short player)
{
    short low = 0;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 28, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else if (item->Info == 1) {
        if (Animation(player, 29, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 12) {
            item->timer += 5;
            if (item->timer < 125) {
                Movement(player, 125 - item->timer, -10);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 30, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 12) {
            item->timer += 6;
            if (item->timer < 160) {
                Movement(player, 160 - item->timer, -20);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 12 && item->MotionFrame < 22 && item->Info == 0) ||
            (item->MotionFrame > 11 && item->MotionFrame < 21 && item->Info == 1) ||
            (item->MotionFrame > 11 && item->MotionFrame < 21 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        if (pass_distance * 2 > 2100) {
            pass_distance = 1050;
        }

        curl_z = 0;
        curl_y = 0;
        curl_x = 0;

        if (sprite[player].dir >= 64 && sprite[player].dir <= 192) {
            curl_y = -6000;
        } else {
            curl_y = 6000;
        }

        if (item->Info == 0) {
            curl_timer = 10;
        } else if (item->Info == 1) {
            curl_timer = 20;
        } else {
            curl_timer = 30;
        }

        if (sprite_ypos > CENTRELINE_Y) {
            if (GOALLINE_BOTTOM - sprite_ypos < curl_timer * 2) {
                curl_timer = (GOALLINE_BOTTOM - sprite_ypos) / 2;
            }
        } else {
            if (sprite_ypos - GOALLINE_TOP < curl_timer * 2) {
                curl_timer = (sprite_ypos - GOALLINE_TOP) / 2;
            }
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            if (rand() % 100 > sprite[pass_to].Heading) {
                low = 1;
            } else if (pass_desty < PENALTY_AREA_BOTTOM && pass_desty > PENALTY_AREA_TOP) {
                low = GetRandOf(item->Intelligence, 100) < GetStatMutate(player, item->Intelligence);
            }
        }

        if (low == 0) {
            pass_desty -= curl_y * curl_timer / 1500;

            if (GetRandOf(item->Passing, 100) < item->Passing) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 70 + 0x14000, 2500 - pass_distance * 2);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * (rand() % 70 + 20) + 0x1A000, 2500 - pass_distance * 2);
            }

            if (rand() % 5 == 0) {
                zvball -= rand() % 50 * 5120;
            }
        } else {
            curl_y = 0;
            curl_timer = 0;

            if (pass_desty < PENALTY_AREA_BOTTOM && pass_desty > PENALTY_AREA_TOP) {
                if (pass_desty < CENTRELINE_Y) {
                    pass_desty -= rand() % 75 + 150;
                } else {
                    pass_desty += rand() % 75 + 150;
                }
                ball_to_point(pass_destx, pass_desty, pass_distance * 90 + 0x4000 + rand() % 4 * 4096, 3100 - pass_distance * 28 / 10);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * (rand() % 70 + 20) + 0xD000, 3100 - pass_distance * 3);
            }
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        player_crossed_to = pass_to;
        player_that_crossed = player;

        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
        team_crosses[team]++;
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_cornerkicking

The player stands at the corner with the ball and looks for somebody to kick it to: a player on the pitch, near the goal line and not more than 45
yards away, by preference one who comes short. The chosen one calls for the ball and the marker shows him, and after a while the kicker steps back.
================
*/
void player_cornerkicking(short player)
{
    short illegal;
    short attempts;
    spinfo *item;
    static short target_no;
    static short in_progress;

    item = &sprite[player];

    if (sprite[36].frame != 13) {
        powerval = 0;
        sprite[36].frame = 13;
        target_no = rand() % 10;
        in_progress = 0;
        possession = team;
    }

    if (in_progress == 0) {
        attempts = rand() % 5 + 5;
        while (attempts) {
            attempts--;
            target_no++;
            if (target_no > 9) {
                target_no = 0;
            }

            if (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 45 ||
                    sprite[nearest_order[team][target_no]].ypos < GOALLINE_TOP ||
                    sprite[nearest_order[team][target_no]].ypos > GOALLINE_BOTTOM ||
                    sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT ||
                    sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT ||
                    (sprite[nearest_order[team][target_no]].ypos > PENALTY_AREA_TOP &&
                    sprite[nearest_order[team][target_no]].ypos < PENALTY_AREA_BOTTOM) ||
                    sprite[nearest_order[team][target_no]].disabled || nearest_order[team][target_no] == player) {
                illegal = 1;
            } else {
                marker_selected = nearest_order[team][target_no];
                if (rand() % 3 == 0) {
                    if (sprite[marker_selected].action == ACTION_PLAYER_RUN_SHORT) {
                        attempts = 0;
                    }
                }
                illegal = 0;
            }
        }

        if (illegal) {
            attempts = 10;
            while (attempts) {
                attempts--;
                target_no++;
                if (target_no > 9) {
                    target_no = 0;
                }

                if (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 45 ||
                        sprite[nearest_order[team][target_no]].ypos < GOALLINE_TOP ||
                        sprite[nearest_order[team][target_no]].ypos > GOALLINE_BOTTOM ||
                        sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT ||
                        sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT ||
                        (sprite[nearest_order[team][target_no]].ypos > PENALTY_AREA_TOP &&
                        sprite[nearest_order[team][target_no]].ypos < PENALTY_AREA_BOTTOM) ||
                        sprite[nearest_order[team][target_no]].disabled || nearest_order[team][target_no] == player) {
                    illegal = 1;
                } else {
                    marker_selected = nearest_order[team][target_no];
                    illegal = 0;
                    attempts = 0;
                }
            }

            if (illegal) {
                target_no = -1;
            }
        }

        if (marker_selected != -1) {
            if (sprite[marker_selected].action != ACTION_PLAYER_CALLING && sprite[marker_selected].action != ACTION_PLAYER_RUN_SHORT) {
                sprite[marker_selected].saction = sprite[marker_selected].action;
                NewAction(marker_selected, ACTION_PLAYER_CALLING);
            }
            sprite[36].xpos = sprite[marker_selected].xpos;
            marker_x = sprite[36].xpos;
            sprite[36].ypos = sprite[marker_selected].ypos;
            marker_y = sprite[36].ypos;
        }

        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        in_progress = rand() % 50 + 80;
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        LookInDirection(player, sprite[player].dir);
    } else {
        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);

        in_progress--;
        if (in_progress > 1) {
            return;
        }

        NewAction(player, ACTION_CORNER_WALK_BACK);
        pass_destx = sprite[36].xpos;
        pass_desty = sprite[36].ypos;
        pass_to = marker_selected;
        scroll_target = 35;
        sprite[36].ypos = OFF_SCREEN;
        sprite[36].frame = 12;
    }
}

/*
================
player_collecting_throw

The player runs to the place of the throw-in and picks up the ball there, which lies ready at the touchline
================
*/
void player_collecting_throw(short player)
{
    spinfo *item;

    item = &sprite[player];

    predicted_xpos = throw_in_x;
    predicted_ypos = throw_in_y;

    if (AmIThere(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y, 10000) == 0) {
        sprite_xpos_long = throw_in_x << 16;
        sprite_ypos_long = throw_in_y << 16;
        sprite_xpos = throw_in_x;
        sprite_ypos = throw_in_y;
        NewAction(player, ACTION_PLAYER_THROWING);
        sprite[36].ypos = throw_in_y;
        sprite[36].frame = 12;
        sprite[35].xpos = sprite_xpos;
        sprite[35].ypos = sprite_ypos;
        scroll_target = 35;
        clear_possession(player);
        ball_with_player = player + 1;
    } else {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y);
        RunToPoint(player, throw_in_x, throw_in_y, 0);
        sprite[35].xpos = throw_in_x;
        sprite[35].ypos = throw_in_y;
        possession = team;
        zball = 0;
    }
}

/*
================
player_collecting_corner

The player runs to the corner, where the ball lies ready, and gets ready to kick it
================
*/
void player_collecting_corner(short player)
{
    spinfo *item;

    item = &sprite[player];

    sprite[35].xpos = corner_x;
    sprite[35].ypos = corner_y;

    if (check_proximity(corner_x, corner_y, 9, 1000) == 0) {
        NewAction(player, ACTION_PLAYER_CORNERKICKING);
        return;
    }

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, corner_x, corner_y);
    RunToPoint(player, corner_x, corner_y, 0);
}

/*
================
player_collecting_goal

Ends the wait for the ball in the goal: the player goes on as a goalkeeper who watches the game, and the next half is prepared
================
*/
void player_collecting_goal(short player)
{
    NewAction(player, ACTION_KEEPER_WATCHING_GAME);
    game_status = STATUS_ACTIVATE_HALF_2;
    game_timer = 100;
}

/*
================
player_collecting_kickoff

The player walks to his place for the kickoff. From the tunnel he comes straight onto the pitch first.
================
*/
void player_collecting_kickoff(short player)
{
    spinfo *item;

    item = &sprite[player];

    sprite[35].xpos = CENTRELINE_X;
    sprite[35].ypos = CENTRELINE_Y;

    if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000) == 0) {
        NewAction(player, ACTION_PLAYER_STANDING);
        LookInDirection(player, item->dir);
        return;
    }

    if (sprite_xpos > TUNNELX) {
        RunToPoint(player, item->targetx, item->targety, 1);
        return;
    }

    RunToPoint(player, item->targetx, sprite_ypos, 1);
    item->frame = -1;
}

/*
================
player_kickoff_wait

The player who takes the kickoff stands beside the ball on the centre spot, on the far side from the receiver, and looks at it
================
*/
void player_kickoff_wait(short player)
{
    spinfo *item;

    item = &sprite[player];

    item->dir = item->bdir;
    if (sprite[kickoff_receiver].xpos >= CENTRELINE_X) {
        sprite_xpos = CENTRELINE_X - 8;
    } else {
        sprite_xpos = CENTRELINE_X + 8;
    }
    sprite_xpos_long = sprite_xpos << 16;

    LookInDirection(player, item->dir);
    zero_the_ball();
    sprite[player].inertia = 0;
    sprite[35].xpos = CENTRELINE_X;
    sprite[35].ypos = CENTRELINE_Y;
}

/*
================
player_kickoff_receive

The two players of the kickoff take their places on the two sides of the centre spot. When they have stood there for ten frames, the kickoff can begin.
================
*/
void player_kickoff_receive(short player)
{
    spinfo *item;
    static short ko_timer = 0;

    item = &sprite[player];

    sprite[kickoff_taker].targety = CENTRELINE_Y;
    if (item->xpos < CENTRELINE_X) {
        sprite[kickoff_taker].targetx = CENTRELINE_X + KICKOFF_DISTANCE;
    } else {
        sprite[kickoff_taker].targetx = CENTRELINE_X - KICKOFF_DISTANCE;
    }

    if (game_status == STATUS_WAIT_FOR_KICKOFF) {
        return;
    }

    item->targety = CENTRELINE_Y;
    if (sprite_xpos < CENTRELINE_X) {
        item->targetx = CENTRELINE_X - KICKOFF_DISTANCE;
    } else {
        item->targetx = CENTRELINE_X + KICKOFF_DISTANCE;
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000)) {
        RunToPoint(player, item->targetx, item->targety, 1);
    } else if (game_status == STATUS_WAITING_FOR_KICKOFF && ko_timer < 10) {
        LookInDirection(player, item->bdir);
        ko_timer++;
    } else {
        game_status = STATUS_WAIT_FOR_KICKOFF;
        game_timer = 0;
        ko_timer = 0;
        if (player == kickoff_receiver) {
            LookInDirection(player, item->bdir);
        } else {
            NewAction(player, ACTION_PLAYER_STANDING);
        }
    }
}

/*
================
player_kickoff_pass

The kickoff: the player waits beside the ball for ten frames, runs to it when both goalkeepers are in place, and passes it to the receiver, and the
game is under way
================
*/
void player_kickoff_pass(short player)
{
    short count;
    spinfo *item;
    static short timeout = 0;

    item = &sprite[player];

    timeout++;
    scroll_target = 35;

    if (timeout < 10) {
        item->targety = CENTRELINE_Y;
        if (sprite[kickoff_receiver].xpos > CENTRELINE_X) {
            item->targetx = CENTRELINE_X - KICKOFF_DISTANCE;
        } else {
            item->targetx = CENTRELINE_X + KICKOFF_DISTANCE;
        }

        if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000)) {
            RunToPoint(player, item->targetx, item->targety, 1);
        }

        // BUG: these two loops are for the players of both teams, but each round tests the kicker
        for (count = 0; count < 16; count++) {
            if (which_way == 0) {
                if (item->ypos > CENTRELINE_Y + 20 && item->disabled == 0) {
                    old_block[0] = rand() % 60;
                    old_block[1] = rand() % 60;
                    return;
                }
            } else {
                if (item->ypos < CENTRELINE_Y - 20 && item->disabled == 0) {
                    old_block[0] = rand() % 60;
                    old_block[1] = rand() % 60;
                    return;
                }
            }
        }

        for (count = 16; count < 32; count++) {
            if (which_way) {
                if (item->ypos > CENTRELINE_Y + 20 && item->disabled == 0) {
                    old_block[0] = rand() % 60;
                    old_block[1] = rand() % 60;
                    return;
                }
            } else {
                if (item->ypos < CENTRELINE_Y - 20 && item->disabled == 0) {
                    old_block[0] = rand() % 60;
                    old_block[1] = rand() % 60;
                    return;
                }
            }
        }
        return;
    }

    if (sprite[position_swap_table[0][0]].xpos < GOALPOST_RIGHT && sprite[position_swap_table[1][0]].xpos < GOALPOST_RIGHT) {
        if (timeout < 500) {
            LookInDirection(player, item->bdir);
        }

        if (AmIThere(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 10000)) {
            RunToPoint(player, sprite[35].xpos, sprite[35].ypos, 1);
            timeout = 500;
        } else {
            if (team == which_way) {
                pass_desty = sprite[kickoff_receiver].ypos + 4;
            } else {
                pass_desty = sprite[kickoff_receiver].ypos - 4;
            }
            pass_destx = sprite[kickoff_receiver].xpos;
            pass_to = kickoff_receiver;
            player_passed_to = kickoff_receiver;
            player_last_touch = player;

            timeout = 0;
            game_status = STATUS_GAME_IN_PROGRESS;
            controlled_player[team ^ 1] = nearest_order[team ^ 1][0];
            game_timer = 0;
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[kickoff_receiver].xpos, sprite[kickoff_receiver].ypos);

            SetUpPass(player, kickoff_receiver, pass_destx, pass_desty);
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);

            clock_initialised++;
            controlled_player[team] = kickoff_receiver;
            kickoff_taker = 0;
        }
    } else {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[kickoff_receiver].targetx, sprite[kickoff_receiver].targety);
    }
}

/*
================
player_receiving

The player runs to the place where the pass to him will arrive, and waits there for the ball or comes to meet it when it falls short. He runs after
the ball like anybody else once somebody has it or it doesn't come his way.
================
*/
void player_receiving(short player)
{
    short dist;
    short direction;
    short reverse;
    short angle;
    spinfo *item;

    item = &sprite[player];

    HeadingDecisions(player);

    if (game_status >= STATUS_WAIT_FOR_THROW) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }

    if (item->action == ACTION_PLAYER_RECEIVING) {
        if (item->poss || possession != team || (ball_speed < 5 && ball_speed) ||
                (ball_speed && (abs(item->bdir - ball_dir) < 32 || abs(item->bdir - ball_dir) > 224))) {
            NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
            return;
        }

        dist = AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000);
        if (dist > 5) {
            all_in_position++;
            item->timer = 1;
            direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
            reverse = (direction + 128) & 0xFF;

            if ((abs(item->dir - reverse) < 8 || abs(item->dir - reverse) > 248) && dist < 125) {
                AnimationLoop(player, 9, 1, 0);
                MovementWithDirection(player, 100, direction, 1);
            } else {
                angle = abs(ball_dir - reverse);
                if (angle > 128) {
                    angle = 256 - angle;
                }
                if (angle < 32) {
                    direction = FindDirection256(sprite_xpos, sprite_ypos, predicted_xpos_close, predicted_ypos_close);
                }

                TurnToPoint(player, direction, 0);
                angle = abs(direction - item->dir);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (dist > 32 && angle < 32) {
                    AnimationLoop(player, 8, 1, 0);
                    Movement(player, 160, 8);
                } else if (dist > 16 && angle < 48) {
                    AnimationLoop(player, 7, 1, 0);
                    Movement(player, 125, 4);
                } else {
                    AnimationLoop(player, 6, 1, 0);
                    Movement(player, 64, 1);
                }
            }
        } else {
            reverse = (ball_dir + 128) & 0xFF;
            item->bdir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

            if ((zvball < 0 && zball < 70 && ball_speed * 20 < item->bdist) || item->Struck) {
                item->Struck = 1;
                TurnToPoint(player, item->bdir, 0);
                AnimationLoop(player, 7, 1, 0);
                MovementWithDirection(player, 125, item->bdir, 1);
                item->ActionY = sprite_ypos_long / 65536;
                item->ActionX = sprite_xpos_long / 65536;
            } else if (abs(reverse - item->bdir) > 8) {
                if (ball_dir != 256) {
                    NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
                }
            } else {
                angle = abs(item->bdir - item->dir);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 32) {
                    TurnToPoint(player, item->bdir, 0);
                }
                if (angle < 4) {
                    AnimationLoop(player, 7, 1, 0);
                    MovementWithDirection(player, 125, item->bdir, 1);
                } else {
                    if (item->timer == 1) {
                        item->frame = 0;
                        item->timer = 0;
                    }
                    Animation(player, 1, 1, ACTION_PLAYER_RUNNING_TO_BALL);
                    if (item->frame > 30) {
                        item->frame = 30;
                    }
                }
            }
        }
    }
}

/*
================
player_leaving

The player walks to the tunnel, through which everybody leaves the pitch
================
*/
void player_leaving(short player)
{
    if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 10000)) {
        all_in_position++;
        RunToPoint(player, TUNNELX, TUNNELY, 1);
        return;
    }

    NewAction(player, ACTION_PLAYER_NEEDS_BATH);
}

/*
================
player_needs_bath

The player goes down the tunnel. One who has been sent off is out of the match when he arrives there.
================
*/
void player_needs_bath(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (AmIThere(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY, 10000)) {
        all_in_position++;
        RunToPoint(player, TUNNELX, TUNNELY, 1);
        return;
    }

    if (item->red_card_flag) {
        if (item->disabled == 0) {
            ManagerTactics();
        } else {
            item->disabled++;
        }
    }

    item->frame = -1;
}

/*
================
player_clean_tackle

The player goes for the ball with a fair tackle. When he reaches it, he hits it on in the direction in which he runs, and the opponent who had it
stumbles.
================
*/
void player_clean_tackle(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (sprite[player_last_touch].action != ACTION_PLAYER_FOOT_ON_BALL) {
        GetRandOf(item->Power, 100);
    }

    if (item->MotionFrame < 24 && CollisionDetection(player) == 0) {
        Movement(player, 96, -2);
    }

    if (Animation(player, 56, item->Struck + 1, ACTION_PLAYER_RUNNING_TO_BALL)) {
        FindDistance(sprite_xpos, sprite_ypos, sprite[player_last_touch].xpos, sprite[player_last_touch].ypos);
        // guess: the foul stood here, as in player_slide_tackle. That this test reads Hit is a guess too
        if (sprite[player_last_touch].Hit == 0) {
            // nothing under this test in the release
        }

        if (ball_with_keeper == 0 && item->realdist < 16 && item->Struck == 0 && zball < 70 &&
                (player_last_touch == player || sprite[player_last_touch].action < ACTION_PLAYER_LOLLYPOP1_RIGHT ||
                sprite[player_last_touch].action > ACTION_PLAYER_LOLLYPOP1_LEFT)) {
            AngleToCoords(item->dir, item->Power * 2048, 256);
            xvball += MoveX;
            yvball -= MoveY;
            zvball = 0xA0000;

            item->Struck = 1;
            if (game_status == STATUS_GAME_IN_PROGRESS && player_last_touch != player) {
                item->TacklesWon++;
                sprite[player_last_touch].GotTackled++;
                CheckForKeyTackle(player);
                NewAction(player_last_touch, ACTION_PLAYER_STUMBLE);
                sprite[player_last_touch].Hit++;
            }

            ball_kicked = 16;
            item->kicked = 16;
            sprite[player_last_touch].poss = 0;
            NewTouch(player);
            possession = team;
            last_team[team] = player;
        }
    }
}

/*
================
player_fallen_backwards

The player lies on his back and gets up again
================
*/
void player_fallen_backwards(short player)
{
    Animation(player, 62, 1, ACTION_PLAYER_RUNNING_TO_BALL);
}

/*
================
player_fallen_forwards

The player slides forwards over the grass, leaves a mark in it, and gets up again
================
*/
void player_fallen_forwards(short player)
{
    spinfo *item;
    static short skid = 0;

    item = &sprite[player];

    if (skid == 0) {
        PlaceSkid(sprite_xpos, sprite_ypos, 100, item->dir);
        skid++;
    }

    if (Animation(player, 61, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        skid = 0;
    }
    Movement(player, 0, 2);
}

/*
================
player_backheeled

The player stands with his back to pass_destx, pass_desty and passes the ball there with his heel
================
*/
void player_backheeled(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, (FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty) + 128) & 0xFF, 0);

    if (Animation(player, 25, item->Struck * 3 + 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    if (item->MotionFrame > 21 && item->MotionFrame < 31 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        if (pass_distance * 2 > 2000) {
            pass_distance = 1000;
        }
        ball_to_point(pass_destx, pass_desty, pass_distance * 200 + 0x4000, 2400 - pass_distance * 2);

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            player_passed_to = pass_to;
            player_that_passed = player;
            player_that_assisted = player;
            item->Passes++;
            LogPass(player);
            pass_style = 0;
            item->PassesTo[sprite[pass_to].Shirt - 1]++;
            assisted_timer = 300;
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
throw_walk_back

The player steps back from the touchline with the ball in his hands for a long throw-in, until he is 65 units away. The player who will get the ball
comes to meet it.
================
*/
void throw_walk_back(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (marker_selected > 0) {
        NewAction(marker_selected, ACTION_PLAYER_RUNNING_TO_BALL);
        controlled_player[team] = marker_selected;
    }

    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    ball_with_player = player + 1;

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    AnimationLoop(player, 5, 1, 0);
    MovementWithDirection(player, 32, (item->dir + 128) & 0xFF, 1);

    if (FindDistance(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y) > 65) {
        NewAction(player, ACTION_THROWING);
    }
}

/*
================
player_throw_back_short

The player steps back from the touchline with the ball in his hands for a short throw-in, until he is 20 units away. The player who will get the ball
comes to meet it.
================
*/
void player_throw_back_short(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (marker_selected > 0) {
        NewAction(marker_selected, ACTION_PLAYER_RUNNING_TO_BALL);
        controlled_player[team] = marker_selected;
    }

    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    ball_with_player = player + 1;

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    AnimationLoop(player, 5, 1, 0);
    MovementWithDirection(player, 32, (item->dir + 128) & 0xFF, 1);

    if (FindDistance(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y) > 20) {
        NewAction(player, ACTION_THROWING_SHORT);
    }
}

/*
================
throwing

The long throw-in: the player runs up and throws the ball over his head to pass_destx, pass_desty. The match goes on as soon as it leaves his hands,
and pass_to, if there is somebody, goes to receive it.
================
*/
void throwing(short player)
{
    long angle;    // our name
    spinfo *item;

    item = &sprite[player];

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    if (Animation(player, 44, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
        return;
    }

    if (item->MotionFrame < 72) {
        MovementWithDirection(player, 58, item->dir, 1);
        CentreBall(player);
        ball_with_player = player + 1;
    }

    if (item->MotionFrame >= 72 && item->Struck == 0) {
        item->Struck++;
        player_last_kick = 0;
        ball_with_player = 0;

        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, pass_destx, pass_desty);
        AngleToCoords(angle, (throw_velocity * 2867 + 0x38000) * 6 / 5, 256);
        xvball = MoveX;
        yvball = -MoveY;
        zvball = throw_height * 10240 + 0x50000;
        clear_offside_flags();
        zball = 140;
        item->kicked = 16;
        ball_kicked = 16;
        game_status = STATUS_GAME_IN_PROGRESS;

        if (pass_to >= 0) {
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
        }

        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }

        game_timer = 0;
        player_last_touch = player;
        last_team[team] = player;
    }
}

/*
================
throwing_short

The short throw-in, thrown higher and with fewer steps than the long one. The match goes on as soon as the ball leaves the player's hands.
================
*/
void throwing_short(short player)
{
    long angle;    // our name
    spinfo *item;

    item = &sprite[player];

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    if (Animation(player, 43, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
        return;
    }

    if (item->MotionFrame < 42) {
        MovementWithDirection(player, 32, item->dir, 1);
        CentreBall(player);
        ball_with_player = player + 1;
    }

    if (item->MotionFrame >= 42 && item->Struck == 0) {
        item->Struck++;
        player_last_kick = 0;
        ball_with_player = 0;

        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, pass_destx, pass_desty);
        AngleToCoords(angle, (throw_velocity * 2867 + 0x38000) * 6 / 5, 256);
        xvball = MoveX;
        yvball = -MoveY;
        zvball = throw_height * 15360 + 0x50000;
        clear_offside_flags();
        zball = 140;
        item->kicked = 16;
        ball_kicked = 16;
        game_status = STATUS_GAME_IN_PROGRESS;

        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }

        game_timer = 0;
        player_last_touch = player;
        last_team[team] = player;
    }
}

/*
================
spfk_walk_back

The player steps back from the ball for a free kick at the goal, waits a moment, and then runs up
================
*/
void spfk_walk_back(short player)
{
    spinfo *item;
    static short runup;

    item = &sprite[player];

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
        AnimationLoop(player, 4, 1, 0);
        MovementWithDirection(player, 36, (item->dir + 128) & 0xFF, 1);
        if (FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos) > 40) {
            runup = 1;
        }
    } else {
        runup++;
        if (runup < 20) {
            AnimationLoop(player, 0, 1, 0);
            return;
        }
        NewAction(player, ACTION_SPFK_TAKING);
    }
}

/*
================
fk_walk_back

The player steps back from the ball for a free kick to another player, waits a moment, and then runs up
================
*/
void fk_walk_back(short player)
{
    spinfo *item;
    static short runup;

    item = &sprite[player];

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        AnimationLoop(player, 4, 1, 0);
        MovementWithDirection(player, 36, (item->dir + 128) & 0xFF, 1);
        if (FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos) > 40) {
            runup = 1;
        }
    } else {
        runup++;
        if (runup < 30) {
            AnimationLoop(player, 0, 1, 0);
            return;
        }
        runup = 0;
        NewAction(player, ACTION_FK_TAKING);
    }
}

/*
================
corner_walk_back

The player steps back from the corner and then raises his arm for a signal
================
*/
void corner_walk_back(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (sprite[36].frame == 12) {
        sprite[36].frame = 13;
        scroll_target = 35;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, sprite_ypos);
    AnimationLoop(player, 4, 1, 0);
    MovementWithDirection(player, 36, (item->dir + 128) & 0xFF, 1);
    if (FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos) > 40) {
        NewAction(player, ACTION_CORNER_SIGNALLING);
        item->saction = ACTION_CORNER_RUNUP;
    }
}

/*
================
corner_runup

The player begins his run at the ball that lies in the corner
================
*/
void corner_runup(short player)
{
    NewAction(player, ACTION_CORNER_TAKING);
}

/*
================
corner_signalling

The player at the corner raises his arm and lowers it again, and then does what stands in his saction
================
*/
void corner_signalling(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->saction == ACTION_CORNER_SIGNALLING) {
        NewAction(player, ACTION_CORNER_RUNUP);
    }

    if (item->Struck == 0) {
        Animation(player, 2, 1, item->saction);
        if (item->frame + 1 >= ReturnNumMotionFrames(2)) {
            item->Struck++;
        }
    } else {
        Animation(player, 2, -1, item->saction);
    }
}

/*
================
corner_taking

The corner: the player runs up and kicks the ball, short when Info is set, otherwise high in front of the goal and with a curl. How well it succeeds
depends on the team's CornerSkills. The match goes on with the kick, and the player who is nearest to the place where the ball comes down gets it.
================
*/
void corner_taking(short player)
{
    long angle;    // our name
    long power;
    short do_it;
    int chance;    // our name
    int height;    // our name

    spinfo *item;

    item = &sprite[player];

    do_it = 0;
    if (item->Struck == 0) {
        ball_with_keeper = 0;
    }

    clear_offside_flags();

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    if (item->Info) {
        if (Animation(player, 19, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
            return;
        }
        if (item->MotionFrame >= 16 && item->Struck == 0) {
            do_it = 1;
        }
    } else {
        if (Animation(player, 38, 2, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
            return;
        }
        if (item->MotionFrame >= 22 && item->Struck == 0) {
            do_it = 1;
        }
    }

    if (do_it && item->Struck == 0) {
        player_last_kick = 0;
        marker_distance = FindDistance(sprite[35].xpos, sprite[35].ypos, pass_destx, pass_desty);

        curl_z = 0;
        curl_x = 0;
        curl_y = 0;

        if (item->Info == 0) {
            if (rand() & 1) {
                curl_y = -6000;
            } else {
                curl_y = 6000;
            }

            if (rand() % 200 < item->Deadball + item->Passing) {
                if (sprite_ypos > CENTRELINE_Y) {
                    if (GOALLINE_BOTTOM - sprite_ypos < curl_timer * 2) {
                        curl_timer = (GOALLINE_BOTTOM - sprite_ypos) / 2;
                    }
                } else {
                    if (sprite_ypos - GOALLINE_TOP < curl_timer * 2) {
                        curl_timer = (sprite_ypos - GOALLINE_TOP) / 2;
                    }
                }
            } else {
                curl_timer = 45;
            }

            if (GetRandOf(CornerSkills[team], 100) > CornerSkills[team]) {
                curl_timer = curl_timer * CornerSkills[team] / 100;
            }
            pass_desty -= curl_y / 2000 * curl_timer;
        }

        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, pass_destx, pass_desty);
        power = marker_distance * 1000;
        AngleToCoords(angle, power, 256);
        xvball = MoveX;
        yvball = -MoveY;

        chance = rand();
        height = marker_distance * 10;
        zvball = height * (128 - chance % 16) + 0xB4000;

        if (rand() % 100 > CornerSkills[team]) {
            zvball -= 0x82000;
        }
        if (item->Info) {
            zvball = 0x50000;
        }

        PredictBounce(100);
        pass_to = FindNearestToPoint(pass_destx, pass_desty, -1);

        corner_timer = 70;
        CornerTaker = player;
        item->CornerTaken++;
        item->Struck = 1;
        game_status = STATUS_GAME_IN_PROGRESS;
        game_timer = 0;
        IngameSFX(3);

        item->kicked = 16;
        ball_kicked = 16;
        player_last_touch = player;
        last_team[team] = player;
        player_that_deadball = player;
        player_deadball_to = pass_to;
        player_that_assisted = player;
        assisted_timer = 300;
    } else {
        item->bdir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);
        MovementWithDirection(player, 125, item->bdir, 1);
    }
}

/*
================
player_skipping

The player jumps over the legs of an opponent who goes for the ball, quicker when he is agile, and runs on
================
*/
void player_skipping(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    Movement(player, 180, 1);

    temp = rand() % 100 < item->Agility;
    temp++;
    if (Animation(player, 53, temp, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->frame = 0;
    }

    item->inertia = 2;
    if (item->action == ACTION_PLAYER_RUNNING_TO_BALL) {
        controlled_player[team] = player;
    }
}

/*
================
player_subbed_off

Does nothing
================
*/
void player_subbed_off(short player)
{
}

/*
================
player_subbed_on

Does nothing
================
*/
void player_subbed_on(short player)
{
}

/*
================
player_sub_reset

Does nothing
================
*/
void player_sub_reset(short player)
{
}

/*
================
player_jumping_chest

The player jumps to take the ball with his chest and tries to run to the place where he can reach it. When he gets it in the air, his Control decides
whether it falls at his feet or springs away.
================
*/
void player_jumping_chest(short player)
{
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);
    if (Animation(player, 47, 1, ACTION_PLAYER_STANDING) == 0) {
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

    if (item->Struck || item->Info < 33) {
        Animation(player, 47, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->zpos / 40 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 0 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        if (rand() % 100 < GetStatMutate(player, item->Control)) {
            AngleToCoords(item->dir, 0x10000, 256);
            item->ControlledBall++;
        } else {
            AngleToCoords(item->dir, 0x30000, 256);
            item->FailedToControl++;
        }

        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = chest_table[zball / 10] * 10;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_defensive_heading

The player jumps and heads the ball away, in the direction in which the team wants to go. How high he jumps and how he meets the ball depends on his
Heading. A ball above his head just drops down again.
================
*/
void player_defensive_heading(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 1, team);
    TurnToPoint(player, angle, 0);
    if (Animation(player, 46, 1, ACTION_PLAYER_STANDING) == 0) {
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
        Animation(player, 46, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 32 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;
        LogHeader(player);

        if (zball >= item->Heading / 2 + 138) {
            zvball = 0x20000;
        } else {
            AngleToCoords(item->dir, (ball_speed / 3 + 3) * 0xE000, 256);
            xvball = MoveX;
            yvball = -MoveY;
            if (zball >= 300) {
                zvball = defensive_header_table[300];    // BUG: the table ends in front of this entry
            } else {
                zvball = defensive_header_table[zball / 10];
            }
            zvball *= 3;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        CurlIntelligence(player, -1);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_power_heading

The player jumps and heads the ball at the goal with all his force. A ball above his head just drops down again. It counts as a shot either way.
================
*/
void player_power_heading(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
    TurnToPoint(player, angle, 0);
    if (Animation(player, 48, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    item->zpos = item->Heading * 50 / 25 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    item->zpos *= 2;
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 25) {
        Animation(player, 48, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 24 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;
        LogHeader(player);

        if (zball >= item->Heading / 2 + 138) {
            zvball = 0x20000;
        } else {
            AngleToCoords(item->dir, (ball_speed + 1) * 0x11000, 256);
            xvball = MoveX;
            yvball = -MoveY;
            if (zball >= 300) {
                zvball = power_header_table[300];    // BUG: the table ends in front of this entry
            } else {
                zvball = power_header_table[zball / 10];
            }
            zvball *= 3;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        item->Shots++;
        player_that_shot = player;
        LogShot(player);
        CurlIntelligence(player, shot_destx);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
    }
}

/*
================
player_downward_heading

The player jumps and heads the ball down at the goal. It counts as a shot.
================
*/
void player_downward_heading(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
    TurnToPoint(player, angle, 0);
    if (Animation(player, 50, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    item->zpos = item->Heading * 50 / 26 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 26) {
        Animation(player, 50, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 25 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(item->dir, (ball_speed + 1) * 0xE000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = down_header_table[300];    // BUG: the table ends in front of this entry
        } else {
            zvball = down_header_table[zball / 10];
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        LogHeader(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        item->Shots++;
        player_that_shot = player;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
    }
}

/*
================
player_chesting

The player takes the ball with his chest. His Control decides whether it falls at his feet or springs away.
================
*/
void player_chesting(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);
    if (Animation(player, 65, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 8, 140) == 0) {
        item->Struck = 1;
        NewTouch(player);

        if (rand() % 100 < GetStatMutate(player, item->Control)) {
            AngleToCoords(item->dir, 0x10000, 256);
            item->ControlledBall++;
        } else {
            AngleToCoords(item->dir, 0x30000, 256);
            item->FailedToControl++;
        }

        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = chest_table[zball / 10] * 10;
        }
    }
}

/*
================
player_overhead_kicking

The player turns his back to the goal and kicks the ball over his head at it, with a jump. It counts as a shot.
================
*/
void player_overhead_kicking(short player)
{
    short direction;
    short dist;
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 121, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    direction = (FindIdealDirection(player, 0, team) + 128) & 0xFF;
    if (goal_distance < YARD_SCALE * 25) {
        TurnToPoint(player, direction, 0);
    }

    item->zpos = item->Heading * 50 / 34 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 34) {
        Animation(player, 121, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 33 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords((item->dir + 128) & 0xFF, 0xA8000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = down_header_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = down_header_table[zball / 10] * 10;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        possession = team;
        last_team[team] = player;
        NewTouch(player);
        player_that_shot = player;
        item->Shots++;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
    }
}

/*
================
player_dive_heading

The player dives for a low ball and heads it in the direction in which the team wants to go
================
*/
void player_dive_heading(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 1, team);
    TurnToPoint(player, angle, 0);
    if (Animation(player, 42, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && item->Info < 20) {
        Animation(player, 42, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 15, 110);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 34 && dist == 0 && item->MotionFrame > 9 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(item->dir, (ball_speed + 1) * 0xE000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = dive_header_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = dive_header_table[zball / 10] * 10;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_double_dribble

The player sprints after the ball that he has just pushed on far, and again as long as nobody else has touched it
================
*/
void player_double_dribble(short player)
{
    spinfo *item;

    item = &sprite[player];

    Movement(player, 160, 4);

    if (Animation(player, 8, 1, ACTION_PLAYER_DRIBBLED) == 0) {
        if (player_last_touch == player) {
            NewAction(player, ACTION_PLAYER_DOUBLE_DRIBBLE);
        } else {
            item->frame = 0;
        }
    }
}

/*
================
player_collecting_ball

The player who will take the free kick or penalty runs to the ball. When he is there, the opponents set up their defence: the marker is moved from the
ball towards the goal to where the wall belongs, the nearest defenders go there, and one runs to the ball. For a free kick that is too far away nobody
does that.
================
*/
void player_collecting_ball(short player)
{
    short targetx;
    short targety;
    short count;
    long marker_long_x;
    long marker_long_y;
    short dir;
    short found1 = 0;
    short found2 = 0;
    short found3 = 0;
    short found4 = 0;
    spinfo *item;

    item = &sprite[player];

    safety_timer = 0;
    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;
    sprite[36].frame = -1;
    zero_the_ball();
    item->inertia = 0;

    if (game_status == STATUS_ACTIVATE_PENALTY) {
        NewAction(player, ACTION_PLAYER_PREPARING_PENALTY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, freekick_x, freekick_y, 1000) == 0) {
        sprite_xpos_long = freekick_x << 16;
        sprite_ypos_long = freekick_y << 16;
        sprite_xpos = freekick_x;
        sprite_ypos = freekick_y;

        if (game_status == STATUS_ACTIVATE_FREEKICK) {
            NewAction(player, ACTION_PLAYER_TAKING_FREEKICK);
        } else if (game_status == STATUS_ACTIVATE_SPFK) {
            NewAction(player, ACTION_PLAYER_TAKING_SPFK);
        }

        if (game_status != STATUS_ACTIVATE_PENALTY) {
            marker_long_x = (long) freekick_x << 16;
            marker_long_y = (long) freekick_y << 16;
            sprite[36].xpos = marker_long_x / 65536;
            sprite[36].ypos = marker_long_y / 65536;
            marker_x = sprite[36].xpos;
            marker_y = sprite[36].ypos;

            if (team_control[team] != 1) {
                sprite[36].frame = 12;
            }

            targetx = CENTRELINE_X;
            if (team == which_way) {
                targety = GOALLINE_BOTTOM;
            } else {
                targety = GOALLINE_TOP;
            }
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);

            for (count = 0; count < YARD_SCALE * 100 / 13; count++) {
                dir = FindDirection256(sprite[36].xpos, sprite[36].ypos, targetx, targety);
                AngleToCoords(dir, 100000, 256);
                marker_long_x += MoveX;
                marker_long_y -= MoveY;
                sprite[36].xpos = marker_long_x / 65536;
                sprite[36].ypos = marker_long_y / 65536;
                marker_x = sprite[36].xpos;
                marker_y = sprite[36].ypos;
            }

            FindGoalDistance(player, team);
            if (game_status == STATUS_ACTIVATE_SPFK || (game_status == STATUS_ACTIVATE_FREEKICK && goal_distance < YARD_SCALE * 50)) {
                for (count = 15; count >= 0; count--) {
                    if (sprite[nearest_order[team ^ 1][count]].disabled == 0 &&
                            sprite[nearest_order[team ^ 1][count]].action < ACTION_PLAYER_DRIBBLED) {
                        if (found1 == 0) {
                            found1 = nearest_order[team ^ 1][count];
                        } else if (found2 == 0) {
                            found2 = nearest_order[team ^ 1][count];
                        } else if (found3 == 0) {
                            found3 = nearest_order[team ^ 1][count];
                        } else if (found4 == 0) {
                            found4 = nearest_order[team ^ 1][count];
                        }
                    }
                }

                if (found1) {
                    NewAction(found1, ACTION_PLAYER_SPFK_WALL);
                    sprite[found1].targetx = sprite[36].xpos;
                    sprite[found1].targety = sprite[36].ypos;
                }
                if (found2) {
                    NewAction(found2, ACTION_PLAYER_SPFK_WALL);
                    sprite[found2].targetx = sprite[36].xpos + wall_table[dir / 16][0][0];
                    sprite[found2].targety = sprite[36].ypos + wall_table[dir / 16][0][1];
                }

                if (game_status == STATUS_ACTIVATE_SPFK) {
                    if (found3) {
                        NewAction(found3, ACTION_PLAYER_SPFK_WALL);
                        sprite[found3].targetx = sprite[36].xpos + wall_table[dir / 16][1][0];
                        sprite[found3].targety = sprite[36].ypos + wall_table[dir / 16][1][1];
                    }
                    if (found4) {
                        NewAction(found4, ACTION_PLAYER_RUNNING_TO_BALL);
                        controlled_player[team ^ 1] = found4;
                    }
                } else {
                    game_status = STATUS_ACTIVATE_SPFK_2;
                }

                SetUpSPFK(player);
                SetUpSPFKTactics(player);
            }
        }
    } else {
        RunToPoint(player, freekick_x, freekick_y, 1);
    }
}

/*
================
player_awaiting_freekick

The player goes towards the goal line while he is within ten yards of the place of the free kick, and stands still when he is far enough away
================
*/
void player_awaiting_freekick(short player)
{
    short targetx;
    short targety;

    targetx = CENTRELINE_X;
    if (team == which_way) {
        targety = GOALLINE_TOP;
    } else {
        targety = GOALLINE_BOTTOM;
    }

    if (FindDistance(sprite_xpos, sprite_ypos, freekick_x, freekick_y) < YARD_SCALE * 10) {
        if (sprite_ypos > GOALLINE_TOP && sprite_ypos < GOALLINE_BOTTOM) {
            RunToPoint(player, targetx, targety, 1);
            return;
        }
    }

    NewAction(player, ACTION_PLAYER_STANDING);
}

/*
================
player_taking_freekick

The player stands at the ball for a free kick. He waits until everybody is in place, and sends away those who stand within ten yards of him. Then he
looks for a team mate in the direction in which the team wants to go, or aims at the goal when there is none, and after a while he steps back.
================
*/
void player_taking_freekick(short player)
{
    short who;
    short warning = 0;
    short illegal;
    short attempts;
    short direction;
    short angle;
    spinfo *item;
    static short target_no = 0;
    static short in_progress;

    item = &sprite[player];

    LookInDirection(player, FindIdealDirection(player, 1, team));

    possession = team;
    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;
    zero_the_ball();
    item->inertia = 0;
    zball = 0;

    for (who = 0; who < 32; who++) {
        safety_timer++;
        if (sprite[who].action == ACTION_PLAYER_RUN_SHORT &&
                AmIThere(sprite[who].xpos, sprite[who].ypos, sprite[who].targetx, sprite[who].targety, 10000)) {
            return;
        }
        if ((sprite[who].action == ACTION_PLAYER_AWAITING_FREEKICK || sprite[who].action == ACTION_PLAYER_TACTICAL) && safety_timer < 400) {
            return;
        }
    }

    for (who = 0; who < 32; who++) {
        if (who != player) {
            if (who != marker_selected) {
                if (sprite[who].realdist <= YARD_SCALE * 10) {
                    if (sprite[who].xpos >= TOUCHLINE_LEFT + 10 && sprite[who].xpos <= TOUCHLINE_RIGHT - 10 &&
                            sprite[who].action != ACTION_PLAYER_SPFK_WALL && sprite[who].action != ACTION_PLAYER_RUN_SHORT &&
                            sprite[who].ypos >= GOALLINE_TOP + 10 && sprite[who].ypos <= GOALLINE_BOTTOM - 10) {
                        AngleToCoords((sprite[who].bdir + 128) & 0xFF, 4, 255);
                        sprite[who].targetx += MoveX;
                        sprite[who].targety -= MoveY;
                        warning++;
                    }
                }
            }
        }
    }

    for (who = 0; who < 32; who++) {
        if (sprite[who].action == ACTION_PLAYER_SPFK_WALL &&
                AmIThere(sprite[who].xpos, sprite[who].ypos, sprite[who].targetx, sprite[who].targety, 10000)) {
            warning++;
        }
    }

    if (warning == 0 || safety_timer >= 1000) {
        if (sprite[36].frame != 13) {
            powerval = 0;
            sprite[36].frame = 13;
            target_no = rand() % 10;
            in_progress = 0;
            possession = team;
        }

        direction = FindIdealDirection(player, 1, team);

        if (in_progress == 0) {
            attempts = 16;
            while (attempts) {
                attempts--;
                target_no--;
                if (target_no < 0) {
                    target_no = 9;
                }

                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, sprite[nearest_order[team][target_no]].xpos,
                        sprite[nearest_order[team][target_no]].ypos) - direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 45 ||
                        (sprite[nearest_order[team][target_no]].realdist < YARD_SCALE * 20 &&
                        sprite[nearest_order[team][target_no]].action != ACTION_PLAYER_RUN_SHORT) ||
                        sprite[nearest_order[team][target_no]].ypos < GOALLINE_TOP ||
                        sprite[nearest_order[team][target_no]].ypos > GOALLINE_BOTTOM ||
                        sprite[nearest_order[team][target_no]].xpos > TOUCHLINE_RIGHT ||
                        sprite[nearest_order[team][target_no]].xpos < TOUCHLINE_LEFT ||
                        sprite[nearest_order[team][target_no]].disabled ||
                        (angle > (16 - attempts) * 2 + 40 && sprite[nearest_order[team][target_no]].action != ACTION_PLAYER_RUN_SHORT) ||
                        nearest_order[team][target_no] == player) {
                    illegal = 1;
                } else {
                    marker_selected = nearest_order[team][target_no];
                    illegal = 0;
                    attempts = 0;
                }
            }

            if (illegal) {
                ShootToPoint(player, 0);
                item->action = ACTION_PLAYER_TAKING_FREEKICK;
                sprite[36].xpos = shot_destx;
                sprite[36].ypos = shot_desty;
                marker_x = sprite[36].xpos;
                marker_y = sprite[36].ypos;
            }

            in_progress = rand() % 50 + 30;

            if (marker_selected != -1) {
                if (sprite[marker_selected].action == ACTION_PLAYER_RUN_SHORT) {
                    in_progress = 1;
                } else if (sprite[marker_selected].action != ACTION_PLAYER_CALLING) {
                    sprite[marker_selected].saction = sprite[marker_selected].action;
                    NewAction(marker_selected, ACTION_PLAYER_CALLING);
                }
                sprite[36].xpos = sprite[marker_selected].targetx;
                marker_x = sprite[36].xpos;
                sprite[36].ypos = sprite[marker_selected].targety;
                marker_y = sprite[36].ypos;
            }

            marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
            AnimationLoop(player, 0, 1, 0);
        } else {
            AnimationLoop(player, 0, 1, 0);
            marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
            if (game_status == STATUS_ACTIVATE_SPFK_2) {
                SetUpSPFKTactics(player);
            }

            in_progress--;
            if (in_progress < 2) {
                NewAction(player, ACTION_FK_WALK_BACK);
                pass_destx = sprite[36].xpos;
                pass_desty = sprite[36].ypos;
                scroll_target = 35;
                sprite[36].ypos = OFF_SCREEN;
                sprite[36].frame = 12;
            }
        }
    }
}

/*
================
player_slide_tackle

The player slides at the ball and kicks it away when he reaches it. When he hits the opponent instead, chance and the referee (his sight, venom and
favour) decide whether it is a foul, and whether he is talked to or gets a card. The last man in front of the goal gets the red one.
================
*/
void player_slide_tackle(short player)
{
    short loop;
    short count;
    short last_man;
    short last_line;
    short skip;
    short tackle_won;
    static short skid = 0;
    spinfo *item;
    short tackling;    // our name

    item = &sprite[player];

    tackle_won = 0;
    if (sprite[player_last_touch].action == ACTION_PLAYER_FOOT_ON_BALL) {
        tackle_won = 1;
    }

    if (item->MotionFrame < 40) {
        Movement(player, 160, 8);
        PitchCheck();
    }

    if (Animation(player, 59, item->Struck + 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        skid = 0;
        item->dir &= 0xFF;
        return;
    }

    count = FindDistance(sprite_xpos, sprite_ypos, sprite[player_last_touch].xpos, sprite[player_last_touch].ypos);
    if (count < 16 && possession != team && item->poss == 0 && game_status == STATUS_GAME_IN_PROGRESS && item->kicked == 0 &&
            sprite[player_last_touch].action < ACTION_KEEPER_SAVE_RECOVERY && player_last_touch / 16 != team && sprite[player_last_touch].Hit == 0) {
        if (skid == 0) {
            skid++;
            PlaceSkid(sprite_xpos, sprite_ypos, 100, item->dir);
        }

        skip = KnockPlayer(player_last_touch, player);
        tackling = item->Tackling;

        if (rand() % 100 < referee_sight && sprite[player_last_touch].realdist > tackling / 12 && item->Info == 0 && skip == 0) {
            if (tackle_won == 0 && game_status == STATUS_GAME_IN_PROGRESS && CheckBias(team) == 0) {
                InfoBar(15, 0, 0);
                item->CynicalFouls++;
                victim_player = player_last_touch;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[player_last_touch].xpos;
                freekick_y = sprite[player_last_touch].ypos;
                fouling_team = team;
                fouling_player = player;

                if (players_lost[team] < 4 && player != position_swap_table[team][0]) {
                    rnd_number = rand() % 300;
                    if (rnd_number < referee_venom || item->warnings > 1) {
                        referee_action = EXTRA_REFEREE_IS_YELLOW;
                    } else if ((rnd_number & 3) == 0) {
                        referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                        item->warnings++;
                    }

                    if (referee_action) {
                        if (team == which_way) {
                            last_line = 10000;
                        } else {
                            last_line = 0;
                        }
                        for (loop = 1; loop < 11; loop++) {
                            count = position_swap_table[team][loop];
                            if (team == which_way) {
                                if (sprite[count].ypos < last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            } else {
                                if (sprite[count].ypos > last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            }
                        }
                        if (last_man == player && sprite[35].xpos > X_SEGMENT2 && sprite[35].xpos < X_SEGMENT5) {
                            IngameSFX(20);
                            referee_action = EXTRA_REFEREE_IS_RED;
                        }
                    }
                }
            }
        }
    }

    if (ball_with_keeper == 0 && item->realdist < 16 && item->Info == 0 && zball < 70) {
        AngleToCoords(item->dir, item->Power * 3072, 256);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = 0x50000;
        item->Info = 1;
        item->kicked = 16;
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            item->TacklesWon++;
            CheckForKeyTackle(player);
            sprite[player_last_touch].GotTackled++;
        }

        ball_kicked = 16;
        sprite[player_last_touch].poss = 0;
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_waiting_for_touch

The player who has taken a throw-in or a free kick stands still until somebody else has touched the ball
================
*/
void player_waiting_for_touch(short player)
{
    LookInDirection(player, sprite[player].dir);

    if (player_last_touch != player || game_status != STATUS_GAME_IN_PROGRESS) {
        NewAction(player, ACTION_PLAYER_STANDING);
        sprite[player].timer = 0;
    }
}

/*
================
player_spfk_wall

The player runs to his place in the wall and stands there. When the match goes on he stays for another 32 frames.
================
*/
void player_spfk_wall(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000)) {
        RunToPoint(player, item->targetx, item->targety, 0);
        all_in_position++;
    } else if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (item->timer > 0) {
            item->timer--;
            item->targetx = item->xpos;
            item->targety = item->ypos;
        } else {
            item->action = ACTION_PLAYER_STANDING;
            item->timer = 0;

        }
    } else {
        item->timer = 32;
        item->dir = item->bdir;
        AnimationLoop(player, 0, 1, 0);
    }
}

/*
================
player_taking_spfk

The player stands at the ball for a free kick near the goal. He sends away the players within ten yards and waits until the wall stands, then aims at
the goal and steps back. A team mate who has come short takes the kick instead now and then.
================
*/
void player_taking_spfk(short player)
{
    short who;
    short warning = 0;
    short sprite_xpos_back;
    short sprite_ypos_back;
    spinfo *item;

    item = &sprite[player];

    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;
    zero_the_ball();
    zball = 0;
    possession = team;
    item->inertia = 0;

    sprite_xpos_back = sprite_xpos;
    sprite_ypos_back = sprite_ypos;

    for (who = (team ^ 1) * 16; who < (team ^ 1) * 16 + 16; who++) {
        sprite_xpos = sprite[who].xpos;
        sprite_ypos = sprite[who].ypos;
        if (sprite[who].action == ACTION_PLAYER_AWAITING_FREEKICK || sprite[who].action == ACTION_PLAYER_TACTICAL ||
                (sprite[who].action == ACTION_PLAYER_SPFK_WALL &&
                AmIThere(sprite[who].xpos, sprite[who].ypos, sprite[who].targetx, sprite[who].targety, 10000))) {
            sprite_xpos = sprite_xpos_back;
            sprite_ypos = sprite_ypos_back;
        }
    }

    sprite_xpos = sprite_xpos_back;
    sprite_ypos = sprite_ypos_back;

    for (who = 0; who < 32; who++) {
        if (who != player) {
            if (sprite[who].realdist <= YARD_SCALE * 10) {
                if (sprite[who].xpos >= TOUCHLINE_LEFT + 10 && sprite[who].xpos <= TOUCHLINE_RIGHT - 10 &&
                        sprite[who].action != ACTION_PLAYER_SPFK_WALL && sprite[who].action != ACTION_PLAYER_RUN_SHORT &&
                        sprite[who].ypos >= GOALLINE_TOP + 10 && sprite[who].ypos <= GOALLINE_BOTTOM - 10) {
                    AngleToCoords((sprite[who].bdir + 128) & 0xFF, 4, 255);
                    warning++;
                    sprite[who].targetx += MoveX;
                    sprite[who].targety -= MoveY;
                }
            }
        }
    }

    if (safety_timer < 10) {
        SetUpSPFKTactics(player);
    }
    safety_timer++;

    for (who = 0; who < 32; who++) {
        if (sprite[who].action == ACTION_PLAYER_SPFK_WALL &&
                AmIThere(sprite[who].xpos, sprite[who].ypos, sprite[who].targetx, sprite[who].targety, 10000)) {
            warning++;
        }
    }

    if (warning == 0 || safety_timer >= 1000) {
        SetUpSPFK(player);
        NewAction(player, ACTION_SPFK_WALK_BACK);

        for (who = 0; who < 32; who++) {
            if (sprite[who].action == ACTION_PLAYER_RUN_SHORT) {
                if (rand() % 3 == 0) {
                    NewAction(player, ACTION_FK_TAKING);
                    item->Info = 1;
                    pass_destx = sprite[who].xpos;
                    pass_desty = sprite[who].ypos;
                }
            }
        }

        scroll_target = 35;
    }
}

/*
================
player_taking_penalty

The player steps back from the penalty spot, waits until everybody is in place, and then runs up to the ball
================
*/
void player_taking_penalty(short player)
{
    spinfo *item;
    static short runup;

    item = &sprite[player];

    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, freekick_y);
        AnimationLoop(player, 4, 1, 0);
        MovementWithDirection(player, 36, (item->dir + 128) & 0xFF, 1);
        if (FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos) >= 55) {
            runup = 1;
        }
    } else {
        runup++;
        if (runup < 30) {
            AnimationLoop(player, 0, 1, 0);
            return;
        }

        safety_timer++;
        if (all_in_position == 0 || safety_timer >= 1000) {
            ShootToPoint(player, 2);
            NewAction(player, ACTION_PEN_TAKING);
            penalty_timer = 50;
        }
    }
}

/*
================
player_awaiting_penalty

The player leaves the penalty area for a penalty and stands somewhere behind it. In a shootout everybody waits in the centre circle.
================
*/
void player_awaiting_penalty(short player)
{
    short targetx;
    short targety;

    rnd_number = rand() % 200;
    targetx = CENTRELINE_X - 100 + rnd_number;

    targety = CENTRELINE_Y;

    if ((sprite_ypos < PENALTY_AREA_TOP + 80 || sprite_ypos > PENALTY_AREA_BOTTOM - 80) && sprite_xpos < TOUCHLINE_RIGHT) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
    } else if (match_portion != 4) {
        sprite[player].action = ACTION_PLAYER_STANDING;
        sprite[player].timer = 0;

    } else {
        sprite[player].action = ACTION_PLAYER_MILLING;
    }
}

/*
================
player_awaiting_corner

Does nothing
================
*/
void player_awaiting_corner(short player)
{
}

/*
================
player_milling

The player stands about on the pitch and looks at the ball. In the tunnel nobody sees him.
================
*/
void player_milling(short player)
{
    if (sprite_xpos > TUNNELX) {
        LookInDirection(player, sprite[player].bdir);
        return;
    }

    sprite[player].frame = -1;
}

/*
================
player_picking_up_ball

Does nothing
================
*/
void player_picking_up_ball(short player)
{
}

/*
================
player_dropping_ball

Does nothing
================
*/
void player_dropping_ball(short player)
{
}

/*
================
player_celebration

The player celebrates a goal. Info says how: he stays where he is (0 and 1), runs past the goal (2 and 4) or to the corner of the pitch (3, 5 and 6).
When the scorer has finished, the celebration is over.
================
*/
void player_celebration(short player)
{
    short targetx;
    short targety;
    spinfo *item;

    item = &sprite[player];

    if (sprite_ypos < CENTRELINE_Y) {
        targety = GOALLINE_TOP;
    } else {
        targety = GOALLINE_BOTTOM;
    }
    if (sprite_xpos < CENTRELINE_X) {
        targetx = CENTRELINE_X - 160;
    } else {
        targetx = CENTRELINE_X + 160;
    }

    if (game_status != STATUS_WAIT_FOR_GOAL) {
        scroll_target = goal_scorer;
    }

    if (item->Info == 0) {
        Animation(player, 67, 1, ACTION_PLAYER_STANDING);
    }
    if (item->Info == 1) {
        Animation(player, 69, 1, ACTION_PLAYER_STANDING);
    }

    if (item->Info == 2) {
        if (item->Struck) {
            Animation(player, 0, 1, ACTION_PLAYER_STANDING);
            if (item->frame < 50) {
                Movement(player, 64, 1);
            } else if (item->frame > 200) {
                MovementWithDirection(player, 64, (item->dir + 128) & 0xFF, 1);
            }
        } else if (sprite_xpos > GOALPOST_LEFT - 16 && sprite_xpos < GOALPOST_RIGHT + 16) {
            if (targetx < CENTRELINE_X) {
                targetx = GOALPOST_LEFT - 16;
            } else {
                targetx = GOALPOST_RIGHT + 16;
            }
            targety = sprite_ypos;
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else if (AmIThere(sprite_xpos, sprite_ypos, targetx, targety, 1000)) {
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else {
            item->Struck++;
        }
    }

    if (item->Info == 4) {
        if (item->Struck) {
            Animation(player, 0, 1, ACTION_PLAYER_STANDING);
        } else if (sprite_xpos > GOALPOST_LEFT - 16 && sprite_xpos < GOALPOST_RIGHT + 16) {
            if (targetx < CENTRELINE_X) {
                targetx = GOALPOST_LEFT - 16;
            } else {
                targetx = GOALPOST_RIGHT + 16;
            }
            targety = sprite_ypos;
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else if (AmIThere(sprite_xpos, sprite_ypos, targetx, targety, 1000)) {
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else {
            item->Struck++;
        }
    }

    if (item->Info == 6) {
        if (sprite_ypos < CENTRELINE_Y) {
            targety = GOALLINE_TOP;
        } else {
            targety = GOALLINE_BOTTOM;
        }
        if (sprite_xpos < CENTRELINE_X) {
            targetx = TOUCHLINE_LEFT + 30;
        } else {
            targetx = TOUCHLINE_RIGHT - 30;
        }

        if (item->Struck) {
            Animation(player, 0, 1, ACTION_PLAYER_STANDING);
            if (item->frame > 280) {
                MovementWithDirection(player, 64, (item->dir + 128) & 0xFF, 1);
            }
        } else if (AmIThere(sprite_xpos, sprite_ypos, targetx, targety, 1000)) {
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else {
            item->Struck++;
        }
    }

    if (item->Info == 3 || item->Info == 5) {
        if (sprite_ypos < CENTRELINE_Y) {
            targety = GOALLINE_TOP;
        } else {
            targety = GOALLINE_BOTTOM;
        }
        if (sprite_xpos < CENTRELINE_X) {
            targetx = TOUCHLINE_LEFT + 50;
        } else {
            targetx = TOUCHLINE_RIGHT - 50;
        }

        if (item->Struck) {
            Animation(player, 0, 1, ACTION_PLAYER_STANDING);
            if (item->frame < 120) {
                Movement(player, 64, 1);
            }
            if (item->frame > 370) {
                MovementWithDirection(player, 64, (item->dir + 128) & 0xFF, 1);
            }
        } else if (AmIThere(sprite_xpos, sprite_ypos, targetx, targety, 1000)) {
            all_in_position++;
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
            AnimationLoop(player, 8, 1, 0);
            Movement(player, 160, 1);
        } else {
            item->Struck++;
        }
    }

    if (item->action == ACTION_PLAYER_STANDING && player == goal_scorer) {
        if (AmIThere(sprite_xpos, sprite_ypos, CENTRELINE_X, CENTRELINE_Y, 1000)) {
            AnimationLoop(player, 7, 1, 0);
            Movement(player, 125, 1);
        }
        celebrating = 0;
    }
}

/*
================
player_run_to_scorer

The player runs to the scorer of the goal, around the goal when it stands between them, and celebrates with him. The players stop at different
distances from him.
================
*/
void player_run_to_scorer(short player)
{
    short targetx;
    short targety;

    targetx = sprite[goal_scorer].xpos;
    targety = sprite[goal_scorer].ypos;

    if (sprite_xpos > GOALPOST_LEFT - 16 && sprite_xpos < GOALPOST_RIGHT + 16 && (targety > GOALLINE_BOTTOM || targety < GOALLINE_TOP)) {
        if (targetx < CENTRELINE_X) {
            targetx = GOALPOST_LEFT - 16;
        } else {
            targetx = GOALPOST_RIGHT + 16;
        }
        targety = sprite_ypos;
        all_in_position++;
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
        AnimationLoop(player, 8, 1, 0);
        Movement(player, 160, 1);
    } else if (AmIThereJump(sprite_xpos, sprite_ypos, targetx, targety, 48 - (player & 15) * 2, 1000) > 200) {
        all_in_position++;
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
        AnimationLoop(player, 7, 1, 0);
        Movement(player, 125, 1);
    } else if (AmIThereJump(sprite_xpos, sprite_ypos, targetx, targety, 48 - (player & 15) * 2, 1000)) {
        all_in_position++;
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
        AnimationLoop(player, 68, 1, 0);
        Movement(player, 125, 1);
    } else {
        NewAction(player, ACTION_PLAYER_CELEBRATION);
        sprite[player].Info = rand() % 2;
    }
}

/*
================
spfk_taking

The free kick at the goal: the player runs up and shoots at shot_destx, shot_desty. A good one bends the ball around the wall: the better he is, the
longer and the more it curls, and he aims beside the goal by as much. By lot he shoots high with less force, or lower and harder.
================
*/
void spfk_taking(short player)
{
    long angle;
    short height;
    short temp;
    int target;    // our name
    spinfo *item;

    item = &sprite[player];

    clear_offside_flags();

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);

    if (Animation(player, 38, 2, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
        return;
    }

    if (item->MotionFrame >= 22 && ball_with_keeper == 0 && item->Struck == 0) {
        item->Struck = 1;
        player_last_kick = 0;
        curl_x = 0;
        curl_y = 0;
        curl_z = 0;

        height = rand() % abs(sprite_ypos - shot_desty);

        if (shot_destx < CENTRELINE_X) {
            curl_timer = 10;
            curl_timer += (item->Deadball + item->Passing + 1) / 16;
            curl_timer += rand() % (item->Deadball + item->Passing + 1) / 16;
            curl_x = (item->Deadball + item->Passing) / 2 * 140;
        } else {
            curl_timer = 10;
            curl_timer += (item->Deadball + item->Passing + 1) / 16;
            curl_timer += rand() % (item->Deadball + item->Passing + 1) / 16;
            curl_x = -((item->Deadball + item->Passing) / 2 * 140);
        }

        if (shot_destx == CENTRELINE_X) {
            if (rand() % 4 == 0) {
                curl_timer = 0;
            }
        }

        if (rand() % 100 < item->Deadball + item->Passing) {
            if (height > 50) {
                curl_z = -20000;
                if (height > abs(sprite_ypos - shot_desty) / 3) {
                    height = abs(sprite_ypos - shot_desty) / 3;
                }
            }
        }

        target = shot_destx;
        target -= curl_x / 12000 * curl_timer;
        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, target, shot_desty);

        if (shot_destx == CENTRELINE_X) {
            if (rand() % 3) {
                AngleToCoords(angle, FreeKickSkills[team] / 2 + 120, 256);
                curl_z -= 0x2800;
                zvball = height * 3840 + 0xF0000;
            } else {
                AngleToCoords(angle, FreeKickSkills[team] + 150, 256);
                zvball = height * 1280 + 0x50000;
            }
        } else {
            temp = rand() % 3;
            if (temp == 0) {
                AngleToCoords(angle, FreeKickSkills[team] / 2 + 120, 256);
                curl_z -= 0x2800;
                zvball = height * 3840 + 0xF0000;
            } else if (temp == 1) {
                AngleToCoords(angle, FreeKickSkills[team] + 120, 256);
                zvball = height * 3840 + 0xA0000;
            } else {
                AngleToCoords(angle, FreeKickSkills[team] + 150, 256);
                zvball = height * 1280 + 0x50000;
            }
        }

        xvball = MoveX * 4608;
        yvball = -MoveY * 4608;

        game_status = STATUS_GAME_IN_PROGRESS;
        game_timer = 0;
        IngameSFX(3);
        ball_kicked = 16;
        player_last_touch = player;
        item->kicked = 16;
        set_offside_flags(player);
        last_team[team] = player;
        player_that_shot = player;
        item->Shots++;
        LogShot(player);
        freekick_timer = 70;
        FKTaker = player;
        item->FKTaken++;
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
    } else if (item->Struck == 0) {
        MovementWithDirection(player, 125, item->bdir, 1);
    }
}

/*
================
fk_taking

The free kick to another player: the player runs up and passes the ball to pass_destx, pass_desty, a short one (Info is set) with fewer steps. The
team mate who is nearest to that place goes to receive it.
================
*/
void fk_taking(short player)
{
    spinfo *item;
    short *targetx;    // our name: the two passes below read the place through these, all other lines read it by its name
    short *targety;    // our name

    item = &sprite[player];

    clear_offside_flags();

    marker_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    item->dir = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    if (item->Info) {
        if (Animation(player, 19, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
            return;
        }
    } else {
        if (Animation(player, 38, 2, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
            return;
        }
    }

    if (((item->MotionFrame >= 22 && item->Info == 0) || (item->MotionFrame >= 16 && item->Info)) &&
            ball_with_keeper == 0 && item->Struck == 0) {
        player_last_kick = 0;
        targetx = &pass_destx;
        targety = &pass_desty;

        if (marker_distance <= YARD_SCALE * 10) {
            if (marker_distance * 2 > 2000) {
                marker_distance = 1000;
            }
            ball_to_point(*targetx, *targety, marker_distance * 120 + 0x4000, 2400 - marker_distance * 2);
        } else {
            if (marker_distance > 1200) {
                marker_distance = 1200;
            }
            ball_to_point(*targetx, *targety, marker_distance * 100 / 3 + 0x14000, 1600 - marker_distance);
        }

        pass_to = FindNearestToPoint(pass_destx, pass_desty, -1);
        sprite[pass_to].ActionX = pass_destx;
        sprite[pass_to].ActionY = pass_desty;
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
        find_ball_dir();

        freekick_timer = 70;
        item->Struck = 1;
        game_status = STATUS_GAME_IN_PROGRESS;
        game_timer = 0;
        IngameSFX(3);
        item->kicked = 16;
        ball_kicked = 16;
        player_last_touch = player;
        set_offside_flags(player);
        last_team[team] = player;
        player_that_deadball = player;
        player_deadball_to = pass_to;
        player_that_assisted = player;
        assisted_timer = 300;
    } else if (item->Struck == 0) {
        if ((pass_to >= 0 && sprite[pass_to].action != ACTION_PLAYER_RUN_SHORT) || item->realdist >= 10) {
            MovementWithDirection(player, 125, item->bdir, 1);
        }
    }
}

/*
================
player_dribble_shot

The dribbling player shoots at shot_destx, shot_desty without stopping. Info 1 is the harder kick with a run-up.
================
*/
void player_dribble_shot(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);

    if (item->Info == 0) {
        if (Animation(player, 35, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 20) {
            item->timer += 4;
            if (item->timer < 125) {
                Movement(player, 125 - item->timer, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 38, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 22) {
            Movement(player, 125, 1);
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 19 && item->MotionFrame < 29 && item->Info == 0) ||
            (item->MotionFrame > 21 && item->MotionFrame < 31 && item->Info == 1)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 5 + 150 + item->Shooting / 5, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        FindGoalDistance(player, team);
        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40) {
            zvball = (0x1C000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 4 + rand() % (item->Intelligence / 4 + 25)) * 256 + 0x12000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_running_shot

The sprinting player shoots at shot_destx, shot_desty without stopping. Info 1 is the harder kick with a run-up.
================
*/
void player_running_shot(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);

    if (item->Info == 0) {
        if (Animation(player, 36, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 15) {
            item->timer += 3;
            if (item->timer < 160) {
                Movement(player, 160 - item->timer, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 38, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 22) {
            Movement(player, 160, 1);
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 14 && item->MotionFrame < 24 && item->Info == 0) ||
            (item->MotionFrame > 21 && item->MotionFrame < 31 && item->Info == 1)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 5 + 170 + item->Shooting / 5, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        FindGoalDistance(player, team);
        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40) {
            zvball = (0x1B000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256 + 0x1B000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
        CurlIntelligence(player, shot_destx);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_running_pass

The running player passes the ball to pass_destx, pass_desty without stopping. The kinds of pass are those of player_passed, but the ball misses its
aim, the more so the farther it goes and the worse he passes.
================
*/
void player_running_pass(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty), 0);

    if (item->Info == 2) {
        if (Animation(player, 24, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 21, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 12 && item->Info != 2) || (item->MotionFrame < 15 && item->Info == 2))) {
        if (item->MotionFrame < 40 && item->Info == 0) {
            item->timer += 4;
            Movement(player, 160 - item->timer, 0);
        }
        if (item->MotionFrame < 20 && item->Info == 2) {
            item->timer += 8;
            Movement(player, 160 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 11 && item->MotionFrame < 21 && item->Info != 2) ||
            (item->MotionFrame > 14 && item->MotionFrame < 24 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 200 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 200 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 400 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 400 + 1));

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 120 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 140 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0xA000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_volleying

The player kicks the ball out of the air in the direction in which the team wants to go. An agile one turns faster and aims higher or lower by less.
================
*/
void player_volleying(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 1, team);
    TurnToPoint(player, angle, 0);
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (Animation(player, 39, 2, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && item->Info < 25) {
        Animation(player, 39, 2, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 10, 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->poss && item->MotionFrame < 25) {
        CentreBall(player);
    }

    if (item->Struck == 0 && zball <= 110 && dist == 0 && item->MotionFrame > 25 && item->MotionFrame < 34 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(item->dir, 0xC0000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        zvball = 0x64000;
        angle = 100 - item->Agility;
        zvball += rand() % (angle + 1) * 10240;
        zvball -= rand() % (angle + 1) * 10240;

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(3);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        item->Shots++;
        player_that_shot = player;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        CurlIntelligence(player, -1);
    }
}

/*
================
player_run_volley

The running player kicks the ball out of the air, like player_volleying, and can reach a higher one
================
*/
void player_run_volley(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 1, team);
    TurnToPoint(player, angle, 0);
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (Animation(player, 40, 2, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && item->Info < 17) {
        Animation(player, 40, 2, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 10, 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->poss && item->MotionFrame < 17) {
        CentreBall(player);
    }

    if (item->Struck == 0 && zball <= 140 && dist == 0 && item->MotionFrame > 17 && item->MotionFrame < 26 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(item->dir, 0xB0000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        zvball = 0xA0000;
        angle = 100 - item->Agility;
        zvball += rand() % (angle + 1) * 10240;
        zvball -= rand() % (angle + 1) * 10240;

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(3);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        item->Shots++;
        player_that_shot = player;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        CurlIntelligence(player, -1);
    }
}

/*
================
player_sprint_volley

The sprinting player kicks the ball out of the air, like player_run_volley, but harder
================
*/
void player_sprint_volley(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 1, team);
    TurnToPoint(player, angle, 0);
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (rand() % 100 < item->Agility) {
        TurnToPoint(player, angle, 0);
    }
    if (Animation(player, 41, 2, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && item->Info < 14) {
        Animation(player, 41, 2, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 10, 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 160, direction, 8);
        }
    }

    if (item->poss && item->MotionFrame < 14) {
        CentreBall(player);
    }

    if (item->Struck == 0 && zball <= 140 && dist == 0 && item->MotionFrame > 14 && item->MotionFrame < 23 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(item->dir, 0xD8000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        zvball = 0x78000;
        angle = 100 - item->Agility;
        zvball += rand() % (angle + 1) * 10240;
        zvball -= rand() % (angle + 1) * 10240;

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(3);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        item->Shots++;
        player_that_shot = player;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        CurlIntelligence(player, -1);
    }
}

/*
================
player_cushion_heading

The player jumps and heads the ball gently to pass_destx, pass_desty. The team mate who gets the pass comes to meet the ball.
================
*/
void player_cushion_heading(short player)
{
    long angle;
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    TurnToPoint(player, angle, 0);
    if (Animation(player, 45, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    item->zpos = item->Heading * 50 / 32 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 32) {
        Animation(player, 45, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 31 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords(angle, 416, 256);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = cushion_header_table[300];    // BUG: the table ends in front of this entry
        } else {
            zvball = cushion_header_table[zball / 10];
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = sprite[pass_to].xpos;
            sprite[pass_to].ActionY = sprite[pass_to].ypos;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        LogHeader(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        player_that_assisted = player;
        assisted_timer = 300;
    }
}

/*
================
player_layoff

The player takes the ball with his body and lets it drop to a team mate who is near, or where he can dribble best himself. His Control decides
whether he succeeds. An opponent near him shortens only the pass to player 0.
================
*/
void player_layoff(short player)
{
    short distance = 0;
    short closest_distance;
    short loop;
    short dist;
    short pass;
    short dir;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);
    if (Animation(player, 64, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 8, 140) == 0) {
        item->Struck = 1;

        pass = CheckForShortPass(player);
        if (pass >= 0) {
            sprite[pass].ActionX = sprite[pass].xpos;
            sprite[pass].ActionY = sprite[pass].ypos;
            NewAction(pass, ACTION_PLAYER_RECEIVING);
            dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass].xpos, sprite[pass].ypos);
        } else {
            dir = SafeToDribble(player, FindIdealDirection(player, 0, team), &distance);
            if (dir < 0) {
                dir = item->dir;
            }
        }

        closest_distance = 10000;
        for (loop = (team ^ 1) * 16; loop < (team ^ 1) * 16 + 16; loop++) {
            if (sprite[loop].disabled) {
                dist = 10000;
            } else {
                dist = FindDistance(sprite[loop].xpos, sprite[loop].ypos, sprite_xpos, sprite_ypos);
            }

            if (dist < closest_distance) {
                closest_distance = dist;
            }
        }

        if (rand() % 100 < GetStatMutate(player, item->Control)) {
            if (closest_distance < 300 && pass == 0) {
                AngleToCoords(dir, 0xE000, 256);
            } else if (dir < 0) {
                AngleToCoords(item->dir, 0xB333, 256);
            } else {
                AngleToCoords(dir, 0x38000, 256);
            }
            item->ControlledBall++;
        } else {
            AngleToCoords(item->dir, 0x38000, 256);
            item->FailedToControl++;
        }

        NewTouch(player);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = chest_table[zball / 10] * 10;
        }
    }
}

/*
================
player_hook_tackle

The player hooks the ball away and turns round. When the opponent stood with his foot on the ball, he comes away with it. Fouls are as in
player_slide_tackle.
================
*/
void player_hook_tackle(short player)
{
    short count;
    short last_man;
    short last_line;
    short skip;
    short tackle_won;
    short loop;
    static short skid = 0;
    spinfo *item;
    short tackling;    // our name

    item = &sprite[player];

    tackle_won = 0;
    if (sprite[player_last_touch].action == ACTION_PLAYER_FOOT_ON_BALL) {
        tackle_won = 1;
    }

    if (item->MotionFrame < 21) {
        Movement(player, 128, 8);
        PitchCheck();
    }

    if (Animation(player, 63, item->Struck + 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = (item->dir + 128) & 0xFF;
        skid = 0;
        return;
    }

    count = FindDistance(sprite_xpos, sprite_ypos, sprite[player_last_touch].xpos, sprite[player_last_touch].ypos);
    if (count < 16 && possession != team && item->poss == 0 && game_status == STATUS_GAME_IN_PROGRESS && item->kicked == 0 &&
            sprite[player_last_touch].action < ACTION_KEEPER_SAVE_RECOVERY && player_last_touch / 16 != team && sprite[player_last_touch].Hit == 0) {
        if (skid == 0) {
            skid++;
            PlaceSkid(sprite_xpos, sprite_ypos, 100, item->dir);
        }

        skip = KnockPlayer(player_last_touch, player);
        tackling = item->Tackling;

        if (rand() % 100 < referee_sight && sprite[player_last_touch].realdist > tackling / 12 && item->Info == 0 && skip == 0) {
            if (tackle_won == 0 && game_status == STATUS_GAME_IN_PROGRESS && CheckBias(team) == 0) {
                item->GeneralFouls++;
                InfoBar(15, 0, 0);
                victim_player = player_last_touch;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[player_last_touch].xpos;
                freekick_y = sprite[player_last_touch].ypos;
                fouling_team = team;
                fouling_player = player;

                if (players_lost[team] < 4 && player != position_swap_table[team][0]) {
                    rnd_number = rand() % 300;
                    if (rnd_number < referee_venom || item->warnings > 1) {
                        referee_action = EXTRA_REFEREE_IS_YELLOW;
                    } else if ((rnd_number & 3) == 0) {
                        referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                        item->warnings++;
                    }

                    if (referee_action) {
                        if (team == which_way) {
                            last_line = 10000;
                        } else {
                            last_line = 0;
                        }
                        for (loop = 1; loop < 11; loop++) {
                            count = position_swap_table[team][loop];
                            if (team == which_way) {
                                if (sprite[count].ypos < last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            } else {
                                if (sprite[count].ypos > last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            }
                        }
                        if (last_man == player && sprite[35].xpos > X_SEGMENT2 && sprite[35].xpos < X_SEGMENT5) {
                            IngameSFX(20);
                            referee_action = EXTRA_REFEREE_IS_RED;
                        }
                    }
                }
            }
        }
    }

    if (ball_with_keeper == 0 && item->realdist < 16 && item->Info == 0 && zball < 70) {
        item->Info = 1;
        if (tackle_won == 0) {
            AngleToCoords((item->dir - rand() % 100) & 0xFF, item->Power * 2560, 256);
            xvball += MoveX;
            yvball -= MoveY;
            zvball = 0x50000;
            item->kicked = 16;
            if (game_status == STATUS_GAME_IN_PROGRESS) {
                item->TacklesWon++;
                CheckForKeyTackle(player);
                sprite[player_last_touch].GotTackled++;
            }
        } else {
            if (game_status == STATUS_GAME_IN_PROGRESS) {
                item->TacklesWon++;
                CheckForKeyTackle(player);
                sprite[player_last_touch].GotTackled++;
            }
            skid = 0;
            item->poss = 1;
            item->action = ACTION_PLAYER_HOOKED_BALL;
            CentreBall(player);
        }

        ball_kicked = 16;
        sprite[player_last_touch].poss = 0;
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_hooked_ball

The player comes away with the ball that he has just hooked from an opponent, and turns round when the movement is over
================
*/
void player_hooked_ball(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->MotionFrame < 21) {
        Movement(player, 128, 8);
        PitchCheck();
    }

    if (Animation(player, 63, 3, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = (item->dir + 128) & 0xFF;
        return;
    }

    if (item->realdist < 10) {
        CentreBall(player);
    }
}

/*
================
player_pull_shirt

The player runs beside the opponent who has the ball and pulls his shirt. The referee may give a foul, or a card to a player whom he has often warned.
A good dribbler keeps the ball; another one stumbles, and is pushed away when he is the weaker of the two.
================
*/
void player_pull_shirt(short player)
{
    spinfo *item;

    item = &sprite[player];

    Movement(player, 125, 8);
    if (Animation(player, 52, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    if (FindDistance(sprite_xpos, sprite_ypos, sprite[player_last_touch].xpos, sprite[player_last_touch].ypos) < 16 &&
            possession != team && item->poss == 0 && game_status == STATUS_GAME_IN_PROGRESS && item->kicked == 0 &&
            sprite[player_last_touch].action < ACTION_PLAYER_CROSSED_LEFT && player_last_touch / 16 != team) {
        if (rand() % 1000 < referee_sight && sprite[player_last_touch].realdist > item->Tackling / 12 && item->Struck == 0) {
            if (game_status == STATUS_GAME_IN_PROGRESS && CheckBias(team) == 0) {
                item->MinorFouls++;
                InfoBar(14, 0, 0);
                victim_player = player_last_touch;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[player_last_touch].xpos;
                freekick_y = sprite[player_last_touch].ypos;
                fouling_team = team;
                fouling_player = player;

                if (players_lost[team] < 4 && player != position_swap_table[team][0]) {
                    rnd_number = rand() % 100;
                    if (item->warnings > 10) {
                        if (rand() % 200 < referee_venom) {
                            referee_action = EXTRA_REFEREE_IS_YELLOW;
                        } else {
                            referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                            item->warnings++;
                        }
                    }
                }
            }
        }
    }

    if (ball_with_keeper == 0 && item->realdist < 16 && item->Struck == 0 && zball < 70) {
        if (GetRandOf(sprite[player_last_touch].Dribble, 100) > sprite[player_last_touch].Dribble) {
            item->Struck = 1;
            sprite[player_last_touch].kicked = 16;
            if (game_status == STATUS_GAME_IN_PROGRESS && player_last_touch != player) {
                NewAction(player_last_touch, ACTION_PLAYER_STUMBLE);
                if (item->Power > sprite[player_last_touch].Power) {
                    AngleToCoords(sprite[player_last_touch].dir, item->Power * 2048, 256);
                    xvball += MoveX;
                    yvball -= MoveY;
                    zvball = 0x50000;
                }
            }
        }
    }

    if (rand() % 100 < GetStatMutate(player, item->Intelligence) && item->frame > 32) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
    }
}

/*
================
player_stumble

The player stumbles and runs on slowly until he has caught himself. A strong one does so sooner.
================
*/
void player_stumble(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    Animation(player, 57, 1, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 64, -10);

    temp = 110 - item->Power;
    if (temp < 1) {
        temp = 1;
    }
    if (rand() % temp == 0) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
    }
}

/*
================
player_dribble_turn1r

The dribbling player makes a slight turn to the right: he slows down with the ball at his feet and then pushes it on in the new direction
================
*/
void player_dribble_turn1r(short player)
{
    short pace;
    short temp;    // our name
    spinfo *item;

    item = &sprite[player];

    if (item->inertia == 2) {
        pace = 160;
    } else if (item->inertia == 1) {
        pace = 125;
    } else {
        pace = 100;
    }

    if (Animation(player, 10, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, pace, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 7) {
        temp = pace / 7;
        Movement(player, pace - temp * item->timer, 0);
        if (item->poss) {
            CentreBall(player);
        }
    } else {
        MovementWithDirection(player, pace, item->facing, 2);
    }

    if (item->MotionFrame >= 7 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 4);
        }
    }
}

/*
================
player_dribble_turn2r

The dribbling player makes a turn to the right, sharper than player_dribble_turn1r: he stops the ball and pushes it on in the new direction
================
*/
void player_dribble_turn2r(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 12, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, 100, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 16) {
        temp = 100 / 16;
        Movement(player, 100 - temp * item->timer, 0);
        if (item->poss) {
            CentreBall(player);
        }
    } else if (item->MotionFrame >= 25) {
        MovementWithDirection(player, 100, item->facing, 2);
    }

    if (item->MotionFrame >= 20 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 2);
        }
    }
}

/*
================
player_dribble_turn3r

The dribbling player makes a sharp turn to the right: he stops the ball and pushes it on in the new direction
================
*/
void player_dribble_turn3r(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 14, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, 100, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 20) {
        if (item->MotionFrame < 15) {
            temp = 100 / 15;
            Movement(player, 100 - item->timer * temp, 0);
        }
        if (item->poss) {
            CentreBall(player);
        }
    } else if (item->MotionFrame >= 47) {
        MovementWithDirection(player, 100, item->facing, 2);
    }

    if (item->MotionFrame >= 20 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 2);
        }
    }
}

/*
================
player_dribble_turn4

The dribbling player turns right round: he stops the ball and pushes it on in the new direction
================
*/
void player_dribble_turn4(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 16, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, 100, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 12) {
        if (item->MotionFrame < 4) {
            temp = 100 / 4;
            Movement(player, 100 - item->timer * temp, 0);
        }
        if (item->poss) {
            CentreBall(player);
        }
    } else if (item->MotionFrame >= 47) {
        MovementWithDirection(player, 100, item->facing, 2);
    }

    if (item->MotionFrame >= 12 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 2);
        }
    }
}

/*
================
player_dribble_turn1l

The dribbling player makes a slight turn to the left: he slows down with the ball at his feet and then pushes it on in the new direction
================
*/
void player_dribble_turn1l(short player)
{
    short pace;
    short temp;    // our name
    spinfo *item;

    item = &sprite[player];

    if (item->inertia == 2) {
        pace = 160;
    } else if (item->inertia == 1) {
        pace = 125;
    } else {
        pace = 100;
    }

    if (Animation(player, 11, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, pace, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 14) {
        temp = pace / 14;
        Movement(player, pace - temp * item->timer, 0);
        if (item->poss) {
            CentreBall(player);
        }
    } else {
        MovementWithDirection(player, pace, item->facing, 2);
    }

    if (item->MotionFrame >= 14 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 4);
        }
    }
}

/*
================
player_dribble_turn2l

The dribbling player makes a turn to the left, sharper than player_dribble_turn1l: he stops the ball and pushes it on in the new direction
================
*/
void player_dribble_turn2l(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 13, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, 100, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 10) {
        temp = 100 / 10;
        Movement(player, 100 - temp * item->timer, 0);
        if (item->poss) {
            CentreBall(player);
        }
    } else if (item->MotionFrame >= 19) {
        MovementWithDirection(player, 100, item->facing, 2);
    }

    if (item->MotionFrame >= 10 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 2);
        }
    }
}

/*
================
player_dribble_turn3l

The dribbling player makes a sharp turn to the left: he stops the ball and pushes it on in the new direction
================
*/
void player_dribble_turn3l(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 15, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        Movement(player, 100, 5);
        return;
    }

    item->timer++;
    if (item->MotionFrame < 19) {
        temp = 100 / 19;
        Movement(player, 100 - temp * item->timer, 0);
        if (item->poss) {
            CentreBall(player);
        }
    } else if (item->MotionFrame >= 43) {
        MovementWithDirection(player, 100, item->facing, 2);
    }

    if (item->MotionFrame >= 19 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 2);
        }
    }
}

/*
================
player_flick_heel

Does nothing
================
*/
void player_flick_heel(short player)
{
}

/*
================
player_preparing_penalty

The player walks to his place behind the ball for a penalty. As long as anybody else stands in the penalty area or too near, he sends them away and
waits, and he waits for the goalkeeper, too. Then everything is ready, and he can step back.
================
*/
void player_preparing_penalty(short player)
{
    short who;
    short warning = 0;
    short runup;
    short dir;    // our name

    if (match_portion == 4 && sprite[position_swap_table[team ^ 1][0]].ypos < GOALLINE_TOP - 16) {
        return;
    }

    for (who = 0; who < 32; who++) {
        if (who != player && who != position_swap_table[0][0] && who != position_swap_table[1][0] && sprite[who].disabled == 0) {
            if (sprite[who].ypos <= PENALTY_AREA_TOP || sprite[who].ypos >= PENALTY_AREA_BOTTOM ||
                    sprite[who].targety <= PENALTY_AREA_TOP || sprite[who].targety >= PENALTY_AREA_BOTTOM ||
                    sprite[who].realdist <= YARD_SCALE * 10) {
                if (sprite[who].xpos >= TOUCHLINE_LEFT && sprite[who].xpos <= TOUCHLINE_RIGHT) {
                    if (team == which_way) {
                        if (sprite[position_swap_table[team ^ 1][0]].ypos < GOALLINE_BOTTOM - 20) {
                            return;
                        }
                    } else {
                        if (sprite[position_swap_table[team ^ 1][0]].ypos > GOALLINE_TOP + 20) {
                            return;
                        }
                    }

                    warning++;
                    if (sprite[35].ypos < CENTRELINE_Y) {
                        sprite[who].targety = PENALTY_SPOT_TOP + 20 + YARD_SCALE * 10;
                    } else {
                        sprite[who].targety = PENALTY_SPOT_BOTTOM - 20 - YARD_SCALE * 10;
                    }

                }
            }
        }
    }

    if (warning) {
        return;
    }

    if (sprite[35].ypos < CENTRELINE_Y) {
        runup = 20;
    } else {
        runup = -20;
    }

    if (AmIThere(sprite_xpos, sprite_ypos, freekick_x, runup + freekick_y, 1000)) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, runup + freekick_y);
        Movement(player, 125, 1);
        AnimationLoop(player, 6, 1, 0);
    } else {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, freekick_y);
        sprite[player].action = ACTION_PLAYER_TAKING_PENALTY;

        if (player < 16) {
            dir = FindDirection256(sprite[position_swap_table[1][0]].xpos, sprite[position_swap_table[1][0]].ypos,
                    sprite[35].xpos, sprite[35].ypos);
            LookInDirection(position_swap_table[1][0], dir);
        } else {
            dir = FindDirection256(sprite[position_swap_table[0][0]].xpos, sprite[position_swap_table[0][0]].ypos,
                    sprite[35].xpos, sprite[35].ypos);
            LookInDirection(position_swap_table[0][0], dir);
        }

        if (sprite[35].ypos < CENTRELINE_Y) {
            sprite[36].ypos = GOALLINE_TOP;
        } else {
            sprite[36].ypos = GOALLINE_BOTTOM;
        }
        sprite[36].xpos = CENTRELINE_X;
        powerval = 8;
        curlval = 0;
        sprite[36].frame = 12;
    }
}

/*
================
pen_taking

The penalty: the player runs up and shoots at shot_destx, shot_desty. The better he is, the more the ball curls, and a good one keeps it low more
often. PenSkills of his team give the force.
================
*/
void pen_taking(short player)
{
    long angle;    // our name
    short height;
    spinfo *item;

    item = &sprite[player];

    clear_offside_flags();

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);

    if (Animation(player, 38, 2, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
        return;
    }

    if (item->MotionFrame >= 22 && ball_with_keeper == 0 && item->Struck == 0 && item->action == ACTION_PEN_TAKING) {
        item->Struck = 1;
        player_last_kick = 0;

        if (shot_destx < CENTRELINE_X) {
            curl_timer = 10;
            curl_timer += rand() % (item->Shooting + item->Deadball + item->Composure + 1) / 8;
            curl_x = (item->Shooting + item->Deadball + item->Composure) / 2 * 120;
        } else {
            curl_timer = 10;
            curl_timer += rand() % (item->Shooting + item->Deadball + item->Composure + 1) / 8;
            curl_x = -((item->Shooting + item->Deadball + item->Composure) / 2 * 120);
        }

        if (rand() % 200 < item->Shooting + item->Deadball + item->Composure) {
            height = rand() % 100;
        } else {
            height = rand() % 200;
        }

        shot_destx -= curl_x / 12000 * curl_timer;
        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, shot_destx, shot_desty);
        AngleToCoords(angle, PenSkills[team] + 100, 256);
        xvball = MoveX * 6144;
        yvball = -MoveY * 5632;
        zvball = height * 3840 + 0x50000;

        penalty_timer = 50;
        game_status = STATUS_GAME_IN_PROGRESS;
        game_timer = 0;
        IngameSFX(3);
        set_offside_flags(player);
        item->kicked = 16;
        ball_kicked = 16;
        player_last_touch = player;
        last_team[team] = player;
        player_that_shot = player;
        PenTaker = player;
        item->Shots++;
        item->PensTaken++;
        LogShot(player);
        shots_team[player / 16]++;
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
    } else if (item->Struck == 0) {
        MovementWithDirection(player, 160, item->bdir, 1);
    }
}

/*
================
player_corner_defend

The defender goes to his place for a corner and looks at the ball there until the match goes on
================
*/
void player_corner_defend(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000) < 6) {
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            NewAction(player, ACTION_PLAYER_STANDING);
            return;
        }
        LookInDirection(player, item->bdir);
        return;
    }

    player_tactical(player);
    item->action = ACTION_PLAYER_CORNER_DEFEND;
}

/*
================
player_calling

The player calls for the ball with a raised arm, and then goes on with what he did before, which stands in his saction
================
*/
void player_calling(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->saction == ACTION_PLAYER_CALLING) {
        NewAction(player, ACTION_PLAYER_STANDING);
    }
    Animation(player, 3, 1, item->saction);
}

/*
================
player_limber1

Does nothing
================
*/
void player_limber1(short player)
{
}

/*
================
player_disapointed1

Does nothing
================
*/
void player_disapointed1(short player)
{
}

/*
================
player_dribble_pass

The dribbling player passes the ball to pass_destx, pass_desty without stopping, like player_running_pass
================
*/
void player_dribble_pass(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty), 0);

    if (item->Info == 2) {
        if (Animation(player, 23, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 20, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 15 && item->Info != 2) || (item->MotionFrame < 21 && item->Info == 2))) {
        if (item->MotionFrame < 13 && item->Info == 0) {
            item->timer += 9;
            Movement(player, 125 - item->timer, 0);
        }
        if (item->MotionFrame < 12 && item->Info == 2) {
            item->timer += 10;
            Movement(player, 125 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 14 && item->MotionFrame < 24 && item->Info != 2) ||
            (item->MotionFrame > 20 && item->MotionFrame < 30 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 200 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 200 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 400 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 400 + 1));

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 120 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 150 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 140 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0xA000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_passed_to = pass_to;
        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribble_backheel

The dribbling player passes the ball with his heel to pass_destx, pass_desty, which lies behind him
================
*/
void player_dribble_backheel(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, (FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty) + 128) & 0xFF, 0);
    if (Animation(player, 26, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->poss && item->MotionFrame < 21) {
        CentreBall(player);
    }

    if (item->MotionFrame > 20 && item->MotionFrame < 30 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        if (pass_distance * 2 > 2000) {
            pass_distance = 1000;
        }
        ball_to_point(pass_destx, pass_desty, pass_distance * 200 + 0x4000, 2500 - pass_distance * 2);

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            item->PassesTo[sprite[pass_to].Shirt - 1]++;
            pass_style = 0;
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);
        player_passed_to = pass_to;
        player_that_passed = player;
        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_backheel

The running player passes the ball with his heel to pass_destx, pass_desty, which lies behind him
================
*/
void player_run_backheel(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, (FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty) + 128) & 0xFF, 0);
    if (Animation(player, 27, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->poss && item->MotionFrame < 18) {
        CentreBall(player);
    }

    if (item->MotionFrame > 17 && item->MotionFrame < 27 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        if (pass_distance * 2 > 2000) {
            pass_distance = 1000;
        }
        ball_to_point(pass_destx, pass_desty, pass_distance * 200 + 0x4000, 2600 - pass_distance * 2);

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            item->PassesTo[sprite[pass_to].Shirt - 1]++;
            pass_style = 0;
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);
        player_passed_to = pass_to;
        player_that_passed = player;
        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_alert_defend

The defender stands ready in the way of the opponent who has the ball. He goes for the ball when the opponent wants to go another way than past him
or when he is nearly as close to the ball himself, and back to his place when the opponents lose it.
================
*/
void player_alert_defend(short player)
{
    short direction;
    int angle;    // our name
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(item->xpos, item->ypos, predicted_xpos, predicted_ypos), 0);
    Animation(player, 1, 1, ACTION_PLAYER_RUNNING_TO_BALL);
    if (item->frame > 30) {
        item->frame = 30;
    }

    if (game_status >= STATUS_ACTIVATE_THROW_IN || controlled_player[team ^ 1] == 255 || possession == team) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }

    ControlCheck(team ^ 1);
    direction = FindIdealDirection(controlled_player[team ^ 1], 1, team ^ 1);
    angle = abs(FindDirection256(sprite[controlled_player[team ^ 1]].xpos, sprite[controlled_player[team ^ 1]].ypos,
            sprite_xpos, sprite_ypos) - direction);

    if ((angle < 17 || angle > 239) && item->realdist * 75 / 100 >= sprite[controlled_player[team ^ 1]].realdist) {
        return;
    }
    NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
}

/*
================
player_handball

The player touches the ball with his hand. The referee gives a free kick, unless he favours the team, and shows the red card when he has seen it
well.
================
*/
void player_handball(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);

    if (Animation(player, 66, item->Struck + 1, ACTION_PLAYER_STANDING)) {
        if (item->Struck == 0 && AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 12, 140) == 0) {
            item->Struck = 1;

            AngleToCoords(item->dir, 0x10000, 256);
            xvball = MoveX;
            yvball = -MoveY;
            if (zball >= 300) {
                zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
            } else {
                zvball = chest_table[zball / 10] * 10;
            }

            if (CheckBias(team) == 0) {
                item->Handballs++;
                InfoBar(13, 0, 0);
                if (rand() % 200 < referee_sight && players_lost[team] < 4) {
                    referee_action = EXTRA_REFEREE_IS_YELLOW;
                }
                item->MinorFouls++;
                victim_player = player_last_touch;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite_xpos;
                freekick_y = sprite_ypos;
                fouling_team = team;
                fouling_player = player;
            }
        }
    }
}

/*
================
player_react_left

The player reaches for a ball on his left. His Control decides whether it falls at his feet or springs away.
================
*/
void player_react_left(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);
    if (Animation(player, 55, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000) == 0) {    // BUG: only when he is there already; player_react_right has it right
        MovementWithDirection(player, 125, FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY), 8);
    }

    if (item->Struck == 0 && AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 20, 140) == 0) {
        item->Struck = 1;

        if (rand() % 100 < GetStatMutate(player, item->Control)) {
            AngleToCoords(item->dir, 0xE000, 256);
            item->ControlledBall++;
        } else {
            AngleToCoords(item->dir, 0x38000, 256);
            item->FailedToControl++;
        }

        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = chest_table[zball / 10] * 10;
        }
        NewTouch(player);
    }
}

/*
================
player_react_right

The player reaches for a ball on his right. His Control decides whether it falls at his feet or springs away.
================
*/
void player_react_right(short player)
{
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, item->bdir, 0);
    if (Animation(player, 54, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        MovementWithDirection(player, 125, FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY), 8);
    }

    if (item->Struck == 0 && AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 20, 140) == 0) {
        item->Struck = 1;

        if (rand() % 100 < GetStatMutate(player, item->Control)) {
            AngleToCoords(item->dir, 0xE000, 256);
            item->ControlledBall++;
        } else {
            AngleToCoords(item->dir, 0x38000, 256);
            item->FailedToControl++;
        }

        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = chest_table[300] * 10;    // BUG: the table ends in front of this entry
        } else {
            zvball = chest_table[zball / 10] * 10;
        }
        NewTouch(player);
    }
}

/*
================
player_back_heading

The player jumps and lets the ball glance off the back of his head, so that it flies on behind him
================
*/
void player_back_heading(short player)
{
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 51, 1, ACTION_PLAYER_STANDING) == 0) {
        return;
    }

    item->zpos = item->Heading * 50 / 23 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 23) {
        Animation(player, 51, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 22 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        AngleToCoords((item->dir + 128) & 0xFF, (ball_speed + 1) * 0xB000, 256);
        xvball = MoveX;
        yvball = -MoveY;
        if (zball >= 300) {
            zvball = power_header_table[300];    // BUG: the table ends in front of this entry
        } else {
            zvball = power_header_table[zball / 10];
        }

        LogHeader(player);
        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        player_that_assisted = player;
        assisted_timer = 300;
    }
}

/*
================
player_directional_heading

The player jumps and heads the ball at the goal when it is near, or to a team mate whom he has chosen before the jump, or else in the direction in
which the team wants to go. A ball above his head just drops down again.
================
*/
void player_directional_heading(short player)
{
    static short pass = -1;
    static short pass_angle;
    long angle;
    short dist;
    short direction;    // our name
    short half;    // our name
    spinfo *item;

    item = &sprite[player];

    angle = FindIdealDirection(player, 0, team);

    if (goal_distance < 400) {
        pass = -1;
        angle = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
    } else if (pass < 1) {
        pass = CheckForHeader(player);
        if (pass >= 0) {
            pass_angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass].xpos, sprite[pass].ypos);
        } else {
            angle = FindIdealDirection(player, 1, team);
        }
    } else {
        angle = pass_angle;
    }

    TurnToPoint(player, angle, 0);
    if (Animation(player, 49, 1, ACTION_PLAYER_STANDING) == 0) {
        pass = -1;
        return;
    }

    item->zpos = item->Heading * 50 / 31 * item->MotionFrame / 100;
    half = item->Heading / 2;
    if (item->zpos > half) {
        item->zpos = half - (item->zpos - half);
    }
    item->zpos *= 2;
    if (item->zpos < 0) {
        item->zpos = 0;
    }

    if (item->Struck == 0 && item->Info < 31) {
        Animation(player, 49, 1, ACTION_PLAYER_STANDING);
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, item->Heading / 20 + 8, item->Heading / 2 + 140);

    if (item->Struck == 0 && AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000)) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
        if (CollisionDetection(player) == 0) {
            MovementWithDirection(player, 125, direction, 8);
        }
    }

    if (item->Struck == 0 && zball > 70 && dist == 0 && item->MotionFrame > 30 && ball_with_keeper == 0) {
        item->Struck = 1;
        check_offside_flags(player);
        player_last_kick = 0;

        if (pass >= 0 && pass / 16 == team) {
            pass_destx = sprite[pass].xpos;
            pass_desty = sprite[pass].ypos;
            AngleToCoords(sprite[pass].dir, 50, 256);
            pass_destx += MoveX;
            pass_desty -= MoveY;
            angle = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
            sprite[pass].ActionX = pass_destx;
            sprite[pass].ActionY = pass_desty;
            NewAction(pass, ACTION_PLAYER_RECEIVING);
        }

        LogHeader(player);
        if (zball >= item->Heading / 2 + 138) {
            zvball = 0x20000;
        } else {
            if (goal_distance < 400) {
                AngleToCoords(angle, (ball_speed + 1) * 0x11000, 256);
                if (zball >= 300) {
                    zvball = power_header_table[300];    // BUG: the table ends in front of this entry
                } else {
                    zvball = power_header_table[zball / 10];
                }
                zvball *= 3;
            } else {
                AngleToCoords(angle, (ball_speed + 1) * 0xF000, 256);
                if (zball >= 300) {
                    zvball = defensive_header_table[300];    // BUG: the table ends in front of this entry
                } else {
                    zvball = defensive_header_table[zball / 10];
                }
                zvball *= 3;
            }
            xvball = MoveX;
            yvball = -MoveY;
        }

        ball_kicked = 16;
        item->kicked = 16;
        IngameSFX(5);
        set_offside_flags(player);
        NewTouch(player);
        possession = team;
        last_team[team] = player;
        player_that_assisted = player;
        assisted_timer = 300;
        CurlIntelligence(player, -1);
    }
}

/*
================
player_intercept

The player runs to the place where the ball will come down, and back to his own place when it has come down
================
*/
void player_intercept(short player)
{
    spinfo *item;

    item = &sprite[player];

    HeadingDecisions(player);

    if (item->action != ACTION_PLAYER_INTERCEPT) {
        return;
    }

    if (zball < 140 && zvball < 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        BounceX = 0;
        BounceY = 0;
    } else {
        if (BounceX == 0) {
            return;
        }
        RunToPoint(player, BounceX, BounceY, 0);
    }
}

/*
================
player_dirty_tackle

The player goes for the legs of the opponent. Fouls are as in player_slide_tackle, but the referee always shows a card.
================
*/
void player_dirty_tackle(short player)
{
    short count;
    short loop;
    short last_man;
    short last_line;
    short skip;
    short tackle_won;
    static short skid = 0;
    spinfo *item;
    short tackling;    // our name

    item = &sprite[player];

    tackle_won = 0;
    if (sprite[player_last_touch].action == ACTION_PLAYER_FOOT_ON_BALL) {
        tackle_won = 1;
    }

    if (item->MotionFrame < 50) {
        Movement(player, 160, 8);
        PitchCheck();
    }

    if (Animation(player, 58, item->Struck + 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        skid = 0;
        return;
    }

    count = FindDistance(sprite_xpos, sprite_ypos, sprite[player_last_touch].xpos, sprite[player_last_touch].ypos);
    if (count < 16 && possession != team && item->poss == 0 && game_status == STATUS_GAME_IN_PROGRESS && item->kicked == 0 &&
            sprite[player_last_touch].action < ACTION_KEEPER_SAVE_RECOVERY && player_last_touch / 16 != team && sprite[player_last_touch].Hit == 0) {
        skip = KnockPlayer(player_last_touch, player);

        if (skid == 0) {
            skid++;
            PlaceSkid(sprite_xpos, sprite_ypos, 120, item->dir);
        }
        tackling = item->Tackling;

        if (rand() % 50 < referee_sight && sprite[player_last_touch].realdist > tackling / 12 && item->Info == 0 && skip == 0) {
            if (CheckBias(team) == 0 && tackle_won == 0 && game_status == STATUS_GAME_IN_PROGRESS) {
                item->GeneralFouls++;
                item->DirtyFouls++;
                InfoBar(15, 0, 0);
                victim_player = player_last_touch;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[player_last_touch].xpos;
                freekick_y = sprite[player_last_touch].ypos;
                fouling_team = team;
                fouling_player = player;

                if (players_lost[team] < 4 && player != position_swap_table[team][0]) {
                    rnd_number = rand() % 100;
                    if (rnd_number > referee_venom) {
                        referee_action = EXTRA_REFEREE_IS_YELLOW;
                    } else {
                        referee_action = EXTRA_REFEREE_IS_RED;
                    }

                    if (referee_action) {
                        if (team == which_way) {
                            last_line = 10000;
                        } else {
                            last_line = 0;
                        }
                        for (loop = 1; loop < 11; loop++) {
                            count = position_swap_table[team][loop];
                            if (team == which_way) {
                                if (sprite[count].ypos < last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            } else {
                                if (sprite[count].ypos > last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            }
                        }
                        if (last_man == player && sprite[35].xpos > X_SEGMENT2 && sprite[35].xpos < X_SEGMENT5) {
                            IngameSFX(20);
                            referee_action = EXTRA_REFEREE_IS_RED;
                        }
                    }
                }
            }
        }
    }

    if (ball_with_keeper == 0 && item->realdist < 16 && item->Info == 0 && zball < 70) {
        AngleToCoords(item->dir, item->Power * 3072, 256);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = 0x50000;
        item->Info = 1;
        item->kicked = 16;
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            item->TacklesWon++;
            CheckForKeyTackle(player);
            sprite[player_last_touch].GotTackled++;
        }

        ball_kicked = 16;
        sprite[player_last_touch].poss = 0;
        NewTouch(player);
        possession = team;
        last_team[team] = player;
    }

    if (item->action == ACTION_PLAYER_RUNNING_TO_BALL) {
        item->dir &= 0xFF;
    }
}

/*
================
player_takes_dive

The player lets himself fall as if he had been fouled. When the referee believes him, the nearest opponent has committed a foul; otherwise the referee
may see through it and show him the yellow card.
================
*/
void player_takes_dive(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 60, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    Movement(player, 0, 2);

    if (item->Struck == 0) {
        PlaceSkid(sprite_xpos, sprite_ypos, 100, item->dir);
        item->Struck = 1;

        if (rand() % 100 < item->Dribble || CheckBias(team)) {
            victim_player = player;
            game_status = STATUS_WAIT_FOR_FOUL;
            game_timer = 0;
            freekick_x = sprite_xpos;
            freekick_y = sprite_ypos;
            fouling_team = team ^ 1;
            fouling_player = nearest_order[team ^ 1][0];
        } else if (rand() % 100 < referee_sight && players_lost[team] < 4) {
            referee_action = EXTRA_REFEREE_IS_YELLOW;
            fouling_player = player;
            game_status = STATUS_WAIT_FOR_FOUL;
            game_timer = 0;
            freekick_x = sprite_xpos;
            freekick_y = sprite_ypos;
            fouling_team = team;
            victim_player = nearest_order[team ^ 1][0];
        }
    }
}

/*
================
player_throw_receiver

The player goes to the place where he wants to get the throw-in: backwards when it is close behind him, otherwise the faster the farther it is.
There he waits, looking at the ball. He runs after the ball as soon as it has been thrown.
================
*/
void player_throw_receiver(short player)
{
    short dist;
    short direction;
    short angle;
    short speed;    // our name
    spinfo *item;

    item = &sprite[player];

    if (item->poss || (zball == 0 && game_status == STATUS_GAME_IN_PROGRESS) || ball_speed > 1) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
        return;
    }

    dist = AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 10000);

    if (dist > 5) {
        all_in_position++;
        item->timer = 1;
        direction = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);

        if ((abs(item->dir - ((direction + 128) & 0xFF)) < 8 || abs(item->dir - ((direction + 128) & 0xFF)) > 248) && dist < 125) {
            AnimationLoop(player, 9, 1, 0);
            MovementWithDirection(player, 100, direction, 1);
        } else {
            TurnToPoint(player, direction, 0);
            angle = abs(direction - item->dir);
            if (angle > 128) {
                angle = 256 - angle;
            }

            if (dist > 32 && angle < 32) {
                AnimationLoop(player, 8, 1, 0);
                Movement(player, 160, 1);
            } else if (dist > 16 && angle < 48) {
                AnimationLoop(player, 7, 1, 0);
                Movement(player, 125, 1);
            } else {
                TurnToPoint(player, direction, 0);
                speed = dist * 100 / 16;
                speed = speed * 64 / 100;
                AnimationLoop(player, 6, 1, 0);
                Movement(player, speed, 1);
            }
        }
    } else {
        item->Struck++;
        TurnToPoint(player, item->bdir, 0);
        if (item->timer == 1) {
            item->frame = 0;
            item->timer = 0;
        }
        Animation(player, 1, 1, ACTION_PLAYER_RUNNING_TO_BALL);
        if (item->frame > 30) {
            item->frame = 30;
        }
    }

    HeadingDecisions(player);
}

/*
================
player_side_foot_shot

The player shoots at shot_destx, shot_desty with the inside of his foot: low (Info 0) or high (Info 1). A good shot from far away goes higher.
================
*/
void player_side_foot_shot(short player)
{
    short ideal;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);

    if (item->Info == 0) {
        if (Animation(player, 19, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 22, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (((item->MotionFrame > 15 && item->MotionFrame < 25 && item->Info == 0) ||
            (item->MotionFrame > 30 && item->MotionFrame < 40 && item->Info == 1)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 2 + 70 + item->Shooting / 2, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = (rand() % (GetStatMutate(player, item->Intelligence) + 1) * 256 + 0xB000) * 10;
        } else {
            FindGoalDistance(player, team);
            if (GetRandOf(item->Shooting, 100) < item->Shooting) {
                ideal = YARD_SCALE * 25 - goal_distance;
                if (ideal < 0) {
                    ideal = 0;
                }
                ideal *= 50;
                zvball = (0x1C000 - ideal - rand() % (GetStatMutate(player, item->Intelligence) + 1) * 1280) * 10;
            } else {
                zvball = (0x1C000 - rand() % (GetStatMutate(player, item->Intelligence) + 1) * 1280) * 10;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Shots++;
        LogShot(player);
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        shots_team[player / 16]++;
        player_that_shot = player;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
        CurlIntelligence(player, shot_destx);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_side_foot_shot

The running player shoots at shot_destx, shot_desty with the inside of his foot, like player_side_foot_shot, but harder
================
*/
void player_run_side_foot_shot(short player)
{
    short ideal;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);

    if (item->Info == 0) {
        if (Animation(player, 20, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 15) {
            Movement(player, 0, 1);
            CentreBall(player);
        }
    } else {
        if (Animation(player, 23, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 21) {
            Movement(player, 0, 1);
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 14 && item->MotionFrame < 24 && item->Info == 0) ||
            (item->MotionFrame > 20 && item->MotionFrame < 30 && item->Info == 1)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 2 + 90 + item->Shooting / 2, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = (rand() % (GetStatMutate(player, item->Intelligence) + 1) * 256 + 0xB000) * 10;
        } else {
            FindGoalDistance(player, team);
            if (GetRandOf(item->Shooting, 100) < item->Shooting) {
                ideal = YARD_SCALE * 25 - goal_distance;
                if (ideal < 0) {
                    ideal = 0;
                }
                ideal *= 50;
                zvball = (0x1C000 - ideal - rand() % (GetStatMutate(player, item->Intelligence) + 1) * 1280) * 10;
            } else {
                zvball = (0x1C000 - rand() % (GetStatMutate(player, item->Intelligence) + 1) * 1280) * 10;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Shots++;
        LogShot(player);
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        shots_team[player / 16]++;
        player_that_shot = player;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
        CurlIntelligence(player, shot_destx);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_slide_shot

The player slides at a low ball and kicks it in the direction in which the team wants to go
================
*/
void player_slide_shot(short player)
{
    static short skid = 0;
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindIdealDirection(player, 1, team), 0);

    if (item->MotionFrame < 40) {
        Movement(player, 160, 8);
        PitchCheck();
    }

    if (Animation(player, 59, item->Struck + 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        skid = 0;
        item->dir &= 0xFF;
        return;
    }

    if (skid == 0) {
        skid++;
        PlaceSkid(sprite_xpos, sprite_ypos, 100, item->dir);
    }

    if (ball_with_keeper == 0 && item->realdist < 16 && item->Struck == 0 && zball < 70) {
        AngleToCoords(FindIdealDirection(player, 1, team), (item->Power + rand() % 100) * 3840, 256);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = rand() % 512 * 2560;
        item->Struck = 1;
        item->kicked = 16;
        ball_kicked = 16;
        set_offside_flags(player);
        sprite[player_last_touch].poss = 0;
        NewTouch(player);
        player_last_touch = player;
        possession = team;
        last_team[team] = player;
    }
}

/*
================
player_keeper_collision

The player falls over the goalkeeper
================
*/
void player_keeper_collision(short player)
{
    Animation(player, 60, 2, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 0, 3);
}

/*
================
player_curl_shot

The player shoots at shot_destx, shot_desty with a curl, which bends the ball away from the middle of the pitch
================
*/
void player_curl_shot(short player)
{
    short ideal;    // our name
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);
    if (Animation(player, 22, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->MotionFrame > 30 && item->MotionFrame < 40 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 2 + 90 + item->Shooting / 2, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        FindGoalDistance(player, team);
        ideal = YARD_SCALE * 25 - goal_distance;
        if (ideal < 1) {
            ideal = 1;
        }
        ideal *= 50;

        zvball = (0x1C000 - ideal) * 10;
        curl_y = 0;
        curl_z = 0;
        if (sprite_xpos < CENTRELINE_X) {
            curl_x = -8000;
        } else {
            curl_x = 8000;
        }
        curl_timer = 30;

        item->Shots++;
        item->Struck = 1;
        item->kicked = 16;
        LogShot(player);
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        shots_team[player / 16]++;
        player_that_shot = player;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_curl_shot

The running player shoots at shot_destx, shot_desty with a curl, like player_curl_shot
================
*/
void player_run_curl_shot(short player)
{
    short ideal;    // our name
    spinfo *item;

    item = &sprite[player];

    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), 0);
    if (Animation(player, 23, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->poss && item->MotionFrame < 21) {
        Movement(player, 0, 1);
        CentreBall(player);
    }

    if (item->MotionFrame > 20 && item->MotionFrame < 30 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        AngleToCoords(FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty), item->Power / 2 + 90 + item->Shooting / 2, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        FindGoalDistance(player, team);
        ideal = YARD_SCALE * 25 - goal_distance;
        if (ideal < 1) {
            ideal = 1;
        }
        ideal *= 50;

        zvball = (0x1C000 - ideal) * 10;
        curl_y = 0;
        curl_z = 0;
        if (sprite_xpos < CENTRELINE_X) {
            curl_x = -8000;
        } else {
            curl_x = 8000;
        }
        curl_timer = 30;

        item->Shots++;
        item->Struck = 1;
        item->kicked = 16;
        LogShot(player);
        shot_from_x = sprite[35].xpos;
        shot_from_y = sprite[35].ypos;
        shot_frame = frame_count;
        shots_team[player / 16]++;
        player_that_shot = player;
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_short

The player comes short for a free kick, throw-in or corner: he runs to his place near the ball and waits there, looking at it
================
*/
void player_run_short(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 10000) >= 6) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
        AnimationLoop(player, 7, 1, 0);
        Movement(player, 125, 1);
    } else {
        LookInDirection(player, item->bdir);
    }

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
LogHeader

Counts a header for the player: as an attacking one in the half that his team attacks, and as a defensive one in the other half
================
*/
void LogHeader(short Player)
{
    if (team == which_way) {
        if (yball < CENTRELINE_Y) {
            sprite[Player].DefensiveHeadersWon++;
        } else {
            sprite[Player].AttackingHeadersWon++;
        }
    } else {
        if (yball < CENTRELINE_Y) {
            sprite[Player].AttackingHeadersWon++;
        } else {
            sprite[Player].DefensiveHeadersWon++;
        }
    }
}

/*
================
player_pass_right

The player passes the ball to pass_destx, pass_desty with his right foot, without turning to it first. The kinds of pass are those of player_passed,
and the ball misses its aim the more, the farther it goes and the worse he passes.
================
*/
void player_pass_right(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (Animation(player, 122, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->MotionFrame == 23 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        if (pass_distance < 1) {
            pass_distance = 1;
        }
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (item->Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (item->Info == 1 || item->Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (item->Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (item->Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (item->Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 60 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_pass_left

The player passes the ball to pass_destx, pass_desty with his left foot, like player_pass_right
================
*/
void player_pass_left(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (Animation(player, 125, 1, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    if (item->MotionFrame == 15 && ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        if (pass_distance < 1) {
            pass_distance = 1;
        }
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (item->Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (item->Info == 1 || item->Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (item->Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (item->Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (item->Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 60 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        find_ball_dir();

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribble_pass_right

The dribbling player passes the ball to pass_destx, pass_desty with his right foot, like player_pass_right, and slows down meanwhile
================
*/
void player_dribble_pass_right(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (item->Info == 2) {
        if (Animation(player, 128, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 123, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 24 && item->Info != 2) || (item->MotionFrame < 16 && item->Info == 2))) {
        if (item->MotionFrame < 80 && item->Info != 2) {
            item->timer++;
            Movement(player, 125 - item->timer, 0);
        }
        if (item->MotionFrame < 57 && item->Info == 2) {
            item->timer += 2;
            Movement(player, 125 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 23 && item->MotionFrame < 33 && item->Info != 2) ||
            (item->MotionFrame > 15 && item->MotionFrame < 25 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        if (pass_distance < 1) {
            pass_distance = 1;
        }
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 60 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_passed_to = pass_to;
        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribble_pass_left

The dribbling player passes the ball to pass_destx, pass_desty with his left foot, like player_dribble_pass_right
================
*/
void player_dribble_pass_left(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (item->Info == 2) {
        if (Animation(player, 130, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 126, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 22 && item->Info != 2) || (item->MotionFrame < 20 && item->Info == 2))) {
        if (item->MotionFrame < 78 && item->Info != 2) {
            item->timer++;
            Movement(player, 125 - item->timer, 0);
        }
        if (item->MotionFrame < 58 && item->Info == 2) {
            item->timer += 2;
            Movement(player, 125 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 21 && item->MotionFrame < 31 && item->Info != 2) ||
            (item->MotionFrame > 19 && item->MotionFrame < 29 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        if (pass_distance < 1) {
            pass_distance = 1;
        }
        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 60 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_passed_to = pass_to;
        player_that_assisted = player;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_pass_right

The running player passes the ball to pass_destx, pass_desty with his right foot, like player_dribble_pass_right
================
*/
void player_run_pass_right(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (item->Info == 2) {
        if (Animation(player, 129, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 124, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 28 && item->Info != 2) || (item->MotionFrame < 17 && item->Info == 2))) {
        if (item->MotionFrame < 83 && item->Info != 2) {
            item->timer++;
            Movement(player, 160 - item->timer, 0);
        }
        if (item->MotionFrame < 57 && item->Info == 2) {
            item->timer += 2;
            Movement(player, 160 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 27 && item->MotionFrame < 37 && item->Info != 2) ||
            (item->MotionFrame > 16 && item->MotionFrame < 26 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 60 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_pass_left

The running player passes the ball to pass_destx, pass_desty with his left foot, like player_dribble_pass_right
================
*/
void player_run_pass_left(short player)
{
    short inaccuracy;
    spinfo *item;

    item = &sprite[player];

    DebugPassing(player);

    if (item->Info == 2) {
        if (Animation(player, 131, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    } else {
        if (Animation(player, 127, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
    }

    if (item->poss && ((item->MotionFrame < 18 && item->Info != 2) || (item->MotionFrame < 21 && item->Info == 2))) {
        if (item->MotionFrame < 61 && item->Info != 2) {
            item->timer += 2;
            Movement(player, 160 - item->timer, 0);
        }
        if (item->MotionFrame < 100 && item->Info == 2) {
            item->timer++;
            Movement(player, 160 - item->timer, 0);
        }
        CentreBall(player);
    }

    if (((item->MotionFrame > 17 && item->MotionFrame < 27 && item->Info != 2) ||
            (item->MotionFrame > 20 && item->MotionFrame < 30 && item->Info == 2)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        inaccuracy = 100 - item->Passing;
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }
        pass_destx += rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_destx -= rand() % (inaccuracy * (pass_distance / 160 + 1));
        pass_desty += rand() % (inaccuracy * (pass_distance / 320 + 1));
        pass_desty -= rand() % (inaccuracy * (pass_distance / 320 + 1));

        FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

        if (sprite[player].Info == 0) {
            if (pass_distance * 2 > 2000) {
                pass_distance = 1000;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 80 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 1 || sprite[player].Info == 4) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            if (sprite[player].Info == 4) {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 100 / 45);
            } else {
                ball_to_point(pass_destx, pass_desty, pass_distance * 110 + 0x4000, 2300 - pass_distance * 2);
            }
        } else if (sprite[player].Info == 3) {
            if (pass_distance * 2 > 1900) {
                pass_distance = 950;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 100 + 0x4000, 2400 - pass_distance * 2);
        } else if (sprite[player].Info == 2) {
            if (pass_distance > 1200) {
                pass_distance = 1200;
            }
            ball_to_point(pass_destx, pass_desty, pass_distance * 70 + 0x8000, pass_distance / 2 + 560);
        }

        if (pass_to >= 0) {
            sprite[pass_to].ActionX = pass_destx;
            sprite[pass_to].ActionY = pass_desty;
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            find_ball_dir();
            player_that_passed = player;

            if (item->Info == 1 || item->Info == 3 || item->Info == 4) {
                pass_style = 1;
                item->PassesToSpace++;
            } else {
                pass_style = 0;
                item->PassesTo[sprite[pass_to].Shirt - 1]++;
            }
        }

        item->Struck = 1;
        item->kicked = 16;
        item->Passes++;
        LogPass(player);

        player_that_assisted = player;
        player_passed_to = pass_to;
        assisted_timer = 300;
        IngameSFX(4);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribble_kick_right

The dribbling player kicks the ball at shot_destx, shot_desty with his right foot, without turning to it first. The more he has to twist and the worse
he shoots, the farther it misses. Info 0 is a low ball, 1 a high one, 2 a high one that keeps its speed from far away. Near the goal it is a shot.
================
*/
void player_dribble_kick_right(short player)
{
    short direction;
    short inaccuracy;
    short angle;
    short realangle;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 132, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 28) {
            if (item->MotionFrame < 0 || (item->MotionFrame > 53 && item->MotionFrame < 90)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 136, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 29) {
            if (item->MotionFrame < 19 || (item->MotionFrame > 46 && item->MotionFrame < 75)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 27 && item->MotionFrame < 37 && item->Info == 0) ||
            (item->MotionFrame > 28 && item->MotionFrame < 38 && item->Info != 0)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        direction = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
        FindGoalDistance(player, team);
        if (goal_distance / YARD_SCALE < 36) {
            inaccuracy = 100 - item->Shooting;
        } else {
            inaccuracy = 100 - item->Passing;
        }
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }

        angle = abs(direction - item->dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        realangle = angle / 4;
        angle = angle / 8 + angle * inaccuracy / 100;
        if (goal_distance / YARD_SCALE < 36) {
            angle *= 4;
        }
        if (goal_distance / YARD_SCALE >= 36) {
            realangle /= 4;
        }

        shot_destx += rand() % (angle + 1);
        shot_destx -= rand() % (angle + 1);
        shot_desty += rand() % (angle + 1);
        shot_desty -= rand() % (angle + 1);

        AngleToCoords(direction, 150 - realangle + item->Shooting, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40 || item->Info == 2) {
            zvball = (0x1C000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256 + 0x1C000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            zvball += rand() * 65536 % (angle + 1);
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_dribble_kick_left

The dribbling player kicks the ball at shot_destx, shot_desty with his left foot, like player_dribble_kick_right
================
*/
void player_dribble_kick_left(short player)
{
    short direction;
    short inaccuracy;
    short angle;
    short realangle;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 134, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 19) {
            if (item->MotionFrame < 0 || (item->MotionFrame > 49 && item->MotionFrame < 76)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 138, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 15) {
            if (item->MotionFrame < 11 || (item->MotionFrame > 27 && item->MotionFrame < 71)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 18 && item->MotionFrame < 28 && item->Info == 0) ||
            (item->MotionFrame > 14 && item->MotionFrame < 24 && item->Info != 0)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        direction = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
        FindGoalDistance(player, team);
        if (goal_distance / YARD_SCALE < 36) {
            inaccuracy = 100 - item->Shooting;
        } else {
            inaccuracy = 100 - item->Passing;
        }
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }

        angle = abs(direction - item->dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        realangle = angle;
        angle = angle / 8 + angle * inaccuracy / 100;
        if (goal_distance / YARD_SCALE < 36) {
            angle *= 4;
        }
        if (goal_distance / YARD_SCALE >= 36) {
            realangle /= 4;
        }

        shot_destx += rand() % (angle + 1);
        shot_destx -= rand() % (angle + 1);
        shot_desty += rand() % (angle + 1);
        shot_desty -= rand() % (angle + 1);

        AngleToCoords(direction, 150 - realangle + item->Shooting, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40 || item->Info == 2) {
            zvball = (0x1C000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256 + 0x1C000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            zvball += rand() * 65536 % (angle + 1);
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_kick_right

The running player kicks the ball at shot_destx, shot_desty with his right foot, like player_dribble_kick_right, but harder
================
*/
void player_run_kick_right(short player)
{
    short direction;
    short inaccuracy;
    short angle;
    short realangle;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 133, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 28) {
            if (item->MotionFrame < 22 || (item->MotionFrame > 44 && item->MotionFrame < 95)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 137, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 24) {
            if (item->MotionFrame < 17 || (item->MotionFrame > 30 && item->MotionFrame < 76)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 27 && item->MotionFrame < 37 && item->Info == 0) ||
            (item->MotionFrame > 23 && item->MotionFrame < 33 && item->Info != 0)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        direction = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
        FindGoalDistance(player, team);
        if (goal_distance / YARD_SCALE < 36) {
            inaccuracy = 100 - item->Shooting;
        } else {
            inaccuracy = 100 - item->Passing;
        }
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }

        angle = abs(direction - item->dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        realangle = angle;
        angle = angle / 8 + angle * inaccuracy / 100;
        if (goal_distance / YARD_SCALE < 36) {
            angle *= 6;
        }
        if (goal_distance / YARD_SCALE >= 36) {
            realangle /= 4;
        }

        shot_destx += rand() % (angle + 1);
        shot_destx -= rand() % (angle + 1);
        shot_desty += rand() % (angle + 1);
        shot_desty -= rand() % (angle + 1);

        AngleToCoords(direction, 170 - realangle + item->Shooting, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        FindGoalDistance(player, team);
        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40 || item->Info == 2) {
            zvball = (0x1C000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256 + 0x1C000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            zvball += rand() * 65536 % (angle + 1);
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_run_kick_left

The running player kicks the ball at shot_destx, shot_desty with his left foot, like player_dribble_kick_right, but harder
================
*/
void player_run_kick_left(short player)
{
    short direction;
    short inaccuracy;
    short angle;
    short realangle;
    spinfo *item;

    item = &sprite[player];

    if (item->Info == 0) {
        if (Animation(player, 135, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 30) {
            if (item->MotionFrame < 31 || (item->MotionFrame > 41 && item->MotionFrame < 59)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    } else {
        if (Animation(player, 139, 2, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->poss && item->MotionFrame < 18) {
            if (item->MotionFrame < 12 || (item->MotionFrame > 26 && item->MotionFrame < 77)) {
                Movement(player, 0, 1);
            }
            CentreBall(player);
        }
    }

    if (((item->MotionFrame > 29 && item->MotionFrame < 39 && item->Info == 0) ||
            (item->MotionFrame > 17 && item->MotionFrame < 27 && item->Info != 0)) &&
            ball_with_keeper == 0 && item->Struck == 0 && item->poss) {
        player_last_kick = player;

        direction = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
        FindGoalDistance(player, team);
        if (goal_distance / YARD_SCALE < 36) {
            inaccuracy = 100 - item->Shooting;
        } else {
            inaccuracy = 100 - item->Passing;
        }
        if (inaccuracy < 1) {
            inaccuracy = 1;
        }

        angle = abs(direction - item->dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        realangle = angle;
        angle = angle / 8 + angle * inaccuracy / 100;
        if (goal_distance / YARD_SCALE < 36) {
            angle *= 6;
        }
        if (goal_distance / YARD_SCALE >= 36) {
            realangle /= 4;
        }

        shot_destx += rand() % (angle + 1);
        shot_destx -= rand() % (angle + 1);
        shot_desty += rand() % (angle + 1);
        shot_desty -= rand() % (angle + 1);

        AngleToCoords(direction, 170 - realangle + item->Shooting, 256);
        xvball = MoveX * 4096;
        yvball = -MoveY * 4096;

        if (item->Info == 0) {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 1)) * 256 + 0xB000) * 10;
        } else if (goal_distance <= YARD_SCALE * 40 || item->Info == 2) {
            zvball = (0x1C000 - (item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256) * 10;
        } else {
            zvball = ((item->Intelligence / 2 + rand() % (item->Intelligence / 2 + 100)) * 256 + 0x1C000) * 10;
            xvball = xvball * 60 / 100;
            yvball = yvball * 60 / 100;
        }

        item->Struck = 1;
        item->kicked = 16;

        if (goal_distance / YARD_SCALE < 36) {
            zvball += rand() * 65536 % (angle + 1);
            item->Shots++;
            LogShot(player);
            shot_from_x = sprite[35].xpos;
            shot_from_y = sprite[35].ypos;
            shot_frame = frame_count;
            shots_team[player / 16]++;
            player_that_shot = player;
        }

        CurlIntelligence(player, shot_destx);
        IngameSFX(3);
        ball_kicked = 16;
        set_offside_flags(player);
    } else if (ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_lollypop1_right

The player steps over the ball with his right foot and then takes it along in the new direction
================
*/
void player_lollypop1_right(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 140, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        controlled_player[team] = player;
        return;
    }

    if (item->MotionFrame < 36) {
        if (item->MotionFrame < 30) {
            Movement(player, 18, 1);
        }
        if (item->poss) {
            CentreBall(player);
        }
    } else {
        MovementWithDirection(player, 100, item->facing, 10);
    }

    if (item->MotionFrame >= 35 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 4);
        }
    }
}

/*
================
player_lollypop1_left

The player steps over the ball with his left foot and then takes it along in the new direction
================
*/
void player_lollypop1_left(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (Animation(player, 141, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = item->facing;
        controlled_player[team] = player;
        return;
    }

    if (item->MotionFrame < 32) {
        if (item->MotionFrame < 24) {
            Movement(player, 18, 1);
        }
        if (item->poss) {
            CentreBall(player);
        }
    } else {
        MovementWithDirection(player, 100, item->facing, 10);
    }

    if (item->MotionFrame >= 31 && item->Struck == 0) {
        if (item->poss) {
            PushVelocity(item->facing, player, 4);
        }
    }
}

/*
================
DebugPassing

Does nothing
================
*/
void DebugPassing(short player)
{
}
