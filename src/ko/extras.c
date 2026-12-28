// extras.c -- the referee and the linesmen

#include "common.h"

extra_func extra_table[] = {
    no_extra, referee_on_patrol, linesman1_on_patrol, linesman2_on_patrol, referee_leaving, linesman_leaving,
    referee_is_whistling, referee_is_tick_off, referee_is_yellow, referee_is_red, linesman1_is_flagging,
    linesman2_is_flagging, linesman1_is_flag_throw, linesman2_is_flag_throw, unused, official_needs_bath
};

/*
================
extra_actions

Lets the referee run his action and updates his position
================
*/
void extra_actions(void)
{
    short count;

    for (count = 32; count < 33; count++) {
        sprite_xpos = sprite[count].xpos;
        sprite_ypos = sprite[count].ypos;
        sprite_xpos_long = sprite[count].xpos_long;
        sprite_ypos_long = sprite[count].ypos_long;

        extra_table[sprite[count].action](count);
        if (count > 32) {    // never true: the loop ends in front of the linesmen, 33 and 34
            sprite[count].MotionNum = -1;
        }

        sprite[count].xpos_long = sprite_xpos_long;
        sprite[count].ypos_long = sprite_ypos_long;
        sprite[count].xpos = sprite_xpos_long / 65536;
        sprite[count].ypos = sprite_ypos_long / 65536;
    }
}

/*
================
no_extra

Does nothing
================
*/
void no_extra(short player)
{
}

/*
================
referee_on_patrol

The referee follows the game: he stays 200 units beside the ball, takes a corner position during corners, and watches the ball once he is there
================
*/
void referee_on_patrol(short player)
{
    short target_x;
    short target_y;

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        referee_action = 0;
    }

    target_y = sprite[35].ypos;
    if (target_y < CENTRELINE_Y) {
        target_y += 200;
    } else {
        target_y -= 200;
    }

    target_x = sprite[35].xpos;
    if (target_x < TOUCHLINE_LEFT) {
        target_x = TOUCHLINE_LEFT;
    }
    if (target_x > TOUCHLINE_RIGHT) {
        target_x = TOUCHLINE_RIGHT;
    }
    if (sprite[35].xpos < CENTRELINE_X) {
        target_x += 200;
    } else {
        target_x -= 200;
    }

    if (game_status == STATUS_ACTIVATE_GOAL || game_status == STATUS_WAIT_FOR_KICKOFF ||
            game_status == STATUS_ACTIVATE_HALF) {
        target_x = CENTRELINE_X - YARD_SCALE * 15;
        target_y = CENTRELINE_Y - YARD_SCALE * 15;
    }

    if (game_status == STATUS_ACTIVATE_CORNER) {
        if (sprite_ypos < CENTRELINE_Y) {
            if (sprite[35].xpos < CENTRELINE_X) {
                target_x = PENALTY_AREA_RIGHT;
                target_y = PENALTY_AREA_TOP;
            } else {
                target_x = PENALTY_AREA_LEFT;
                target_y = PENALTY_AREA_TOP;
            }
        } else {
            if (sprite[35].xpos < CENTRELINE_X) {
                target_x = PENALTY_AREA_RIGHT;
                target_y = PENALTY_AREA_BOTTOM;
            } else {
                target_x = PENALTY_AREA_LEFT;
                target_y = PENALTY_AREA_BOTTOM;
            }
        }

        if (sprite_xpos > target_x - 3 && sprite_ypos > target_y - 3 && sprite_xpos < target_x + 3 &&
                sprite_ypos < target_y + 3) {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
            TurnToPoint(player, sprite[player].bdir, 0);
            LookInDirection(player, sprite[player].dir);
        } else {
            all_in_position++;
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
            TurnToPoint(player, sprite[player].bdir, 0);
            AnimationLoop(player, 6, 1, 0);
            Movement(player, 64, 1);
        }
    } else {
        if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 10000) != 0) {
            all_in_position++;
            if (sprite_xpos < TUNNELX) {
                sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
            } else {
                sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
            }
            TurnToPoint(player, sprite[player].bdir, 0);
            AnimationLoop(player, 6, 1, 0);
            Movement(player, 64, 1);
        } else {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);
            TurnToPoint(player, sprite[player].bdir, 0);
            LookInDirection(player, sprite[player].dir);
        }
    }
}

/*
================
linesman1_on_patrol

The linesman of the left touchline stays level with the ball in the lower half of the pitch, and stands beside a throw-in or a corner
================
*/
void linesman1_on_patrol(short player)
{
    short target_x;
    short target_y;
    short dist;    // our name

    target_x = TOUCHLINE_LEFT - 32;

    target_y = sprite[35].ypos;
    if (target_y < CENTRELINE_Y) {
        target_y = CENTRELINE_Y;
    } else if (target_y > GOALLINE_BOTTOM) {
        target_y = GOALLINE_BOTTOM;
    }

    if (game_status == STATUS_ACTIVATE_THROW_IN) {
        if (target_y > CENTRELINE_Y) {
            target_y = throw_in_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = throw_in_y + 64;
        }
    } else if (game_status == STATUS_ACTIVATE_CORNER) {
        if (target_y > CENTRELINE_Y) {
            target_y = corner_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = corner_y + 64;
        }
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 10000) != 0) {
        all_in_position++;
        if (sprite_xpos < TUNNELX) {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
        } else {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        }
        Movement(player, 64, 1);
        dist = abs(target_x - sprite_xpos);
        if (dist < 10) {
            TurnToPoint(player, 64, 0);

            if (sprite_ypos < target_y) {
                AnimationLoop(player, 0, 1, 0);
            } else {
                AnimationLoop(player, 0, 1, 0);
            }
        } else {
            AnimationLoop(player, 0, 1, 0);
            TurnToPoint(player, sprite[player].bdir, 0);
        }
    }
}

/*
================
linesman2_on_patrol

The linesman of the right touchline stays level with the ball in the upper half of the pitch, and stands beside a throw-in or a corner
================
*/
void linesman2_on_patrol(short player)
{
    short target_x;
    short target_y;
    short dist;    // our name

    target_x = TOUCHLINE_RIGHT + 32;

    target_y = sprite[35].ypos;
    if (target_y > CENTRELINE_Y) {
        target_y = CENTRELINE_Y;
    } else if (target_y < GOALLINE_TOP) {
        target_y = GOALLINE_TOP;
    }

    if (game_status == STATUS_ACTIVATE_THROW_IN) {
        if (target_y > CENTRELINE_Y) {
            target_y = throw_in_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = throw_in_y + 64;
        }
    } else if (game_status == STATUS_ACTIVATE_CORNER) {
        if (target_y > CENTRELINE_Y) {
            target_y = corner_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = corner_y + 64;
        }
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 10000) != 0) {
        all_in_position++;
        if (sprite_xpos < TUNNELX) {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
        } else {
            sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        }
        Movement(player, 64, 1);
        dist = abs(target_x - sprite_xpos);
        if (dist < 10) {
            TurnToPoint(player, 192, 0);

            if (sprite_ypos < target_y) {
                AnimationLoop(player, 0, 1, 0);
            } else {
                AnimationLoop(player, 0, 1, 0);
            }
        } else {
            AnimationLoop(player, 0, 1, 0);
            TurnToPoint(player, sprite[player].bdir, 0);
        }
    }
}

/*
================
referee_is_whistling

The referee blows his whistle in one of three ways (Info) and then returns to his previous action
================
*/
void referee_is_whistling(short player)
{
    sprite[player].dir = sprite[player].bdir;
    if (sprite[player].Info == 1) {
        Animation(player, 72, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 50 && sprite[player].Struck == 0) {
            IngameSFX(11);
            sprite[player].Struck++;
        }
    } else if (sprite[player].Info == 2) {
        Animation(player, 71, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 80 && sprite[player].Struck == 0) {
            IngameSFX(13);
            sprite[player].Struck++;
        }
    } else if (sprite[player].Info == 3) {
        Animation(player, 73, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 50 && sprite[player].Struck == 0) {
            IngameSFX(13);
            sprite[player].Struck++;
        }
    }

    if (sprite[player].action != EXTRA_REFEREE_IS_WHISTLING) {
        sprite[player].action = sprite[player].saction;
    }
}

/*
================
referee_is_tick_off

The referee runs to the player who has committed the foul and gives him a talking-to. The camera follows him, and goes back to the ball afterwards.
================
*/
void referee_is_tick_off(short player)
{
    static short there;
    short target_x;
    short target_y;

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 10000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = sprite[fouling_player].xpos;
        sprite[fouling_player].targety = sprite[fouling_player].ypos;
        all_in_position++;
        sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        TurnToPoint(player, sprite[player].bdir, 0);

        AnimationLoop(player, 7, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        there++;
        sprite[player].ktimer = 80;
    } else {
        TurnToPoint(fouling_player, FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos), 0);

        Animation(player, sprite[player].Info + 75, 1, EXTRA_REFEREE_ON_PATROL);

        if (sprite[fouling_player].action == ACTION_PLAYER_STANDING) {
            LookInDirection(fouling_player, FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos));
        }

        if (sprite[player].action != EXTRA_REFEREE_IS_TICK_OFF) {
            there = 0;
            referee_action = 0;
            scroll_target = 35;
        }
    }
}

/*
================
referee_is_yellow

The referee runs to the player who has committed the foul and shows him the yellow card, and the red one behind it when it is his second. If
referee_sight is 0 he goes back on patrol.
================
*/
void referee_is_yellow(short player)
{
    static short there = 0;
    short target_x;
    short target_y;

    if (referee_sight == 0) {
        sprite[player].action = EXTRA_REFEREE_ON_PATROL;
        return;
    }

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 10000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = sprite[fouling_player].xpos;
        sprite[fouling_player].targety = sprite[fouling_player].ypos;
        all_in_position++;
        sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        TurnToPoint(player, sprite[player].bdir, 0);

        AnimationLoop(player, 7, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        there++;
        if (sprite[fouling_player].yellow_card_flag == 0) {
            InfoBar(6, fouling_player, 0);
        }
        sprite[player].ktimer = 80;
        if (sprite[fouling_player].yellow_card_flag != 0) {
            IngameSFX(20);
        }
    } else {
        if (sprite[fouling_player].yellow_card_flag != 0) {
            IngameSFX(20);
        }
        if (sprite[fouling_player].action == ACTION_PLAYER_STANDING) {
            LookInDirection(fouling_player, FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos));
        }
        TurnToPoint(fouling_player, FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos), 0);

        Animation(player, 74, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].action != EXTRA_REFEREE_IS_YELLOW) {
            StoreGameEvent(GAME_EVENT_YELLOW_CARD, fouling_player / 16, fouling_player, 0);
            sprite[fouling_player].yellow_card_flag++;
            yellow_cards_team[fouling_player / 16]++;
            if (sprite[fouling_player].yellow_card_flag >= 2) {
                players_lost[fouling_player / 16]++;
                NewAction(player, EXTRA_REFEREE_IS_RED);
            } else {
                ActivateHighLight(3, 200);
                referee_action = 0;
            }
            there = 0;
            scroll_target = 35;
        }
    }
}

/*
================
referee_is_red

The referee runs to the player who has committed the foul and shows him the red card, sending him off the pitch. If referee_sight is 0 he goes
back on patrol.
================
*/
void referee_is_red(short player)
{
    static short there = 0;
    short target_x;
    short target_y;
    short loop;
    EnterGameInfoT *Info;    // our name
    short PlayersLeft = 0;    // our name

    if (referee_sight == 0) {
        sprite[player].action = EXTRA_REFEREE_ON_PATROL;
        return;
    }

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (check_proximity(target_x, target_y, 32, 1000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = sprite[fouling_player].xpos;
        sprite[fouling_player].targety = sprite[fouling_player].ypos;
        all_in_position++;
        sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        TurnToPoint(player, sprite[player].bdir, 0);

        AnimationLoop(player, 7, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        there++;
        InfoBar(7, fouling_player, 0);
        sprite[player].ktimer = 80;
    } else {
        TurnToPoint(fouling_player, FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos), 0);

        if (Animation(player, 74, 1, EXTRA_REFEREE_ON_PATROL) == 0) {
            Info = GetEnterInfo();
            if (Info->TeamInfo[fouling_player / 16].HumanManaged != OFF) {
                Football_AwaitingSubstitution[fouling_player / 16] = 1;
            }
            red_cards_team[fouling_player / 16]++;
            if (sprite[fouling_player].yellow_card_flag < 2) {
                sprite[fouling_player].red_card_flag++;
                StoreGameEvent(GAME_EVENT_RED_CARD, fouling_player / 16, fouling_player, 0);
            }
            for (loop = fouling_player / 16 * 16; loop < fouling_player / 16 * 16 + 16; loop++) {
                if (sprite[loop].disabled == 0 && sprite[loop].red_card_flag == 0 && sprite[loop].yellow_card_flag < 2) {
                    PlayersLeft++;    // guess: that the players were counted. Nothing reads it, only the three tests are proven
                }
            }
            ActivateHighLight(3, 200);
            NewAction(fouling_player, ACTION_PLAYER_NEEDS_BATH);
            there = 0;
            referee_action = 0;
            scroll_target = 35;
        }
    }
}

/*
================
linesman1_is_flagging

The linesman of the left touchline raises his flag, and then follows the ball again
================
*/
void linesman1_is_flagging(short player)
{
    TurnToPoint(player, 64, 0);
    Animation(player, 0, 1, EXTRA_LINESMAN1_ON_PATROL);
}

/*
================
linesman2_is_flagging

The linesman of the right touchline raises his flag, and then follows the ball again
================
*/
void linesman2_is_flagging(short player)
{
    TurnToPoint(player, 192, 0);
    Animation(player, 0, 1, EXTRA_LINESMAN2_ON_PATROL);
}

/*
================
linesman1_is_flag_throw

The linesman of the left touchline shows a throw-in. It looks the same for both teams.
================
*/
void linesman1_is_flag_throw(short player)
{
    TurnToPoint(player, 64, 0);
    if (which_way == possession) {
        Animation(player, 0, 1, EXTRA_LINESMAN1_ON_PATROL);
    } else {
        Animation(player, 0, 1, EXTRA_LINESMAN1_ON_PATROL);
    }
}

/*
================
linesman2_is_flag_throw

The linesman of the right touchline shows a throw-in. It looks the same for both teams.
================
*/
void linesman2_is_flag_throw(short player)
{
    TurnToPoint(player, 192, 0);
    if (which_way == possession) {
        Animation(player, 0, 1, EXTRA_LINESMAN2_ON_PATROL);
    } else {
        Animation(player, 0, 1, EXTRA_LINESMAN2_ON_PATROL);
    }
}

/*
================
referee_leaving

The referee turns towards the tunnel while away from it, without walking, and goes into it once he is there
================
*/
void referee_leaving(short player)
{
    if (check_proximity(TUNNELX, TUNNELY, 9, 1000) != 0) {
        all_in_position++;
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY);
    } else {
        sprite[player].action = EXTRA_OFFICIAL_NEEDS_BATH;
    }
}

/*
================
linesman_leaving

A linesman walks to the tunnel, and into it
================
*/
void linesman_leaving(short player)
{
    if (check_proximity(TUNNELX, TUNNELY, 9, 1000) != 0) {
        all_in_position++;
        sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY);
        TurnToPoint(player, sprite[player].bdir, 0);

        AnimationLoop(player, 6, 1, 0);
        Movement(player, 64, 1);
    } else {
        NewAction(player, EXTRA_OFFICIAL_NEEDS_BATH);
    }
}

/*
================
official_needs_bath

The referee or a linesman walks through the tunnel to its end, and stops animating once he is there
================
*/
void official_needs_bath(short player)
{
    if (check_proximity(BOTTOM_TUNNELX, TUNNELY, 9, 1000) != 0) {
        all_in_position++;
        sprite[player].bdir = FindDirection256(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY);
        TurnToPoint(player, sprite[player].bdir, 0);

        AnimationLoop(player, 6, 1, 0);
        Movement(player, 64, 1);
    } else {
        sprite[player].frame = -1;
    }
}

/*
================
CheckBias

Whether the referee overlooks a foul of a team: in 30 of 100 cases when he favours it (referee_bias), else never
================
*/
short CheckBias(short Team)
{
    if (team + 1 == referee_bias) {    // BUG: team, whose player is moved just now, instead of Team
        if (rand() % 100 < 30) {
            return 1;
        }
    }
    return 0;
}
