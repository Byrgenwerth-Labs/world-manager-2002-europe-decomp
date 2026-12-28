// game_log.c -- the course of a match: one function for each state of the game, and the loop around everything

#include "common.h"

short StopStevesLogic = 0;
int MissingControllers = 0;
static short SubstitutionCheckNow = 0;
short Injuries[][5] = {
    { 26, 27, 28, 19, 17 },
    { 8, 9, 10, 11, -1 },
    { 20, 18, 12, 13, -1 },
    { 21, 33, 34, 23, 35 },
    { 16, 30, 31, 22, -1 },
    { 15, 32, 24, 29, -1 },
    { 25, 36, 14, -1, -1 }
};
ReplayT RealWorldFrame;

/*
================
StevesLogic

One step of the match: tactics, the ball, the players and officials, the course of play, the match clock and replay recording
================
*/
void StevesLogic(void)
{
    GetEnterInfo();

    if (sprite[18].TimeOff == 1018) {
        ManToManMarking();
    }

    if (intelligence_cycle == 0) {
        find_tactic_blocks();
    } else if (intelligence_cycle == 1) {
        get_tactic_targets();
    } else if (intelligence_cycle == 2) {
        update_defence_tactics();
    } else {
        update_attack_tactics();
        ManToManMarking();
    }

    NearestOrdering();
    exec_ball();
    intelligence_toggle();
    player_info();
    extra_actions();
    player_actions();
    game_actions();
    Global_clock();

    if (celebrating == 0 || celebration_timer != 0) {
        SetReplay();
    }

    ProcessGameLogic();
}

/*
================
start_game

Runs one half of the match until exit_game is set and no replay is playing, handling view changes, replays and substitutions along the way.
When the loop ends it writes each team's goals and each player's match performance and statistics into the exit info.
================
*/
void start_game(void)
{
    long ClokTik;
    long LogicIterations;
    short teamno;
    short count;
    long Time;
    ExitGameInfoT *Info;
    TeamReturnT *Teams;
    PlayerRetInfoT *Player;    // our name
    static int MeGustaHacerloDePerrito;
    static EnterGameInfoT *Info2;

    Info2 = GetEnterInfo();

    printf("Here it is, guys:\n");
    DebugMemSummary();

    Info = GetExitInfo();

    ManagerTactics();

    ClokTik = InterruptCounter;

    if (ReplayStyle != 3) {
        StevesLogic();
        ResetReplay();
    }

    LogicIterations = 1;

    while (exit_game == 0 || ReplayOn) {
        if (PS22001ChangeToScannerQWatch != -1) {
            MoroVeMoroHace(PS22001ChangeToScannerQWatch);
            PS22001ChangeToScannerQWatch = -1;
        }

        if (StartReplay) {
            StoreFrame(&RealWorldFrame);
            ReplayOn = 1;
            ReplayType = 4;
            ReplayHighLight = 4;
            ReplayFrame = 0;
            MeGustaHacerloDePerrito = PS22001ScannerQWatch;
            MoroVeMoroHace(2);
            StartReplay = 0;
        }

        if (ReplayOn) {
            Replay3D();
        } else {
            if (StopStevesLogic == 0 && MissingControllers == 0) {
                StevesLogic();
                LogicIterations++;
                TimeForHighlight();
            }
        }

        if (StopReplay) {
            GetFrame(&RealWorldFrame);
            ReplayOn = 0;
            StopReplay = 0;
            MoroVeMoroHace(MeGustaHacerloDePerrito);
            if (ReplayStyle == 3) {
                exit_game = 1;
            } else {
                ReplayStyle = 0;
            }
        }

        if (SubstitutionCheckNow) {
            short i;
            short best;
            short best_keeper;
            short loop;

            for (i = 0; i < 2; i++) {
                TeamInfoT *Team;

                Team = &Info2->TeamInfo[i];

                if (Football_AwaitingSubstitution[i] && Team->HumanManaged != OFF) {
                    InGameSubstitutionMenus(i);
                    Football_AwaitingSubstitution[i] = 0;
                    sub[i]++;
                    team_impetus[i] += 4;
                    team_impetus[i ^ 1] -= 8;
                    if (team_impetus[i ^ 1] < 0) {
                        team_impetus[i ^ 1] = 0;
                    }
                    if (Team[i].HumanManaged == OFF) {    // BUG: Team already points to TeamInfo[i], so Team[1] reads past the array
                        if (sprite[position_swap_table[i][0]].disabled) {
                            best = -1;
                            best_keeper = -1;
                            for (loop = 1; loop < 11; loop++) {
                                if (sprite[position_swap_table[i][loop]].Keeping > best &&
                                        sprite[position_swap_table[i][loop]].disabled == 0) {
                                    best_keeper = loop;    // BUG: best is never updated, so the last eligible outfield player is chosen
                                }
                            }
                            if (best_keeper > 0) {
                                best = position_swap_table[i][best_keeper];
                                position_swap_table[i][best_keeper] = position_swap_table[i][0];
                                position_swap_table[i][0] = best;
                            }
                        }
                    }
                }
            }
        }

        SubstitutionCheckNow = 0;
        UpdateMatchDisplay();
    }

    Time = InterruptCounter - ClokTik;

    printf("It took %ld vsyncs to do this half\n", Time);
    printf("It took %ld frames to do this half\n", LogicIterations);
    printf("Average speed: %f\n", (float) LogicIterations / (float) Time);

    for (teamno = 0; teamno < 2; teamno++) {
        Teams = &Info->TeamReturn[teamno];
        Teams->Goals = gamegoals[teamno];
        Teams->PenGoals = pen_gamegoals[teamno];

        for (count = 0; count < 16; count++) {
            Player = &Teams->PlayerRetInfo[count];
            Player->Performance = CalcGamePerformance(EndGame, teamno * 16 + count);
            Player->Goals = sprite[teamno * 16 + count].GoalsScored;
            Player->Assists = sprite[teamno * 16 + count].Assists;
            Player->Cards = sprite[teamno * 16 + count].yellow_card_flag;
            if (sprite[teamno * 16 + count].red_card_flag) {
                Player->Cards = 3;
            }
            Player->Tiredness = sprite[teamno * 16 + count].Fatigue;
            Player->Injury = sprite[teamno * 16 + count].Injured;
            Football_GetPlayerMatchRecord(&Player->MatchRecord, teamno, count);
        }
    }
}

status_func status_table[] = {
    game_in_progress, wait_for_foul, wait_for_offside, wait_for_throw, wait_for_goalkick, wait_for_corner,
    activate_throw_in, activate_goalkick, activate_corner, wait_for_goal, activate_goal, wait_for_kickoff,
    wait_for_kick_from_hands, activate_kick_from_hands, all_leave_pitch, activate_substitution, nostatus,
    activate_freekick, activate_spfk, activate_penalty, activate_shootout, activate_spfk, activate_referee,
    wait_for_backpass, activate_backpass, activate_half, nostatus, activate_half, after_goal, waiting_for_kickoff
};

/*
================
game_actions

Runs one step of the current match state in status_table[]
================
*/
void game_actions(void)
{
    (*status_table[game_status])();
}

/*
================
nostatus

Does nothing
================
*/
void nostatus(void)
{
}

/*
================
game_in_progress

Does nothing
================
*/
void game_in_progress(void)
{
}

/*
================
wait_for_throw

The ball is over a touchline. After a countdown, shorter if the throwing team is behind, it picks the nearest eligible thrower,
sets up nearby receivers and markers, moves the throw-in target marker onto the pitch and checks for substitutions.
================
*/
void wait_for_throw(void)
{
    short index;
    short thrower;
    short defender3;
    short attacker3;
    TeamInfoT *Teams;
    EnterGameInfoT *Info;    // our name
    short defender1;         // our name
    short defender2;         // our name
    short attacker1;         // our name
    short attacker2;         // our name

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    if (throw_in_touch > 15) {
        team = 0;
    } else {
        team = 1;
    }

    if (game_timer == 0) {
        game_timer = 90;
        possession = team;
        possession_timer[possession] = 1000;
        possession_timer[possession ^ 1] = 0;

        if (gamegoals[possession] < gamegoals[possession ^ 1]) {
            game_timer /= rand() % 4 + 1;
        }
    } else {
        game_timer--;
        if (game_timer == 0) {
            InfoBar(1, 0, 0);
            zero_the_ball();
            zball = 0;

            marker_selected = -1;
            game_status = STATUS_ACTIVATE_THROW_IN;
            game_timer = 0;
            clear_offside_flags();

            set_sprite_actions(ACTION_PLAYER_TACTICAL);

            sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
            sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

            index = 0;
            thrower = nearest_order[team][index];
            if (sprite[thrower].disabled) {
                index++;
                thrower = nearest_order[team][index];
                if (sprite[thrower].disabled) {
                    index++;
                    thrower = nearest_order[team][index];
                    if (sprite[thrower].disabled) {
                        index++;
                        thrower = nearest_order[team][index];
                        if (sprite[thrower].disabled) {
                            index++;
                            thrower = nearest_order[team][index];
                        }
                    }
                }
            }

            attacker1 = nearest_order[team][index + 1];
            attacker2 = nearest_order[team][index + 2];
            attacker3 = nearest_order[team][index + 3];
            defender1 = nearest_order[team ^ 1][0];
            defender2 = nearest_order[team ^ 1][1];
            defender3 = nearest_order[team ^ 1][2];
            controlled_player[team] = thrower;
            controlled_player[team ^ 1] = defender1;

            sprite[thrower].action = ACTION_PLAYER_COLLECTING_THROW;

            SetUpThrow(defender1, attacker1);
            if (rand() % 10 < 8) {
                SetUpThrow(defender2, attacker2);
            }
            if (rand() % 10 < 4) {
                SetUpThrow(defender3, attacker3);
            }

            if (throw_in_x < CENTRELINE_X) {
                sprite[36].xpos = throw_in_x + YARD_SCALE * 10;
                sprite[36].ypos = throw_in_y;
                marker_x = sprite[36].xpos;
                marker_y = sprite[36].ypos;
            } else {
                sprite[36].xpos = throw_in_x - YARD_SCALE * 10;
                sprite[36].ypos = throw_in_y;
                marker_x = sprite[36].xpos;
                marker_y = sprite[36].ypos;
            }

            possession = thrower / 16;
            scroll_target = 35;
            sprite[thrower].xpos = throw_in_x;
            sprite[thrower].xpos_long = throw_in_x << 16;
            sprite[thrower].ypos = throw_in_y;
            sprite[thrower].ypos_long = throw_in_y << 16;
            sprite[36].frame = 12;

            if (Teams[0].HumanManaged == OFF) {
                any_changes(0);
                if (player_off[0][0] != -1) {
                    effectcomputersub(0);
                }
            }
            if (Teams[1].HumanManaged == OFF) {
                any_changes(1);
                if (player_off[1][0] != -1) {
                    effectcomputersub(1);
                }
            }

            substitution_check();
        }
    }
}

/*
================
wait_for_goalkick

The ball is over a goal line, last touched by the attacking team. After a countdown, shorter if the defending team is behind,
the goalkeeper goes to put it on the nearer corner of the goal area and substitutions are checked.
================
*/
void wait_for_goalkick(void)
{
    short kicker;
    short defender1;
    TeamInfoT *Teams;

    Teams = GetEnterInfo()->TeamInfo;

    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    if (goalkick_y > CENTRELINE_Y) {
        if (which_way) {
            team = 0;
        } else {
            team = 1;
        }
    } else {
        if (which_way == 0) {
            team = 0;
        } else {
            team = 1;
        }
    }

    if (game_timer == 0) {
        game_timer = 90;
        if (gamegoals[team] < gamegoals[team ^ 1]) {
            game_timer = 11;
        }
    } else {
        game_timer--;
        if (game_timer == 0) {
            zero_the_ball();
            zball = 0;

            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
            sprite[32].Info = 1;

            marker_selected = -1;
            InfoBar(10, 0, 0);
            game_status = STATUS_ACTIVATE_GOALKICK;
            game_timer = 0;
            clear_offside_flags();
            clear_sprite_actions();

            if (goalkick_y > CENTRELINE_Y) {
                goalkick_y = SIX_YARD_BOX_BOTTOM;
                goalkick_marker = SIX_YARD_BOX_BOTTOM - YARD_SCALE * 70;
                if (which_way) {
                    kicker = position_swap_table[0][0];
                    defender1 = nearest_order[1][0];
                } else {
                    kicker = position_swap_table[1][0];
                    defender1 = nearest_order[0][0];
                }
            } else {
                goalkick_y = SIX_YARD_BOX_TOP;
                goalkick_marker = SIX_YARD_BOX_TOP + YARD_SCALE * 70;
                if (which_way == 0) {
                    kicker = position_swap_table[0][0];
                    defender1 = nearest_order[1][0];
                } else {
                    kicker = position_swap_table[1][0];
                    defender1 = nearest_order[0][0];
                }
            }

            sprite[kicker].action = ACTION_KEEPER_COLLECTING_GOALKICK;
            sprite[kicker].kicked = 0;
            sprite[defender1].action = ACTION_PLAYER_RUNNING_TO_BALL;
            controlled_player[defender1 / 16] = defender1;

            if (goalkick_x < CENTRELINE_X) {
                goalkick_x = SIX_YARD_BOX_LEFT;
                sprite[36].xpos = goalkick_x;
            } else {
                goalkick_x = SIX_YARD_BOX_RIGHT;
                sprite[36].xpos = goalkick_x;
            }

            sprite[36].ypos = goalkick_marker;
            marker_x = sprite[36].xpos;
            marker_y = sprite[36].ypos;

            if (Teams[0].HumanManaged == OFF) {
                any_changes(0);
                if (player_off[0][0] != -1) {
                    effectcomputersub(0);
                }
            }
            if (Teams[1].HumanManaged == OFF) {
                any_changes(1);
                if (player_off[1][0] != -1) {
                    effectcomputersub(1);
                }
            }

            substitution_check();
            sprite[36].frame = 12;
        }
    }
}

/*
================
wait_for_corner

The ball is over a goal line, last touched by the defending team. After 90 steps it sends the attacking team's corner taker
(or the nearest player if that one has left the pitch) to the corner flag, arranges the defence and checks for substitutions.
================
*/
void wait_for_corner(void)
{
    short kicker;
    short defender1;

    corner_count = 50;

    if (game_timer == 0) {
        game_timer = 90;
    } else {
        game_timer--;
        if (game_timer == 0) {
            InfoBar(0, 0, 0);
            zero_the_ball();
            zball = 0;

            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
            sprite[32].Info = 1;

            marker_selected = -1;
            game_status = STATUS_ACTIVATE_CORNER;
            game_timer = 0;
            clear_offside_flags();
            clear_sprite_actions();

            if (corner_y > CENTRELINE_Y) {
                corner_y = GOALLINE_BOTTOM - 4;
                corner_marker = SIX_YARD_BOX_BOTTOM;
                possession = which_way;
                team = which_way;
                if (sprite[taker_of_corners[which_way]].disabled) {
                    kicker = FindNearestToPoint(sprite[35].xpos, sprite[35].ypos, -1);
                } else {
                    kicker = taker_of_corners[which_way];
                }
                controlled_player[which_way] = kicker;
                corners_team[which_way]++;
                defender1 = nearest_order[which_way ^ 1][0];
                controlled_player[which_way ^ 1] = defender1;
            } else {
                corner_y = GOALLINE_TOP + 4;
                corner_marker = SIX_YARD_BOX_TOP;
                possession = which_way ^ 1;
                team = which_way ^ 1;
                if (sprite[taker_of_corners[which_way ^ 1]].disabled) {
                    kicker = FindNearestToPoint(sprite[35].xpos, sprite[35].ypos, -1);
                } else {
                    kicker = taker_of_corners[which_way ^ 1];
                }
                controlled_player[which_way ^ 1] = kicker;
                corners_team[which_way ^ 1]++;
                defender1 = nearest_order[which_way][0];
                controlled_player[which_way ^ 1] = defender1;    // BUG: overwrites the corner taker; meant controlled_player[which_way]
            }

            sprite[defender1].action = ACTION_PLAYER_RUNNING_TO_BALL;
            sprite[kicker].action = ACTION_PLAYER_COLLECTING_CORNER;
            sprite[kicker].kicked = 0;

            SetUpCornerDefence(possession ^ 1);

            sprite[36].xpos = CENTRELINE_X;
            sprite[36].ypos = corner_marker;
            marker_x = CENTRELINE_X;
            marker_y = corner_marker;

            if (corner_x < CENTRELINE_X) {
                corner_x = TOUCHLINE_LEFT + 4;
            } else {
                corner_x = TOUCHLINE_RIGHT - 4;
            }

            sprite[36].frame = 12;
            possession = kicker / 16;
            scroll_target = 35;
            skip_setup();

            sprite[kicker].xpos = corner_x;
            sprite[kicker].xpos_long = corner_x << 16;
            sprite[kicker].ypos = corner_y;
            sprite[kicker].ypos_long = corner_y << 16;

            substitution_check();
        }
    }
}

/*
================
activate_throw_in

Marks the ball as out of play while a throw-in is being taken
================
*/
void activate_throw_in(void)
{
    ball_status = 0;
}

/*
================
activate_goalkick

Marks the ball as out of play while a goal kick is being taken
================
*/
void activate_goalkick(void)
{
    ball_status = 0;
}

/*
================
activate_corner

Marks the ball as out of play while a corner is being taken
================
*/
void activate_corner(void)
{
    ball_status = 0;
}

/*
================
wait_for_goal

The ball is in the net. In regular play or extra time the referee whistles, the goal, scorer, assist and shot statistics are recorded
and the celebration starts. In a penalty shootout the taker's tally is incremented and play returns to the shootout.
================
*/
void wait_for_goal(void)
{
    sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
    sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
    sprite[32].Info = 2;

    if (match_portion != 4) {
        if (penalty_timer) {
            IngameSFX(23);
        } else if (gamegoals[1] == gamegoals[0]) {
            IngameSFX(22);
        } else {
            IngameSFX(22);
        }

        if ((which_way == 0 && yball < CENTRELINE_Y) || (which_way == 1 && yball > CENTRELINE_Y)) {
            team = 1;
        } else {
            team = 0;
        }

        gamegoals[team]++;
        ManagerTactics();
        sprite[position_swap_table[team ^ 1][0]].GoalsConceded++;

        OwnGoal = -1;

        if (((player_last_touch < 16 && team != 0) || (player_last_touch > 15 && team == 0)) &&
                player_last_touch != position_swap_table[team ^ 1][0]) {
            OwnGoal = player_last_touch;
            sprite[player_last_touch].OwnGoalsScored++;
            goal_scorer = player_last_touch;
            InfoBar(9, player_last_touch, 0);
            StoreGameEvent(GAME_EVENT_GOAL, team, goal_scorer, 0);
        } else if (player_last_touch != position_swap_table[team ^ 1][0]) {
            if (penalty_timer && PenTaker == player_last_touch) {
                sprite[PenTaker].PensScored++;
            }
            if (corner_timer) {
                sprite[CornerTaker].CornerScored++;
            }
            if (freekick_timer) {
                sprite[FKTaker].FKScored++;
            }
            sprite[player_last_touch].GoalsScored++;
            goal_scorer = player_last_touch;
            InfoBar(8, player_last_touch, 0);
            StoreGameEvent(GAME_EVENT_GOAL, team, goal_scorer, 0);
        } else {
            if (penalty_timer && PenTaker == last_team[team]) {
                sprite[last_team[team]].PensScored++;
            }
            if (corner_timer) {
                sprite[CornerTaker].CornerScored++;
            }
            if (freekick_timer) {
                sprite[FKTaker].FKScored++;
            }
            sprite[last_team[team]].GoalsScored++;
            goal_scorer = last_team[team];
            InfoBar(8, last_team[team], 0);
            StoreGameEvent(GAME_EVENT_GOAL, team, goal_scorer, 0);
        }

        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
        } else if (goal_scorer != OwnGoal) {
            sprite[goal_scorer].Shots++;
            sprite[goal_scorer].ShotsOnTarget++;
        }

        if (player_that_assisted != -1 &&
                ((player_that_assisted > 16 && team != 0) || (player_that_assisted < 16 && team == 0)) &&    // BUG: misses player 16
                player_that_assisted != goal_scorer) {
            sprite[player_that_assisted].KeyActions[KEY_PASS]++;
            sprite[player_that_assisted].Assists++;
        }
    }

    if (match_portion == 4) {
        game_timer = 0;
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        if ((which_way == 0 && yball < CENTRELINE_Y) || (which_way == 1 && yball > CENTRELINE_Y)) {
            sprite[last_team[1]].PensScored++;
        } else {
            sprite[last_team[0]].PensScored++;
        }
    } else {
        game_timer = 0;
        game_status = STATUS_AFTER_GOAL;
        celebrating = 1;
    }
}

/*
================
after_goal

Runs the goal celebration, with teammates joining the scorer according to the scoreline, and caps it after 500 frames.
Once it ends and both goalkeepers are back in position, the conceding goalkeeper goes to fetch the ball and substitutions are checked.
================
*/
void after_goal(void)
{
    short count;
    short difference;
    short player;
    short collecter;
    TeamInfoT *Teams;
    EnterGameInfoT *Info;    // our name
    static int celebration_check = 0;

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    if (celebrating == 1) {
        if (OwnGoal == -1) {
            team = goal_scorer / 16;
            if (sprite[goal_scorer].action < ACTION_PLAYER_FOOT_ON_BALL || sprite[goal_scorer].action >= ACTION_KEEPER_WATCHING_GAME) {
                celebration_timer = 20;
                celebrating = 1;

                if (gamegoals[team] < gamegoals[team ^ 1]) {
                    if (last_team[team] != position_swap_table[team][0]) {
                        NewAction(last_team[team], ACTION_PLAYER_CELEBRATION);
                        celebrating = 2;
                    } else {
                        celebrating = 0;
                    }
                } else if (gamegoals[team] == gamegoals[team ^ 1]) {
                    NewAction(last_team[team], ACTION_PLAYER_CELEBRATION);
                    celebrating = 2;
                    sprite[last_team[team]].Info = 1;

                    for (count = 1; count < 16; count++) {
                        player = position_swap_table[team][count];
                        if (sprite[player].action < ACTION_PLAYER_DRIBBLED && sprite[player].disabled == 0) {
                            sprite[player].action = ACTION_PLAYER_RUN_TO_SCORER;
                        }
                    }
                } else if (gamegoals[team] - gamegoals[team ^ 1] == 1) {
                    NewAction(last_team[team], ACTION_PLAYER_CELEBRATION);
                    celebrating = 2;
                    sprite[last_team[team]].Info = 1;

                    for (count = 1; count < 16; count++) {
                        player = position_swap_table[team][count];
                        if (sprite[player].action < ACTION_PLAYER_DRIBBLED && sprite[player].disabled == 0) {
                            sprite[player].action = ACTION_PLAYER_RUN_TO_SCORER;
                        }
                    }
                } else {
                    difference = gamegoals[team] - gamegoals[team ^ 1];
                    NewAction(last_team[team], ACTION_PLAYER_CELEBRATION);
                    celebrating = 2;

                    for (count = 1; count < 16; count++) {
                        player = position_swap_table[team][count];
                        if (difference) {
                            rnd_number = rand() % difference;
                        } else {
                            rnd_number = 0;
                        }
                        if (sprite[player].action < ACTION_PLAYER_DRIBBLED && sprite[player].disabled == 0 && rnd_number == 0) {
                            sprite[player].action = ACTION_PLAYER_RUN_TO_SCORER;
                        }
                    }
                }
            }
        } else {
            celebrating = 0;
        }
    } else {
        game_timer = 0;
        if (celebrating != 0) {
            celebration_check++;
            if (celebration_check > 500) {
                celebrating = 0;
            }
        }

        if (celebrating != 0 ||
                sprite[position_swap_table[0][0]].action != ACTION_KEEPER_WATCHING_GAME ||
                sprite[position_swap_table[1][0]].action != ACTION_KEEPER_WATCHING_GAME) {
            return;
        }

        clear_sprite_actions();
        zero_the_ball();
        zball = 0;
        game_status = STATUS_ACTIVATE_GOAL;
        celebration_check = 0;
        clear_offside_flags();
        game_timer = 0;

        sprite[35].xpos = CENTRELINE_X;
        sprite[35].ypos = CENTRELINE_Y;
        clear_sprite_actions();

        if (yball < CENTRELINE_Y) {
            collecter = position_swap_table[which_way][0];
            kickoff_team = which_way;
        } else {
            collecter = position_swap_table[which_way ^ 1][0];
            kickoff_team = which_way ^ 1;
        }

        sprite[collecter].action = ACTION_PLAYER_COLLECTING_GOAL;
        sprite[collecter].kicked = 0;

        if (Teams[0].HumanManaged == OFF) {
            any_changes(0);
            if (player_off[0][0] != -1) {
                effectcomputersub(0);
            }
        }
        if (Teams[1].HumanManaged == OFF) {
            any_changes(1);
            if (player_off[1][0] != -1) {
                effectcomputersub(1);
            }
        }

        substitution_check();
    }
}

/*
================
activate_goal

Marks the ball out of play and randomises both teams' tactical blocks while the ball is collected after a goal
================
*/
void activate_goal(void)
{
    ball_status = 0;
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;
}

/*
================
waiting_for_kickoff

Marks the ball out of play and randomises both teams' tactical blocks while waiting for kickoff
================
*/
void waiting_for_kickoff(void)
{
    ball_status = 0;
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;
}

/*
================
wait_for_kickoff

Once every player is in position, counts down 30 frames before the referee whistles and the kickoff taker passes the ball
================
*/
void wait_for_kickoff(void)
{
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    if (all_in_position != 0) {
        return;
    }

    if (game_timer == 0) {
        game_timer = 30;
        InfoBar(5, 0, 0);
    } else {
        game_timer--;
        if (game_timer == 0) {
            if (sprite[kickoff_taker].action >= ACTION_PLAYER_LIMBER1) {
                game_timer = 1;
            } else {
                sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
                sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
                sprite[32].Info = 2;
                clear_offside_flags();
                sprite[kickoff_taker].action = ACTION_PLAYER_KICKOFF_PASS;
                sprite[kickoff_taker].kicked = 0;
                if (team_control[kickoff_taker / 16] == 1) {
                    controlled_player[kickoff_taker / 16] = kickoff_taker;
                }
                game_timer = -1;
            }
        }
    }
}

/*
================
wait_for_kick_from_hands

The goalkeeper has caught the ball. If they carry it outside the penalty area a free kick is awarded against them; otherwise,
after a countdown shorter when trailing, the goalkeeper prepares to kick from their hands and an opponent closes in.
================
*/
void wait_for_kick_from_hands(void)
{
    short kicker;
    short defender1;    // our name

    GetEnterInfo();

    if (goalkick_y > CENTRELINE_Y) {
        if (which_way) {
            team = 0;
        } else {
            team = 1;
        }
    } else {
        if (which_way == 0) {
            team = 0;
        } else {
            team = 1;
        }
    }

    if (game_timer == 0) {
        game_timer = 90;
        if (gamegoals[team] < gamegoals[team ^ 1]) {
            game_timer = 11;
        }
    } else {
        game_timer--;
        kicker = position_swap_table[team][0];

        if ((sprite[kicker].ypos < PENALTY_AREA_BOTTOM && sprite[kicker].ypos > PENALTY_AREA_TOP) ||
                sprite[kicker].xpos > PENALTY_AREA_RIGHT ||
                sprite[kicker].xpos < PENALTY_AREA_LEFT) {
            InfoBar(13, 0, 0);
            if (referee_sight) {
                referee_action = EXTRA_REFEREE_IS_RED;
            }
            victim_player = player_last_touch;
            game_status = STATUS_WAIT_FOR_FOUL;
            game_timer = 0;
            freekick_x = sprite[kicker].xpos;
            freekick_y = sprite[kicker].ypos;
            fouling_team = team;
            fouling_player = kicker;
        } else if (game_timer == 0) {
            marker_selected = -1;
            zero_the_ball();
            zball = 0;
            clear_offside_flags();
            game_status = STATUS_ACTIVATE_KICK_FROM_HANDS;
            clear_offside_flags();
            game_timer = 0;
            clear_sprite_actions();

            if (goalkick_y > CENTRELINE_Y) {
                sprite[36].ypos = sprite[35].ypos - YARD_SCALE * 70;
            } else {
                sprite[36].ypos = sprite[35].ypos + YARD_SCALE * 70;
            }

            kicker = position_swap_table[team][0];
            defender1 = nearest_order[team ^ 1][0];

            sprite[36].xpos = sprite[35].xpos;
            marker_x = sprite[36].xpos;
            marker_y = sprite[36].ypos;

            team = kicker / 16;

            NewAction(kicker, ACTION_KEEPER_KICK_FROM_HANDS);
            scroll_target = 35;
            NewAction(defender1, ACTION_PLAYER_RUNNING_TO_BALL);
            controlled_player[defender1 / 16] = defender1;
            sprite[36].frame = 12;
        }
    }
}

/*
================
activate_kick_from_hands

Randomises both teams' tactical blocks and marks the ball out of play while the goalkeeper kicks from their hands
================
*/
void activate_kick_from_hands(void)
{
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;
    ball_status = 0;
}

/*
================
all_leave_pitch

Waits out a short countdown (shorter after a shootout), then snaps active players to their tunnel targets and flags the match to exit
================
*/
void all_leave_pitch(void)
{
    short player;

    if (game_timer == 0) {
        if (match_portion == 4) {
            game_timer = 60;
        } else {
            game_timer = 180;
        }
    } else {
        game_timer--;
        if (game_timer == 0) {
            ball_with_keeper = 0;
            ball_with_player = 0;
            scroll_target = 35;

            exit_game = 1;
            for (player = 0; player < 32; player++) {
                if (sprite[player].disabled == 0) {
                    sprite[player].xpos_long = sprite[player].targetx << 16;
                    sprite[player].xpos = sprite[player].targetx;
                    sprite[player].ypos_long = sprite[player].targety << 16;
                    sprite[player].ypos = sprite[player].targety;
                    all_in_position = 0;
                }
            }

            if (all_in_position == 0) {
                exit_game = 1;
            } else {
                game_timer++;
            }
        }
    }
}

/*
================
activate_substitution

Waits until all players leaving or entering the pitch for a substitution have finished, then restores waiting players' saved actions and resumes
the previous match state
================
*/
void activate_substitution(void)
{
    short count;
    short found;

    found = 0;

    for (count = 0; count < 32; count++) {
        if (sprite[count].action == ACTION_PLAYER_SUBBED_OFF || sprite[count].action == ACTION_PLAYER_SUBBED_ON) {
            found++;
        }
    }

    if (found == 0) {
        for (count = 0; count < 32; count++) {
            if (sprite[count].action == ACTION_PLAYER_SUB_RESET) {
                sprite[count].action = sprite[count].saction;
            }
        }
        game_status = back_status;
        scroll_target = 35;
    }
}

/*
================
substitution_check

Flags the main match loop to check for pending human substitutions on the next step
================
*/
void substitution_check(void)
{
    SubstitutionCheckNow = 1;
}

/*
================
wait_for_offside

An offside has been flagged. After a countdown, shorter if the defending team is behind, the referee whistles, the nearest player takes the
free kick from the offside spot and substitutions are checked.
================
*/
void wait_for_offside(void)
{
    TeamInfoT *Teams;
    EnterGameInfoT *Info;    // our name
    short taker;             // our name

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    if (game_timer == 0) {
        game_timer = 60;
        possession = offside_team ^ 1;
        possession_timer[possession] = 1000;
        possession_timer[offside_team] = 0;

        if (gamegoals[possession] < gamegoals[possession ^ 1]) {
            game_timer /= rand() % 4 + 1;
        }
    } else {
        game_timer--;
        if (game_timer == 0) {
            InfoBar(2, 0, 0);
            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
            sprite[32].Info = 1;

            game_status = STATUS_ACTIVATE_FREEKICK;
            game_timer = 0;
            clear_offside_flags();
            clear_sprite_actions();

            team = offside_team ^ 1;
            taker = FindNearestToPoint(sprite[35].xpos, sprite[35].ypos, -1);
            controlled_player[offside_team ^ 1] = taker;
            offsides_team[offside_team]++;

            marker_selected = -1;

            sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
            sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

            clear_most_actions();

            freekick_x = offside_x;
            freekick_y = offside_y;
            sprite[taker].action = ACTION_PLAYER_COLLECTING_BALL;

            LookInDirection(taker, sprite[taker].dir);

            sprite[36].frame = 12;
            possession = taker / 16;
            scroll_target = 35;
            sprite[taker].xpos = freekick_x;
            sprite[taker].xpos_long = freekick_x << 16;
            sprite[taker].ypos = freekick_y;
            sprite[taker].ypos_long = freekick_y << 16;

            if (Teams[0].HumanManaged == OFF) {
                any_changes(0);
                if (player_off[0][0] != -1) {
                    effectcomputersub(0);
                }
            }
            if (Teams[1].HumanManaged == OFF) {
                any_changes(1);
                if (player_off[1][0] != -1) {
                    effectcomputersub(1);
                }
            }

            substitution_check();
        }
    }
}

/*
================
wait_for_foul

After a foul: the referee whistles and handles any card or warning, an injured player is taken off and replaced if possible, and players finish
their current actions. Play then restarts with a regular free kick, a direct free kick within shooting range and angle, or a penalty inside the
box, followed by substitution checks.
================
*/
void wait_for_foul(void)
{
    TeamInfoT *Teams;
    short taker;
    short found;
    short replacement;
    EnterGameInfoT *Info;    // our name
    static short warning = 0;

    safety_timer = 0;
    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    if (game_timer == 0) {
        warning = 0;
        game_timer = 30;

        possession = fouling_team ^ 1;
        possession_timer[possession] = 1000;
        possession_timer[fouling_team] = 0;

        if (gamegoals[possession] < gamegoals[possession ^ 1]) {
            game_timer /= rand() % 4 + 1;
        }

        sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
        sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
        if (referee_action) {
            sprite[32].saction = referee_action;
        }

        clear_most_actions();
        sprite[32].Info = 2;
    } else {
        game_timer--;
        if (game_timer == 0) {
            possession = fouling_team ^ 1;
            possession_timer[possession] = 1000;
            possession_timer[fouling_team] = 0;

            if (referee_action) {
                game_timer++;
                back_status = STATUS_WAIT_FOR_FOUL;
                game_status = STATUS_ACTIVATE_REFEREE;
                return;
            }

            if (Teams[fouling_team].HumanManaged == OFF) {
                if (sprite[position_swap_table[fouling_team][0]].disabled) {
                    find_keeper_from_within(fouling_team);
                    sprite[position_swap_table[fouling_team][0]].action = ACTION_KEEPER_WATCHING_GAME;
                    sprite[position_swap_table[fouling_team][0]].xpos_long = CENTRELINE_X << 16;
                    sprite[position_swap_table[fouling_team][0]].xpos = CENTRELINE_X;
                    sprite[position_swap_table[fouling_team][0]].ypos_long = freekick_y << 16;
                    sprite[position_swap_table[fouling_team][0]].ypos = freekick_y;
                }
            }

            if (sprite[victim_player].Injured && sprite[victim_player].disabled == 0 &&
                    sprite[victim_player].action >= ACTION_PLAYER_RECEIVING &&
                    (sprite[victim_player].action < ACTION_KEEPER_SAVE_RECOVERY ||
                    sprite[victim_player].action == ACTION_SMOTHERING)) {
                game_timer++;
                return;
            }

            if (sprite[victim_player].Injured && sprite[victim_player].disabled == 0) {
                StoreGameEvent(GAME_EVENT_INJURY, victim_player / 16, victim_player, 0);
                sprite[victim_player].Injured = 2;
                game_timer++;
                if (Teams[victim_player / 16].HumanManaged != OFF) {
                    sprite[victim_player].xpos_long = 0;
                    sprite[victim_player].ypos_long = 0;
                    sprite[victim_player].xpos = 0;
                    sprite[victim_player].ypos = 0;
                    sprite[victim_player].action = ACTION_PLAYER_STANDING;
                    sprite[victim_player].disabled = 1;

                    ActivateHighLight(2, 200);
                    if (no_subs[victim_player / 16] < avail_subs) {
                        Football_AwaitingSubstitution[victim_player / 16] = 1;
                        sprite[victim_player].Fatigue += rand() % 10;
                        sprite[victim_player].KnocksTaken += rand() % 30;
                        if (sprite[victim_player].KnocksTaken > 60) {
                            sprite[victim_player].KnocksTaken = 60;
                        }
                    }
                } else {
                    if (no_subs[victim_player / 16] < avail_subs && sub[victim_player / 16] == 0 &&
                            game_status != STATUS_ACTIVATE_SUBSTITUTION) {
                        replacement = computer_manager_replacement(victim_player / 16, victim_player);
                        if (replacement >= 0) {
                            sprite[victim_player].Fatigue += rand() % 10;
                            sprite[victim_player].KnocksTaken += rand() % 30;
                            if (sprite[victim_player].KnocksTaken > 60) {
                                sprite[victim_player].KnocksTaken = 60;
                            }
                            Football_EffectSubstitution(victim_player / 16, replacement - (victim_player / 16) * 16,
                                    victim_player - (victim_player / 16) * 16);
                            InfoBar(11, replacement, victim_player);
                            sub[victim_player / 16] = 0;
                        } else if (victim_player == position_swap_table[victim_player / 16][0]) {
                            find_keeper_from_within(victim_player / 16);
                        }
                    } else if (victim_player == position_swap_table[victim_player / 16][0]) {
                        find_keeper_from_within(victim_player / 16);
                    }
                }

                substitution_check();

                for (found = 0; found < 32; found++) {
                    if (sprite[found].disabled == 0) {
                        sprite[found].Injured = 0;
                    }
                }
            }

            found = check_sprite_actions();
            if (found && warning < 1000) {
                warning++;
                game_timer = 1;
                return;
            }

            team = fouling_team ^ 1;

            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
            sprite[32].Info = 1;

            marker_selected = -1;

            if ((freekick_y > PENALTY_AREA_TOP && team != which_way) ||
                    (freekick_y < PENALTY_AREA_BOTTOM && team == which_way) ||
                    freekick_x < PENALTY_AREA_LEFT || freekick_x > PENALTY_AREA_RIGHT) {
                sprite[36].xpos = freekick_x;
                sprite[36].ypos = freekick_y;
                sprite[36].frame = 12;

                found = FindIdealDirection(36, 1, team);
                if (goal_distance > YARD_SCALE * 38 || (found > 40 && found < 88) || (found > 168 && found < 216)) {
                    clear_offside_flags();
                    game_status = STATUS_ACTIVATE_FREEKICK;
                    warning = 0;
                    game_timer = 0;

                    if (goal_distance < YARD_SCALE * 50 && sprite[taker_of_spfk[fouling_team ^ 1]].disabled == 0) {
                        taker = taker_of_spfk[fouling_team ^ 1];
                    } else {
                        team = fouling_team ^ 1;
                        taker = FindNearestToPoint(freekick_x, freekick_y, victim_player);
                    }

                    if (taker == victim_player) {
                        taker = nearest_order[fouling_team ^ 1][1];
                        if (sprite[taker].disabled) {
                            taker = nearest_order[fouling_team ^ 1][2];
                            if (sprite[taker].disabled) {
                                taker = nearest_order[fouling_team ^ 1][3];
                                if (sprite[taker].disabled) {
                                    taker = nearest_order[fouling_team ^ 1][4];
                                }
                            }
                        }
                    }

                    controlled_player[fouling_team ^ 1] = taker;
                    fouls_team[fouling_team]++;
                    NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);
                } else {
                    marker_selected = -1;
                    sprite[36].xpos = CENTRELINE_X;
                    if (team == which_way) {
                        sprite[36].ypos = GOALLINE_BOTTOM;
                    } else {
                        sprite[36].ypos = GOALLINE_TOP;
                    }
                    clear_offside_flags();
                    game_status = STATUS_ACTIVATE_SPFK;
                    injury_time += 30 + rand() % 30;
                    warning = 0;
                    game_timer = 0;

                    if (sprite[taker_of_spfk[fouling_team ^ 1]].disabled) {
                        taker = nearest_order[fouling_team ^ 1][1];
                        if (sprite[taker].disabled) {
                            taker = nearest_order[fouling_team ^ 1][2];
                            if (sprite[taker].disabled) {
                                taker = nearest_order[fouling_team ^ 1][3];
                                if (sprite[taker].disabled) {
                                    taker = nearest_order[fouling_team ^ 1][4];
                                }
                            }
                        }
                    } else {
                        taker = taker_of_spfk[fouling_team ^ 1];
                    }

                    controlled_player[fouling_team ^ 1] = taker;
                    fouls_team[fouling_team]++;
                    NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);
                }
            } else {
                sprite[position_swap_table[team][0]].PensFaced++;    // BUG: uses the attacking team instead of fouling_team

                if (team == which_way) {
                    freekick_y = PENALTY_SPOT_BOTTOM;
                } else {
                    freekick_y = PENALTY_SPOT_TOP;
                }

                freekick_x = CENTRELINE_X;
                clear_offside_flags();
                game_status = STATUS_ACTIVATE_PENALTY;
                injury_time += 30 + rand() % 30;
                warning = 0;
                game_timer = 0;

                if (sprite[taker_of_penalties[fouling_team ^ 1]].disabled) {
                    taker = nearest_order[fouling_team ^ 1][1];
                    if (sprite[taker].disabled) {
                        taker = nearest_order[fouling_team ^ 1][2];
                        if (sprite[taker].disabled) {
                            taker = nearest_order[fouling_team ^ 1][3];
                            if (sprite[taker].disabled) {
                                taker = nearest_order[fouling_team ^ 1][4];
                            }
                        }
                    }
                } else {
                    taker = taker_of_penalties[fouling_team ^ 1];
                }

                controlled_player[fouling_team ^ 1] = taker;
                fouls_team[fouling_team]++;
                NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);

                sprite[36].xpos = CENTRELINE_X;
                sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
                sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;
            }

            sprite[36].frame = 12;
            scroll_target = 35;

            sprite[taker].xpos = freekick_x;
            sprite[taker].xpos_long = freekick_x << 16;
            sprite[taker].ypos = freekick_y;
            sprite[taker].ypos_long = freekick_y << 16;

            if (game_status == STATUS_ACTIVATE_PENALTY) {
                if (freekick_y < CENTRELINE_Y) {
                    sprite[taker].ypos = freekick_y + 10;
                    sprite[taker].ypos_long = (freekick_y + 10) << 16;
                } else {
                    sprite[taker].ypos = freekick_y - 10;
                    sprite[taker].ypos_long = (freekick_y - 10) << 16;
                }
            }

            if (Teams[0].HumanManaged == OFF) {
                any_changes(0);
                if (player_off[0][0] != -1) {
                    effectcomputersub(0);
                }
            }
            if (Teams[1].HumanManaged == OFF) {
                any_changes(1);
                if (player_off[1][0] != -1) {
                    effectcomputersub(1);
                }
            }

            substitution_check();
        }
    }
}

/*
================
activate_freekick

A free kick is about to be taken. The tactics count on a ball thirty yards further up the pitch, at most on the goal line.
================
*/
void activate_freekick(void)
{
    ball_status = 0;
    ball_with_keeper = 0;

    if (possession == which_way) {
        predicted_ypos = sprite[35].ypos + YARD_SCALE * 30;
    } else {
        predicted_ypos = sprite[35].ypos - YARD_SCALE * 30;
    }

    predicted_xpos = CENTRELINE_X;

    if (predicted_ypos < GOALLINE_TOP) {
        predicted_ypos = GOALLINE_TOP;
    } else if (predicted_ypos > GOALLINE_BOTTOM) {
        predicted_ypos = GOALLINE_BOTTOM;
    }
}

/*
================
activate_spfk

A direct free kick is about to be taken. The tactics count on a ball on the nearer goal line.
================
*/
void activate_spfk(void)
{
    if (sprite[35].ypos < CENTRELINE_Y) {
        predicted_ypos = GOALLINE_TOP;
    } else {
        predicted_ypos = GOALLINE_BOTTOM;
    }

    predicted_xpos = CENTRELINE_X;
    ball_status = 0;
    ball_with_keeper = 0;
}

/*
================
activate_penalty

A penalty is about to be taken. The tactics count on a ball on the nearer goal line.
================
*/
void activate_penalty(void)
{
    if (sprite[35].ypos < CENTRELINE_Y) {
        predicted_ypos = GOALLINE_TOP;
    } else {
        predicted_ypos = GOALLINE_BOTTOM;
    }

    predicted_xpos = CENTRELINE_X;
    ball_status = 0;
    ball_with_keeper = 0;
}

/*
================
activate_shootout

Runs the penalty shootout once the ball has stopped and any goal timer has expired. When one team can no longer be caught, or the teams differ
after five kicks each, the winners celebrate and the match ends; otherwise everybody takes their waiting positions and the next kicker steps up.
================
*/
void activate_shootout(void)
{
    short count;
    short taker;
    // where everybody waits: offsets from CENTRELINE_X and GOALLINE_TOP
    static short penalty_table[32][2] = {
        { -200, 550 }, { -240, 560 }, { -170, 545 }, { -210, 535 }, { -150, 595 }, { -190, 570 }, { -230, 575 }, { -220, 540 },
        { -190, 545 }, { -180, 525 }, { -160, 540 }, { -235, 570 }, { -225, 545 }, { -195, 540 }, { -185, 520 }, { -165, 545 },
        { 200, 550 }, { 240, 560 }, { 170, 545 }, { 210, 535 }, { 150, 595 }, { 190, 570 }, { 230, 575 }, { 220, 540 },
        { 190, 545 }, { 180, 525 }, { 160, 540 }, { 225, 570 }, { 215, 545 }, { 195, 540 }, { 185, 520 }, { 165, 545 }
    };

    GetEnterInfo();

    if (ball_speed || goal_timer) {
        return;
    }

    TheDayTheEarthDidntStandStill(0);

    if (((penalties_taken == 10 || (penalties_taken > 10 && (penalties_taken & 1) == 0)) && pen_gamegoals[0] != pen_gamegoals[1]) ||
            ((pen_gamegoals[0] - pen_gamegoals[1] > 5 - penalties_taken / 2 ||
            pen_gamegoals[1] - pen_gamegoals[0] > 5 - (penalties_taken + 1) / 2) && penalties_taken < 10)) {
        // guess: the crowd's sounds for winners and losers stood here, as in World Challenge
        if (pen_gamegoals[0] > pen_gamegoals[1]) {
            // nothing under this test in the release
        }

        game_status = STATUS_ALL_LEAVE_PITCH;
        game_timer = 0;
        ball_status = 0;
        set_sprite_actions(ACTION_PLAYER_LEAVING);

        celebrating = 0;

        if (pen_gamegoals[1] > pen_gamegoals[0]) {
            for (count = 1; count < 16; count++) {
                sprite[position_swap_table[1][count]].action = ACTION_PLAYER_CELEBRATION;
                IngameSFX(24);
            }
        } else if (pen_gamegoals[1] < pen_gamegoals[0]) {
            for (count = 1; count < 16; count++) {
                sprite[position_swap_table[0][count]].action = ACTION_PLAYER_CELEBRATION;
                IngameSFX(24);
            }
        }

        all_in_position++;
        clock_initialised = 0;
        controlled_player[0] = 255;
        controlled_player[1] = 255;
        return;
    }

    team = penalties_taken & 1;
    which_way = team ^ 1;
    taker = get_shootout_taker();

    ball_with_keeper = 0;
    ball_with_player = 0;
    zero_the_ball();
    zball = 0;

    freekick_y = PENALTY_SPOT_TOP;
    freekick_x = CENTRELINE_X;

    game_status = STATUS_ACTIVATE_PENALTY;
    game_timer = 0;

    for (count = 0; count < 32; count++) {
        NewAction(count, ACTION_PLAYER_AWAITING_PENALTY);

        sprite[count].xpos_long = (penalty_table[count][0] + CENTRELINE_X) << 16;
        sprite[count].xpos = penalty_table[count][0] + CENTRELINE_X;
        sprite[count].ypos_long = (penalty_table[count][1] + GOALLINE_TOP) << 16;
        sprite[count].ypos = penalty_table[count][1] + GOALLINE_TOP;
    }

    NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);
    last_team[taker / 16] = taker;

    sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
    sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

    sprite[position_swap_table[team ^ 1][0]].ypos_long = (GOALLINE_TOP + 10) << 16;
    sprite[position_swap_table[team ^ 1][0]].ypos = GOALLINE_TOP + 10;
    sprite[position_swap_table[team ^ 1][0]].xpos_long = CENTRELINE_X << 16;
    sprite[position_swap_table[team ^ 1][0]].xpos = CENTRELINE_X;

    sprite[36].xpos = CENTRELINE_X;

    penalties_taken++;
}

/*
================
activate_referee

Counts injury time while the referee deals with an incident and returns to the previous match state once the referee is done
================
*/
void activate_referee(void)
{
    injury_time++;

    if (rand() % 2 == 1) {
        injury_time++;
    }

    if (referee_action == 0) {
        game_status = back_status;
        game_timer = 1;
    }
}

/*
================
wait_for_backpass

Does nothing
================
*/
void wait_for_backpass(void)
{
}

/*
================
activate_backpass

Does nothing
================
*/
void activate_backpass(void)
{
}

/*
================
activate_half

Places players and officials at their starting positions for the half. Once everyone is in position on their own side of the halfway line,
it assigns the kickoff taker and receiver and prepares for kickoff.
================
*/
void activate_half(void)
{
    short player;

    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    marker_selected = 0;
    ball_with_player = 0;
    ball_with_keeper = 0;

    TheDayTheEarthDidntStandStill(0);

    if (all_in_position && (game_status == STATUS_ACTIVATE_HALF || game_status == STATUS_ACTIVATE_HALF_2)) {
        for (player = 0; player < 32; player++) {
            if (sprite[player].disabled == 0) {
                sprite[player].xpos_long = sprite[player].targetx << 16;
                sprite[player].xpos = sprite[player].targetx;
                sprite[player].ypos_long = sprite[player].targety << 16;
                sprite[player].ypos = sprite[player].targety;
                all_in_position = 0;
                game_timer = 1;
            }
        }

        sprite[32].xpos_long = (CENTRELINE_X - YARD_SCALE * 15) << 16;
        sprite[32].xpos = CENTRELINE_X - YARD_SCALE * 15;
        sprite[32].ypos_long = (CENTRELINE_Y - YARD_SCALE * 15) << 16;
        sprite[32].ypos = CENTRELINE_Y - YARD_SCALE * 15;

        sprite[33].xpos_long = (TOUCHLINE_LEFT - 32) << 16;
        sprite[33].xpos = TOUCHLINE_LEFT - 32;
        sprite[33].ypos_long = CENTRELINE_Y << 16;
        sprite[33].ypos = CENTRELINE_Y;

        sprite[34].xpos_long = (TOUCHLINE_RIGHT + 32) << 16;
        sprite[34].xpos = TOUCHLINE_RIGHT + 32;
        sprite[34].ypos_long = CENTRELINE_Y << 16;
        sprite[34].ypos = CENTRELINE_Y;
    }

    if (game_timer > 0) {
        game_timer--;
        if (game_timer == 0) {
            old_block[0] = rand() % 60;
            old_block[1] = rand() % 60;

            if (all_in_position == 0) {
                if (which_way == 0) {
                    for (player = 0; player < 16; player++) {
                        if (sprite[player].disabled == 0) {
                            if (sprite[player].targety > CENTRELINE_Y && sprite[player].ypos > CENTRELINE_Y + 20) {
                                sprite[player].action = ACTION_PLAYER_TACTICAL;
                                sprite[player].targety -= 32;
                                game_timer = 1;
                                return;
                            }
                        }
                    }

                    for (player = 16; player < 32; player++) {
                        if (sprite[player].disabled == 0) {
                            if (sprite[player].targety < CENTRELINE_Y && sprite[player].ypos < CENTRELINE_Y - 20) {
                                sprite[player].action = ACTION_PLAYER_TACTICAL;
                                sprite[player].targety += 32;
                                game_timer = 1;
                                return;
                            }
                        }
                    }
                } else {
                    for (player = 0; player < 16; player++) {
                        if (sprite[player].disabled == 0) {
                            if (sprite[player].targety < CENTRELINE_Y && sprite[player].ypos < CENTRELINE_Y - 20) {
                                sprite[player].action = ACTION_PLAYER_TACTICAL;
                                sprite[player].targety += 32;
                                game_timer = 1;
                                return;
                            }
                        }
                    }

                    for (player = 16; player < 32; player++) {
                        if (sprite[player].disabled == 0) {
                            if (sprite[player].targety > CENTRELINE_Y && sprite[player].ypos > CENTRELINE_Y + 20) {
                                sprite[player].action = ACTION_PLAYER_TACTICAL;
                                sprite[player].targety -= 32;
                                game_timer = 1;
                                return;
                            }
                        }
                    }
                }

                team = kickoff_team;
                player = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
                sprite[player].action = ACTION_PLAYER_COLLECTING_KICKOFF;
                kickoff_taker = player;
                kickoff_receiver = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
                sprite[kickoff_receiver].action = ACTION_PLAYER_KICKOFF_RECEIVE;
                possession = kickoff_team;
                game_status = STATUS_WAITING_FOR_KICKOFF;
                skip_setup();
                ball_status = 0;
            } else {
                game_timer++;
            }
        }
    }
}

/*
================
skip_setup

Runs two passes of the match tactics and snaps every active outfield player straight to their target position
================
*/
void skip_setup(void)
{
    short i;
    short twice;

    for (twice = 0; twice < 2; twice++) {
        intelligence_toggle();
        NearestOrdering();
        find_tactic_blocks();
        get_tactic_targets();
        update_defence_tactics();
        update_attack_tactics();
        ManToManMarking();

        for (i = 0; i < 32; i++) {
            if (i != position_swap_table[0][0] && i != position_swap_table[1][0] && sprite[i].disabled == 0) {
                sprite[i].xpos = sprite[i].targetx;
                sprite[i].xpos_long = sprite[i].targetx << 16;
                sprite[i].ypos = sprite[i].targety;
                sprite[i].ypos_long = sprite[i].targety << 16;
            }
        }
    }
}

/*
================
SetUpThrow

Picks a random pitch position near the throw-in for an attacking receiver, places a defender beside them to mark them and sets both to receive
the throw
================
*/
void SetUpThrow(short Defender, short Attacker)
{
    short tempx;
    short tempy;

    if (throw_in_x < CENTRELINE_X) {
        tempx = throw_in_x + (YARD_SCALE * 12 + rand() % (YARD_SCALE * 12));
    } else {
        tempx = throw_in_x - (YARD_SCALE * 12 + rand() % (YARD_SCALE * 12));
    }

    if (throw_in_y < CENTRELINE_Y) {
        tempy = throw_in_y - YARD_SCALE * 12;
        if (tempy < GOALLINE_TOP) {
            tempy = GOALLINE_TOP;
        }
        tempy += (rand() % 24) * YARD_SCALE;
    } else {
        tempy = throw_in_y + YARD_SCALE * 12;
        if (tempy > GOALLINE_BOTTOM) {
            tempy = GOALLINE_BOTTOM;
        }
        tempy -= (rand() % 24) * YARD_SCALE;
    }

    sprite[Attacker].ActionX = tempx;
    sprite[Attacker].ActionY = tempy;

    sprite[Defender].ActionY = tempy;
    if (throw_in_x < CENTRELINE_X) {
        sprite[Defender].ActionX = tempx + 32;
    } else {
        sprite[Defender].ActionX = tempx - 32;
    }

    NewAction(Defender, ACTION_PLAYER_THROW_RECEIVER);
    sprite[Defender].Info = Attacker;

    NewAction(Attacker, ACTION_PLAYER_THROW_RECEIVER);
    sprite[Attacker].Info = -1;
}

/*
================
FindManOfTheMatch

Computes each active starting player's full-time performance and writes the team and player index of the man of the match to mom_team and
man_of_match. When players tie for the top performance, it breaks the tie using a bonus rating and adds one to the winner's performance.
================
*/
void FindManOfTheMatch(short *mom_team, short *man_of_match)
{
    short team;
    short player;
    short found;
    short best_performance = 0;
    short more_than_one = 0;
    short rating;
    struct {
        unsigned int team : 1;
        unsigned int player : 7;
    } best_player;
    Football_PlayerMatchRecordT Record;    // nothing reads it

    for (team = 0; team < 2; team++) {
        for (player = 0; player < 11; player++) {
            Football_GetPlayerMatchRecord(&Record, team, player);
            if (Football_PlayerHasPlayedOutfield(team, player) || Football_PlayerHasPlayedInGoal(team, player)) {
                found = team * 16 + player;
                sprite[found].Performance = CalcGamePerformance(1, found);
                if (sprite[found].Performance > best_performance) {
                    best_performance = sprite[found].Performance;
                    best_player.team = team;
                    best_player.player = player;
                    more_than_one = 0;
                } else if (sprite[found].Performance == best_performance && best_performance > 0) {
                    more_than_one = 1;
                }
            }
        }
    }

    if (more_than_one) {
        for (team = 0; team < 2; team++) {
            Football_GetPlayerMatchRecord(&Record, team, player);    // player is 11 here; nothing reads Record
            for (player = 0; player < 11; player++) {
                found = team * 16 + player;
                if (sprite[found].Performance == best_performance) {
                    rating = 0;
                    if (sprite[found].GoalsScored >= 3) {
                        rating = sprite[found].GoalsScored * 100;
                    }
                    rating += sprite[found].Assists * 50;
                    rating += (sprite[found].ShotsHeld + sprite[found].ShotsParried + sprite[found].ShotsTipped) * 20;
                    if (sprite[found].Touches > 0) {
                        rating += sprite[found].KeptPossession * 100 / sprite[found].Touches;
                    }
                    if (rating > 0) {    // BUG: compares against 0 instead of the best rating, so the last tied player with a positive rating wins
                        best_player.team = team;
                        best_player.player = player;
                    }
                }
            }
        }

        found = best_player.team * 16 + best_player.player;
        sprite[found].Performance++;
    }

    *mom_team = best_player.team;
    *man_of_match = best_player.player;
}

/*
================
effectcomputersub

Makes a computer-controlled team's pending substitution if substitutions remain and none is already underway, then updates manager tactics
================
*/
void effectcomputersub(short team)
{
    short replacement;    // our name

    GetEnterInfo();

    if (no_subs[team] < avail_subs && sub[team] == 0 && game_status != STATUS_ACTIVATE_SUBSTITUTION) {
        replacement = computer_manager_replacement(team, player_off[team][0]);
        if (replacement >= 0) {
            Football_EffectSubstitution(team, replacement - team * 16, player_off[team][0] - team * 16);
            ManagerTactics();
        }
        sub[team] = 0;
    }
}

/*
================
DoSubTacOnSelBut

Toggles the pending substitution flag for the first human-managed team
================
*/
void DoSubTacOnSelBut(void)
{
    static EnterGameInfoT *GameInfo;

    GameInfo = GetEnterInfo();

    if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
        if (Football_AwaitingSubstitution[0] == 1) {
            Football_AwaitingSubstitution[0] = 0;
        } else {
            Football_AwaitingSubstitution[0] = 1;
        }
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF) {
        if (Football_AwaitingSubstitution[1] == 1) {
            Football_AwaitingSubstitution[1] = 0;
        } else {
            Football_AwaitingSubstitution[1] = 1;
        }
    }
}
