// global.c -- the clock and the timers of a match, the end of a half, offside, and small helpers for the players' actions and heads

#include "common.h"

static short Period_Length[] = { 45, 45, 15, 15 };
static short Period_Start[] = { 0, 45, 90, 105 };

/*
================
GetTimeSeconds

Gives the time on the clock of the match in seconds, as if each half took its real length
================
*/
int GetTimeSeconds(void)
{
    int time;    // our name

    time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
    time += Period_Start[match_portion] * 60;

    return time;
}

/*
================
GetMinutesText

Writes the minute of the match into Text and gives Text back. Before the clock runs and during a penalty shootout it is empty.
================
*/
char *GetMinutesText(char *Text)
{
    int time;

    if (clock_initialised && match_portion != 4) {
        time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
        time += Period_Start[match_portion] * 60;
        sprintf(Text, "%3d", time / 60);
        return Text;
    }

    *Text = '\0';

    return Text;
}

/*
================
GetTimeText

Writes the time of the match into Text, as minutes and seconds, and gives Text back. Before the clock runs and during a penalty shootout it is empty.
================
*/
char *GetTimeText(char *Text)
{
    long time;

    if (clock_initialised && match_portion != 4) {
        time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
        time += Period_Start[match_portion] * 60;
        sprintf(Text, "%3d:%02d", time / 60, time % 60);
        return Text;
    }

    *Text = '\0';

    return Text;
}

/*
================
intelligence_toggle

Counts down the timers of the match, once in each frame, and moves on the counters that let the players think in turns. During play the impetus of
both teams wears off, and possession_timer grows for the team that has the ball, faster when it is behind, while that of the other team goes down.
================
*/
void intelligence_toggle(void)
{
    static short impetus_timer = 0;
    short urgency;
    short desperation;

    team_toggle ^= 1;
    intelligence_cycle++;
    intelligence_cycle &= 3;

    if (parry_timer > 0) {
        parry_timer--;
    }
    if (celebration_timer > 0) {
        celebration_timer--;
    }
    if (penalty_timer > 0) {
        penalty_timer--;
    }
    if (freekick_timer > 0) {
        freekick_timer--;
    }
    if (goal_timer > 0) {
        goal_timer--;
    }
    if (spfk_timer > 0) {
        spfk_timer--;
    }

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (impetus_timer > 0) {
            impetus_timer--;
        } else {
            impetus_timer = 2400;
            if (team_impetus[0]) {
                team_impetus[0]--;
            }
            if (team_impetus[1]) {
                team_impetus[1]--;
            }
        }

        desperation = 0;
        if ((impetus_timer & 3) == 0) {
            urgency = gamegoals[possession ^ 1] - gamegoals[possession];
            if (urgency > 4) {
                urgency = 4;
            }
            if (urgency < 0) {
                urgency = -1;
                desperation = gamegoals[possession] - gamegoals[possession ^ 1];
                if (desperation > 4) {
                    desperation = 4;
                }
                desperation = 4 - desperation;
            }

            possession_timer[possession] += 1 + urgency;
            possession_timer[possession ^ 1] -= 1 + desperation;
            if (possession_timer[possession ^ 1] < 0) {
                possession_timer[possession ^ 1] = 0;
            }
            if (possession_timer[possession] > 1000) {
                possession_timer[possession] = 1000;
            }
        }
    } else if (game_status == STATUS_WAIT_FOR_KICKOFF) {
        possession_timer[possession] = 0;
        possession_timer[possession ^ 1] = 0;
    }
}

/*
================
check_sprite_actions

Counts the players who are busy: a goalkeeper who doesn't just watch the game, and everybody else who does more than run, dribble or receive the ball
================
*/
short check_sprite_actions(void)
{
    short count;
    short found;

    found = 0;
    for (count = 0; count < 32; count++) {
        if (count == position_swap_table[0][0] || count == position_swap_table[1][0]) {
            if (sprite[count].action != ACTION_KEEPER_WATCHING_GAME) {
                found++;
            }
        } else if (sprite[count].action >= ACTION_PLAYER_CROSSED_LEFT) {
            found++;
        }
    }

    return found;
}

/*
================
clear_sprite_actions

Sends all players back to their places, lets the two goalkeepers watch the game, and takes away the player whom each team controls
================
*/
void clear_sprite_actions(void)
{
    short count;

    for (count = 0; count < 32; count++) {
        sprite[count].action = ACTION_PLAYER_TACTICAL;
    }
    NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
    NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
    controlled_player[0] = 255;
    controlled_player[1] = 255;
}

/*
================
clear_possession

Notes that player has the ball, and nobody else
================
*/
void clear_possession(short player)
{
    short count;

    for (count = 0; count < 32; count++) {
        sprite[count].poss = 0;
    }
    sprite[player].poss = 1;
}

/*
================
clear_most_actions

Sends the players who only run or dribble back to their places, the goalkeepers to watching the game, and takes away the player whom each team
controls. Gives the number of the others, who are still busy; a goalkeeper counts only when he leaves the pitch or is replaced.
================
*/
short clear_most_actions(void)
{
    short found;
    short count;

    found = 0;
    for (count = 0; count < 32; count++) {
        if (sprite[count].action < ACTION_PLAYER_DOUBLE_DRIBBLE) {
            NewAction(count, ACTION_PLAYER_TACTICAL);
            sprite[count].poss = 0;
            if (count == position_swap_table[0][0] || count == position_swap_table[1][0]) {
                NewAction(count, ACTION_KEEPER_WATCHING_GAME);
            }
        } else if (sprite[count].action == ACTION_PLAYER_LEAVING || sprite[count].action == ACTION_PLAYER_NEEDS_BATH ||
                sprite[count].action == ACTION_PLAYER_SUBBED_OFF || sprite[count].action == ACTION_PLAYER_SUBBED_ON) {
            found++;
        } else if (count != position_swap_table[0][0] && count != position_swap_table[1][0]) {
            found++;
        }
    }
    controlled_player[0] = 255;
    controlled_player[1] = 255;

    return found;
}

/*
================
set_sprite_actions

Gives all 32 players the same action
================
*/
void set_sprite_actions(short action)
{
    short count;

    for (count = 0; count < 32; count++) {
        NewAction(count, action);
    }
}

/*
================
ball_to_point

Sends the ball towards a place, the faster the further away that is
================
*/
void ball_to_point(short targetx, short targety, int zvel, short power)
{
    targetx -= sprite[35].xpos;
    if (targetx < 0) {
        xvball = -abs(targetx) * power;
    } else {
        xvball = targetx * power;
    }

    targety -= sprite[35].ypos;
    if (targety < 0) {
        yvball = -abs(targety) * power;
    } else {
        yvball = targety * power;
    }
    zvball = zvel * 10;
}

/*
================
EndOfHalf

Ends a half: the referee blows his whistle and everybody leaves the pitch. After the last one about half the players of the team that has won, the
goals of the first leg included, celebrate.
================
*/
void EndOfHalf(void)
{
    short count;

    IngameSFX(11);
    sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
    sprite[32].saction = EXTRA_REFEREE_LEAVING;
    sprite[32].Info = 3;
    game_status = STATUS_ALL_LEAVE_PITCH;
    game_timer = 0;
    ball_with_keeper = 0;
    ball_with_player = 0;
    scroll_target = 35;
    sprite[33].action = EXTRA_LINESMAN_LEAVING;
    sprite[34].action = EXTRA_LINESMAN_LEAVING;
    game_timer = 0;    // a second time
    ball_status = 0;
    set_sprite_actions(ACTION_PLAYER_LEAVING);

    celebrating = 0;
    if (gamegoals[0] + GameOldGoals[0] < gamegoals[1] + GameOldGoals[1] &&
            (match_portion == 1 || match_portion == 3)) {
        for (count = 16; count < 32; count++) {
            if (rand() & 1) {
                sprite[count].action = ACTION_PLAYER_CELEBRATION;
                if (!sprite[count].disabled) {
                    goal_scorer = count;
                }
                sprite[count].Info = rand() % 2;
                IngameSFX(24);
            }
        }
    } else if (gamegoals[1] + GameOldGoals[1] < gamegoals[0] + GameOldGoals[0] &&
            (match_portion == 1 || match_portion == 3)) {
        for (count = 0; count < 16; count++) {
            if (rand() & 1) {
                sprite[count].action = ACTION_PLAYER_CELEBRATION;
                if (!sprite[count].disabled) {
                    goal_scorer = count;
                }
                sprite[count].Info = rand() % 2;
                IngameSFX(24);
            }
        }
    }

    all_in_position++;
    clock_initialised = 0;
    controlled_player[0] = 255;
    controlled_player[1] = 255;
}

/*
================
reset_clock

Sets the clock to the start of a half, game_length seconds long. At the kickoff of the match the time that has been played is cleared as well.
================
*/
void reset_clock(short game_length)
{
    clock_counter = 0;
    if (match_portion == 0) {
        game_counter = 0;
    }
    clock_max = game_length * 50;
    injury_time_flag = 0;
    injury_time = 0;
    clock_initialised = 0;
}

/*
================
Global_clock

Lets the clock of the match run on. The half ends when the injury time is over and the ball is in the middle of the pitch, or by chance elsewhere;
with GameSuddenDeath, extra time ends as soon as a team leads. For each minute it keeps at which end of the pitch the ball was more, and during play
how long each team has had it in which third.
================
*/
void Global_clock(void)
{
    long time = GetTimeSeconds() / 60;
    static long backtime = -1;
    static short possession_check = 0;
    ExitGameInfoT *Info;    // our name

    frame_count++;
    if (clock_initialised == 0 || match_portion == 4) {
        return;
    }

    if ((game_status == STATUS_GAME_IN_PROGRESS || game_status == STATUS_WAIT_FOR_GOAL) &&
            ((gamegoals[0] != gamegoals[1] && GameSuddenDeath && match_portion >= 2) ||
            (injury_time_flag && ((sprite[35].ypos < CENTRELINE_Y + 200 && sprite[35].ypos > CENTRELINE_Y - 200) ||
            rand() % 200 == 0)))) {
        EndOfHalf();
        return;
    }

    if (clock_counter >= clock_max) {
        injury_time--;
        backtime = -1;
        if (injury_time <= 0) {
            injury_time_flag = 1;
        }
    } else {
        if (time != backtime) {
            if (backtime >= 0) {
                Info = GetExitInfo();
                Info->TimeLine[backtime] = possession_check;
            }
            backtime = time;
            possession_check = 50;
        }

        if (which_way == 0) {
            if (sprite[35].ypos > PENALTY_AREA_BOTTOM - 200) {
                possession_check++;
            } else if (sprite[35].ypos < PENALTY_AREA_TOP + 200) {
                possession_check--;
            }
        } else {
            if (sprite[35].ypos > PENALTY_AREA_BOTTOM - 200) {
                possession_check--;
            } else if (sprite[35].ypos < PENALTY_AREA_TOP + 200) {
                possession_check++;
            }
        }

        if (possession_check < 0) {
            possession_check = 0;
        }
        if (possession_check > 100) {
            possession_check = 100;
        }
        clock_counter++;
        game_counter++;
    }

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (game_counter % 400 == 0) {
            AddFatigue();
        }

        if (possession == which_way) {
            if (yball >= GOALLINE_TOP + (PITCH_LENGTH / 3) * 2) {
                attack_possession_team[possession]++;
            }
            if (yball > GOALLINE_TOP + PITCH_LENGTH / 3 && yball < GOALLINE_TOP + (PITCH_LENGTH / 3) * 2) {
                midfield_possession_team[possession]++;
            }
            if (yball <= GOALLINE_TOP + PITCH_LENGTH / 3) {
                defence_possession_team[possession]++;
            }
        } else {
            if (yball >= GOALLINE_TOP + (PITCH_LENGTH / 3) * 2) {
                defence_possession_team[possession]++;
            }
            if (yball > GOALLINE_TOP + PITCH_LENGTH / 3 && yball < GOALLINE_TOP + (PITCH_LENGTH / 3) * 2) {
                midfield_possession_team[possession]++;
            }
            if (yball <= GOALLINE_TOP + PITCH_LENGTH / 3) {
                attack_possession_team[possession]++;
            }
        }

        possession_team[possession]++;
        in_play_clock++;
    }
}

/*
================
set_offside_flags

Marks the team mates of player who stand offside when he plays the ball forward. offside_timer is how long each of them takes to notice; the more
intelligent, the shorter.
================
*/
void set_offside_flags(short player)
{
    short count;
    short loop;
    short tempteam;

    tempteam = player / 16;
    if (game_status == STATUS_GAME_IN_PROGRESS) {
        for (loop = 1; loop < 11; loop++) {
            count = position_swap_table[tempteam][loop];
            sprite[count].offside = 0;
            if (count != player) {
                if (team != which_way) {
                    if (sprite[count].ypos < last_defender[team ^ 1] && !sprite[count].disabled &&
                            sprite[count].ypos < CENTRELINE_Y && yvball < 0) {
                        sprite[count].offside = 1;
                        if (sprite[count].offside_timer == 0) {
                            sprite[count].offside_timer = (100 - GetStatMutate(count, sprite[count].Intelligence)) / 2 + 1;
                        }
                    }
                } else {
                    if (sprite[count].ypos > last_defender[team ^ 1] && !sprite[count].disabled &&
                            sprite[count].ypos > CENTRELINE_Y && yvball > 0) {
                        sprite[count].offside = 1;
                        if (sprite[count].offside_timer == 0) {
                            sprite[count].offside_timer = (100 - GetStatMutate(count, sprite[count].Intelligence)) / 2 + 1;
                        }
                    }
                }
            }
        }
    }
}

/*
================
clear_offside_flags

Clears the offside marks of all players, and what is left of their offside_timer when the game is stopped
================
*/
void clear_offside_flags(void)
{
    short count;

    for (count = 0; count < 32; count++) {
        sprite[count].offside = 0;
        if (game_status != STATUS_GAME_IN_PROGRESS) {
            sprite[count].offside_timer = 0;
        }
    }
}

/*
================
check_offside_flags

Stops the game for offside when a marked player gets the ball. If it was close, the linesman sometimes doesn't see it.
================
*/
void check_offside_flags(short player)
{
    short dist;    // our name

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (team == which_way && sprite[35].ypos <= CENTRELINE_Y) {
            return;
        }
        if (team != which_way && sprite[35].ypos >= CENTRELINE_Y) {
            return;
        }

        if (sprite[player].offside) {
            if (team != which_way) {
                if (sprite[player].ypos < last_defender[team ^ 1] && !sprite[player].disabled &&
                        sprite[player].ypos < CENTRELINE_Y) {
                    sprite[player].offside = 1;
                } else {
                    return;
                }
            } else {
                if (sprite[player].ypos > last_defender[team ^ 1] && !sprite[player].disabled &&
                        sprite[player].ypos > CENTRELINE_Y) {
                    sprite[player].offside = 1;
                } else {
                    return;
                }
            }

            dist = abs(sprite[player].ypos - last_defender[team ^ 1]);
            if (dist < YARD_SCALE) {
                if (rand() % 100 > linesman_sight) {
                    return;
                }
            }

            game_status = STATUS_WAIT_FOR_OFFSIDE;
            game_timer = 0;
            offside_x = xball;
            offside_y = yball;
            offside_team = team;
            sprite[player].Offsides++;

            if (sprite[player].ypos > CENTRELINE_Y) {
                sprite[33].action = EXTRA_LINESMAN1_IS_FLAGGING;
            } else {
                sprite[34].action = EXTRA_LINESMAN2_IS_FLAGGING;
            }
        }
    }
}

/*
================
get_shootout_taker

Gives back the player who takes the next penalty of a shootout. The team's players take turns, the last one first and never the goalkeeper; those
who are off the pitch are left out.
================
*/
short get_shootout_taker(void)
{
    short taker;
    short next;
    short player;
    short p;    // our name

    taker = 0;
    next = penalties_taken / 2;
    do {
        for (player = 10; player > 0; player--) {
            p = position_swap_table[team][player];
            if (!sprite[p].disabled) {
                if (sprite[p].Position != 0) {
                    if (next == 0 && taker == 0) {
                        taker = p;
                    }
                    next--;
                }
            }
        }
    } while (taker == 0);
    return taker;
}

/*
================
PlayerTurnHead

Turns a player's head towards Dir, a direction as seen from his body, by at most Speed steps. It never goes further than 40 of the 256 steps to a
side.
================
*/
void PlayerTurnHead(short Player, byte Dir, short Speed)
{
    short t;

    t = (char) (Dir - sprite[Player].MotionHeadDir);
    if (t > Speed) {
        t = Speed;
    }
    if (t < -Speed) {
        t = -Speed;
    }

    sprite[Player].MotionHeadDir += t;
    if (sprite[Player].MotionHeadDir > 40) {
        sprite[Player].MotionHeadDir = 40;
    }
    if (sprite[Player].MotionHeadDir < -40) {
        sprite[Player].MotionHeadDir = -40;
    }
}

/*
================
PlayerLookInDirection

Turns a player's head towards a direction on the pitch, by at most Speed steps
================
*/
void PlayerLookInDirection(short Player, byte Dir, short Speed)
{
    PlayerTurnHead(Player, Dir - (byte) (sprite[Player].MotionDir - 64), Speed);
}

/*
================
PlayerLookatObject

Turns a player's head towards another one, or towards the ball, by at most Speed steps
================
*/
void PlayerLookatObject(short Player, short LookAtPlayer, short Speed)
{
    PlayerLookAtPoint(Player, sprite[LookAtPlayer].xpos, sprite[LookAtPlayer].ypos, Speed);
}

/*
================
PlayerLookAtPoint

Turns a player's head towards a place on the pitch, by at most Speed steps
================
*/
void PlayerLookAtPoint(short Player, short xpos, short ypos, short Speed)
{
    byte Dir;    // our name

    Dir = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, xpos, ypos);
    PlayerLookInDirection(Player, Dir, Speed);
}
