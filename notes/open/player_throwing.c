// player_throwing (ko/players.c, 2008 bytes): 16 of 502 instructions differ, all by the register alone
//
// OPEN: only s6 and s7 are exchanged: the original has item in s6 and the address of YARD_SCALE in s7. The compiler's own list of registers shows how
// close it is: it gives them out by uses and length of life, 24 / 292 for YARD_SCALE here against 27 / 331 for item, so item would have to live three
// to twelve instructions less, or YARD_SCALE three more, with the same instructions in the end. One use of item more puts it into s5. Tried, about 60
// forms: item-> against sprite[player]. at each place, the turn of the thrower in one, two or three statements, the sum of throw_velocity in other
// orders, quick and illegal compared with 0 or 1, for against while, nested tests, the goals in another order, item set later, the marker's place as
// a chained assignment, positioning_pause and illegal in another order, and an early return in place of the else.
/*
================
player_throwing

The player stands at the touchline with the ball in his hands and looks for somebody to throw it to: far from the goal the next one within 30 yards,
otherwise one who is near or in the direction in which the team wants to go. He waits up to 600 frames until the receivers are in place, and a team
that doesn't lag behind waits less. The marker shows the chosen player, and how hard the throw will be decides how far he steps back.
================
*/
void player_throwing(short player)
{
    short illegal;
    short attempts;
    short loop;
    short quick = 0;
    short angle;
    short direction;
    spinfo *item;
    static short target_no;
    static short in_progress;
    static short positioning_pause;

    item = &sprite[player];

    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zball = 0;
    zero_the_ball();
    item->inertia = 0;

    if (GameOldGoals[team] + gamegoals[team] - (GameOldGoals[team ^ 1] + gamegoals[team ^ 1]) < 0) {
        quick = 1;
        positioning_pause = 600;
    }

    for (loop = team * 16; loop < team * 16 + 16; loop++) {
        if (sprite[loop].action == ACTION_PLAYER_THROW_RECEIVER && sprite[loop].Struck == 0 && positioning_pause < 600) {
            positioning_pause++;
            item->frame = 0;
            Animation(player, 43, 1, ACTION_PLAYER_TACTICAL);
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
            return;
        }
    }

    if (sprite[36].frame != 13) {
        sprite[36].frame = 13;
        target_no = -1;
        in_progress = 0;
        possession = team;
    }

    illegal = 1;
    FindGoalDistance(player, team);

    if (in_progress == 0) {
        attempts = 10;
        while (attempts && goal_distance > YARD_SCALE * 60) {
            attempts--;
            target_no++;
            if (target_no > 9) {
                target_no = 0;
            }

            if (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 30 ||
                    sprite[nearest_order[team][target_no]].disabled || nearest_order[team][target_no] == player) {
                illegal = 1;
            } else {
                marker_selected = nearest_order[team][target_no];
                illegal = 0;
                attempts = 0;
            }
        }

        direction = FindIdealDirection(player, 1, team);

        if (illegal) {
            attempts = 10;
            while (attempts) {
                attempts--;
                target_no++;
                if (target_no > 9) {
                    target_no = 0;
                }

                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, sprite[nearest_order[team][target_no]].xpos,
                        sprite[nearest_order[team][target_no]].ypos) - direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 50 ||
                        sprite[nearest_order[team][target_no]].disabled || nearest_order[team][target_no] == player ||
                        (sprite[nearest_order[team][target_no]].realdist > YARD_SCALE * 30 && angle > 20)) {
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

        in_progress = rand() % 50 + 10;
        if (quick) {
            in_progress /= rand() % 5 + 1;
        }

        if (marker_selected != -1) {
            sprite[36].xpos = sprite[marker_selected].xpos;
            marker_x = sprite[36].xpos;
            sprite[36].ypos = sprite[marker_selected].ypos;
            marker_y = sprite[36].ypos;

            sprite[marker_selected].targetx = sprite[marker_selected].xpos;
            sprite[marker_selected].targety = sprite[marker_selected].ypos;
        }

        item->frame = 0;
        Animation(player, 43, 1, ACTION_PLAYER_TACTICAL);
        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
    } else {
        item->frame = 0;
        Animation(player, 43, 1, ACTION_PLAYER_TACTICAL);
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);
        marker_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[36].xpos, sprite[36].ypos);

        in_progress--;
        if (in_progress < 2) {
            angle = abs(FindIdealDirection(player, 1, team) - item->dir);
            if (angle > 128) {
                angle = 256 - angle;
            }
            angle /= 3;
            angle -= 24;

            throw_velocity = marker_distance / (YARD_SCALE * 66 / 100) + angle;
            if (throw_velocity > 80) {
                throw_velocity = 80;
            }

            if (throw_velocity < 50) {
                NewAction(player, ACTION_PLAYER_THROW_BACK_SHORT);
            } else {
                NewAction(player, ACTION_THROW_WALK_BACK);
            }

            if (marker_selected > 0 && marker_selected < 32) {
                sprite[marker_selected].targetx = sprite[marker_selected].xpos;
                sprite[marker_selected].targety = sprite[marker_selected].ypos;
            }

            throw_height = throw_velocity;
            pass_destx = sprite[36].xpos;
            pass_desty = sprite[36].ypos;
            pass_to = marker_selected;
            scroll_target = 35;
            sprite[36].ypos = OFF_SCREEN;
            sprite[36].frame = 12;
            positioning_pause = 0;
        }
    }
}
