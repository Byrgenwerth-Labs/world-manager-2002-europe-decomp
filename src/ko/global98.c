// global98.c -- the geometry of the pitch, the movements of the players, and what a player with the ball decides

#include "common.h"

short dir_choice[16] = { 100, 90, 75, 45, 20, 10, 3, 2, 2, 2, 3, 10, 20, 45, 75, 90 };

/*
================
find_direction

The direction from one point to another, as a part of a circle that is divided into TotAngles (a power of two).
0 is up the pitch, and the numbers go round clockwise.
================
*/
int find_direction(int x1, int y1, int x2, int y2, int TotAngles)
{
    int angle;    // our name

    angle = atan2f(x2 - x1, y1 - y2) / 6.2831855f * TotAngles + 0.5;

    return angle & (TotAngles - 1);
}

/*
================
AngleToCoords

Leaves in MoveX and MoveY the way of the length Dist in the direction InputAngle, which counts in parts of a circle of
TotFrameAngles. MoveY grows up the pitch, against the direction in which places on it are counted.
================
*/
void AngleToCoords(int InputAngle, int Dist, int TotFrameAngles)
{
    float angle;

    angle = InputAngle * 6.2831855f / TotFrameAngles;

    MoveY = cosf(angle) * Dist;
    MoveX = sinf(angle) * Dist;
}

/*
================
FindDirection256

The direction from one point to another, 0 to 255
================
*/
short FindDirection256(short Xfrom, short Yfrom, short Xto, short Yto)
{
    return find_direction(Xfrom, Yfrom, Xto, Yto, 256);
}

/*
================
Movement

Moves the player who is being worked on by one frame in the direction in which Player looks. The player's pace and what
drives the team on just now (team_impetus) add to Speed. The value that the caller gives for Acceleration isn't used.
================
*/
void Movement(short Player, short Speed, short Acceleration)
{
    Acceleration = team_impetus[Player / 16];

    if (Acceleration > 20) {
        Acceleration = 20;
    }

    Speed += Acceleration;

    AngleToCoords(sprite[Player].dir, Speed, 256);
    sprite_xpos_long += MoveX * 1000 * (sprite[Player].Pace + 500) / 600;
    sprite_ypos_long -= MoveY * 1000 * (sprite[Player].Pace + 500) / 600;
}

/*
================
MovementWithDirection

Moves the player who is being worked on by one frame in the direction Dir, faster for a player with more pace.
Acceleration isn't used.
================
*/
void MovementWithDirection(short Player, short Speed, short Dir, short Acceleration)
{
    AngleToCoords(Dir, Speed, 256);
    sprite_xpos_long += MoveX * 1000 * (sprite[Player].Pace + 500) / 600;
    sprite_ypos_long -= MoveY * 1000 * (sprite[Player].Pace + 500) / 600;
}

/*
================
FindDistance

About how far two points are apart: the longer side and half of the shorter one
================
*/
short FindDistance(short X1, short Y1, short X2, short Y2)
{
    short tempx;
    short tempy;

    tempx = abs(X1 - X2);
    tempy = abs(Y1 - Y2);

    if (tempy < tempx) {
        tempy /= 2;
    } else {
        tempx /= 2;
    }

    return tempx + tempy;
}

/*
================
AmIThere

Tells whether MyX, MyY is within 5 units of TargX, TargY while the ball is lower than Height: 0 if it is, otherwise the distance and one
================
*/
short AmIThere(short MyX, short MyY, short TargX, short TargY, short Height)
{
    short dist;

    dist = FindDistance(MyX, MyY, TargX, TargY);

    if (dist > 5 || zball >= Height) {
        return dist + 1;
    }

    return 0;
}

/*
================
AmIThereJump

AmIThere for somebody who jumps or dives: CheckDist says how far that reaches
================
*/
short AmIThereJump(short MyX, short MyY, short TargX, short TargY, short CheckDist, short Height)
{
    short dist;

    dist = FindDistance(MyX, MyY, TargX, TargY);

    if (dist > CheckDist || zball >= Height) {
        return dist + 1;
    }

    return 0;
}

/*
================
AmIThereDiveHead

The same for a diving header: within CheckDist units, and with the ball lower than 110
================
*/
short AmIThereDiveHead(short MyX, short MyY, short TargX, short TargY, short Player, short CheckDist)
{
    short dist;

    dist = FindDistance(MyX, MyY, TargX, TargY);

    if (dist > CheckDist || zball >= 110) {
        return dist + 1;
    }

    return 0;
}

/*
================
NewAction

Lets a player, the referee or anybody else on the pitch begin an action: its frames start at 0, and what belonged to the action before is cleared
================
*/
void NewAction(short Player, short Action)
{
    if (Player >= 0 && Player < 37) {
        sprite[Player].action = Action;
        sprite[Player].frame = 0;
        sprite[Player].timer = 0;
        sprite[Player].Htimer = 0;
        sprite[Player].Info = 0;
        sprite[Player].Struck = 0;
        sprite[Player].zpos = 0;
        sprite[Player].Hit = 0;
    }
}

/*
================
RunToPoint

Lets a player run to a place, one frame at a time, or walk there when Walk is set. During play a player of the team without
the ball sprints when the opponent on the ball is nearer to the place. Who is there already while that opponent has the ball
soon turns to defending, and so does somebody under a high ball. A player whom others block for 20 frames stands still.
================
*/
void RunToPoint(short Player, short TargetX, short TargetY, short Walk)
{
    short direction;
    short pace;
    short anim;
    short dist1;
    short dist2;

    if (sprite[Player].bdist < 19 && zball > 200) {
        if (Player != position_swap_table[Player / 16][0]) {
            NewAction(Player, ACTION_PLAYER_ALERT_DEFEND);
        }
        return;
    }

    direction = FindDirection256(sprite_xpos, sprite_ypos, TargetX, TargetY);

    dist1 = abs(sprite[Player].dir - direction);
    if (dist1 > 128) {
        dist1 = 256 - dist1;
    }

    if (dist1 > 16) {
        // guess: only the division by 100 is proven, and that nothing reads its result
        pace = dist1 / 100;
    }

    if (abs(sprite[Player].dir - direction) > 248 || abs(sprite[Player].dir - direction) < 8 || sprite[Player].frame == -1) {
        sprite[Player].dir = direction;
    } else {
        TurnToPoint(Player, direction, 2);
    }

    if (game_status < STATUS_ACTIVATE_THROW_IN) {
        if (possession != team) {
            if (controlled_player[team ^ 1] != 255) {
                dist1 = FindDistance(sprite_xpos, sprite_ypos, TargetX, TargetY);
                dist2 = FindDistance(sprite[controlled_player[team ^ 1]].xpos, sprite[controlled_player[team ^ 1]].ypos, TargetX, TargetY);

                if (dist1 < 8 && (sprite[controlled_player[team ^ 1]].poss || sprite[controlled_player[team ^ 1]].kicked)) {
                    sprite[Player].Htimer++;
                    if (sprite[Player].Htimer > 5) {
                        if (Player != position_swap_table[Player / 16][0]) {
                            NewAction(Player, ACTION_PLAYER_ALERT_DEFEND);
                        }
                    }
                    return;
                }

                sprite[Player].Htimer = 0;
                if (dist2 < dist1 && 5000 / sprite[Player].Tackling < dist1) {
                    pace = 160;
                    anim = 8;
                } else {
                    pace = 125;
                    anim = 7;
                }
            } else {
                pace = 125;
                anim = 7;
            }
        } else {
            pace = 125;
            anim = 7;
        }
    } else {
        if (sprite[Player].action != ACTION_PLAYER_SPFK_WALL) {
            pace = 64;
            anim = 6;
        } else {
            pace = 125;
            anim = 7;
        }
    }

    if (Walk) {
        pace = 36;
        anim = 142;
    }

    if (CollisionDetection(Player) == 0 || game_status != STATUS_GAME_IN_PROGRESS) {
        Movement(Player, pace, 1);
        sprite[Player].Blocked = 0;
    } else {
        sprite[Player].Blocked++;
    }

    if (sprite[Player].Blocked < 20) {
        sprite_xpos++;
        AnimationLoop(Player, anim, 1, 0);
    } else {
        sprite[Player].Blocked = 20;
        LookInDirection(Player, sprite[Player].dir);
    }
}

/*
================
TurnToPoint

Turns a player towards Direction, the shorter way round: by an amount that grows with the player's agility and is twice as
large while the ball hardly moves, with Mode 2 always by 6 and with Mode 1 by 1 of 256 parts of a circle. A player who is nearly
there, or whose motion hasn't begun, turns at once.
================
*/
void TurnToPoint(short Player, short Direction, short Mode)
{
    short amount;

    amount = sprite[Player].Agility / 30 + 3;
    if (ball_speed < 3) {
        amount *= 2;
    }

    if (Mode == 1) {
        amount = 1;
    } else if (Mode == 2) {
        amount = 6;
    }

    if (Direction != sprite[Player].dir) {
        if (abs(sprite[Player].dir - Direction) > 256 - amount || abs(sprite[Player].dir - Direction) < amount || sprite[Player].frame == -1) {
            sprite[Player].dir = Direction;
            return;
        }

        if ((sprite[Player].dir < Direction && Direction - sprite[Player].dir < 128) ||
                (sprite[Player].dir > Direction && sprite[Player].dir - Direction > 128)) {
            sprite[Player].dir += amount;
        } else {
            sprite[Player].dir -= amount;
        }
        sprite[Player].dir &= 0xFF;
    }
}

/*
================
DribbleToPoint

What a player with the ball does, each time that one of his feet can reach it: he shoots, crosses, passes, clears the ball, or runs on with
it in the direction that is safest and leads to the goal. The orders that the tactics give him, his abilities and chance decide. In the
frames between he only runs.
================
*/
void DribbleToPoint(short Player)
{
    short direction;
    short dribble_ease;
    short ideal_direction;
    short dribble_type;
    short angle;
    short pass;
    short def_dribble;
    short temp;
    short dir;
    short tempdir;
    short tempx;
    short tempy;
    short distance;
    short doit;
    spinfo *item;    // our name


    item = &sprite[Player];
    direction = item->dir;
    dribble_type = 0;
    doit = 0;
    ideal_direction = FindIdealDirection(Player, 0, team);

    if ((item->frame == 11 && item->LeftLogic) || (item->frame == 27 && item->RightLogic)) {
        doit = 1;
        def_dribble = goal_distance / 5;
        def_dribble -= 200;
        if (def_dribble < 0) {
            def_dribble = 0;
        }

        if (item->poss) {
            dribble_type = 0;
            direction = SafeToDribble(Player, ideal_direction, &distance);

            if (direction >= 0) {
                temp = abs(ideal_direction - direction);
                if (temp > 128) {
                    temp = 256 - temp;
                }
                tempdir = abs(item->dir - ideal_direction);
                if (tempdir > 128) {
                    tempdir = 256 - tempdir;
                }
                distance = distance * (128 - tempdir) / 128;

                if (temp <= 32) {
                    dribble_type = distance / ((100 - item->Dribble) * 2 + 120);
                    if (dribble_type > 3) {
                        dribble_type = 3;
                    }
                    dribble_type--;
                }

                if ((ideal_direction > 48 && ideal_direction < 80) || (ideal_direction > 176 && ideal_direction < 208)) {
                    dribble_type = 0;
                }
                if (tempdir > 32 && dribble_type >= 0) {
                    dribble_type = 0;
                }
                if (dribble_type < 0) {
                    dribble_type = 0;
                    direction = -1;
                }
            }

            if (rand() % (item->Outlook + 101) == 0) {
                if (sprite[controlled_player[team ^ 1]].realdist < 32) {
                    if (goal_distance < YARD_SCALE * 25) {
                        NewAction(Player, ACTION_PLAYER_TAKES_DIVE);
                        return;
                    }
                }
            }

            if ((item->frame == 11 && item->LeftLogic) || (item->frame == 27 && item->RightLogic)) {
                if (goal_distance < YARD_SCALE * 10) {
                    if (CheckForShot(Player, direction)) {
                        ShootToPoint(Player, 0);
                        return;
                    }
                }

                if (item->LongBall && goal_distance > 1400) {
                    if (Football_AwaitingSubstitution[team]) {
                        if (sprite_xpos < CENTRELINE_X) {
                            tempx = TOUCHLINE_LEFT;
                        } else {
                            tempx = TOUCHLINE_RIGHT;
                        }
                        tempy = sprite_ypos;
                        if (sprite[Player].dir < 64 || sprite[Player].dir > 192) {
                            tempy -= rand() % 250;
                        } else {
                            tempy += rand() % 250;
                        }
                        SetUpPanic(Player, FindDirection256(sprite_xpos, sprite_ypos, tempx, tempy));
                        return;
                    }

                    if (item->Feed > 0) {
                        temp = position_swap_table[team][item->Feed];
                        if (sprite[temp].disabled) {
                            temp = -1;
                        } else {
                            dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[temp].xpos, sprite[temp].ypos);
                            ideal_direction = FindIdealDirection(Player, 1, team);
                            dir = abs(dir - ideal_direction);
                            if (dir > 128) {
                                dir = 256 - dir;
                            }
                            if (dir > 64) {
                                temp = -1;
                            }

                            if (temp >= 0) {
                                pass = abs(sprite[Player].xpos - sprite[temp].xpos);
                                tempy = abs(sprite[Player].ypos - sprite[temp].ypos);
                                AngleToCoords(dir, pass, 256);
                                distance = abs(MoveX);
                                AngleToCoords(dir, tempy, 256);
                                distance += abs(MoveY);

                                if (distance < YARD_SCALE * 60) {
                                    SetUpSpacePass(Player, temp);
                                    return;
                                } else if (sprite[nearest_order[team ^ 1][0]].realdist > 54) {
                                    SetUpPanic(Player, ideal_direction);
                                    return;
                                }
                            } else if (sprite[nearest_order[team ^ 1][0]].realdist < 27) {
                                SetUpPanic(Player, sprite[Player].dir);
                                return;
                            }
                        }
                    }

                    if (item->FeedAreaY >= 0) {
                        FindFeedArea(Player, team);
                        pass = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
                        if (FindDistance(FeedAreaX, FeedAreaY, sprite[pass].xpos, sprite[pass].ypos) < YARD_SCALE * 20) {
                            dir = FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY);
                            ideal_direction = FindIdealDirection(Player, 1, team);
                            dir = abs(dir - ideal_direction);
                            if (dir > 128) {
                                dir = 256 - dir;
                            }
                            if (dir > 64) {
                                temp = -1;
                            }

                            if (temp >= 0) {    // BUG: without a player in Feed nothing has set temp for this
                                pass = abs(sprite[Player].xpos - FeedAreaX);
                                tempy = abs(sprite[Player].ypos - FeedAreaY);
                                AngleToCoords(dir, pass, 256);
                                distance = abs(MoveX);
                                AngleToCoords(dir, tempy, 256);
                                distance += abs(MoveY);

                                if (distance < YARD_SCALE * 60) {
                                    SetUpSpacePass(Player, -2);
                                    return;
                                } else if (sprite[nearest_order[team ^ 1][0]].realdist > 54) {
                                    SetUpPanic(Player, ideal_direction);
                                    return;
                                }
                            } else if (sprite[nearest_order[team ^ 1][0]].realdist < 27) {
                                SetUpPanic(Player, sprite[Player].dir);
                                return;
                            }
                        }
                    } else if (direction == -1) {
                        GetPanicDir(Player);
                        SetUpPanic(Player, ideal_direction);
                        return;
                    }
                }

                if (direction != -1) {
                    if (Football_AwaitingSubstitution[team] && goal_distance > 1400) {
                        if (sprite_xpos < CENTRELINE_X) {
                            tempx = TOUCHLINE_LEFT;
                        } else {
                            tempx = TOUCHLINE_RIGHT;
                        }
                        tempy = sprite_ypos;
                        if (sprite[Player].dir < 64 || sprite[Player].dir > 192) {
                            tempy -= rand() % 250;
                        } else {
                            tempy += rand() % 250;
                        }
                        SetUpPanic(Player, FindDirection256(sprite_xpos, sprite_ypos, tempx, tempy));
                        return;
                    }

                    dribble_ease = abs(direction - ideal_direction);
                    if (dribble_ease > 128) {
                        dribble_ease = 256 - dribble_ease;
                    }
                    dribble_ease += def_dribble / 2;
                    def_dribble = 3 - dribble_type;
                    dribble_ease *= def_dribble;

                    if (CheckForShot(Player, direction)) {
                        ShootToPoint(Player, 0);
                        return;
                    }
                } else {
                    if (CheckForShot(Player, -1)) {
                        ShootToPoint(Player, 0);
                        return;
                    }

                    dribble_ease = 200;
                    pass = CheckForCross(Player);
                    if (pass >= 0) {
                        if (SetUpCross(Player, pass, sprite[pass].xpos, sprite[pass].ypos, -1) == 0) {
                            return;
                        }
                    } else if (pass >= -2) {
                        if (SetUpCross(Player, pass, 0, 0, -1) == 0) {
                            return;
                        }
                    }

                    if (team_impetus[team] > team_impetus[team ^ 1]) {
                        if (item->Vision > rand() % 100) {
                            pass = CheckForSpacePass(Player, 0);
                            if (pass != -3) {
                                SetUpSpacePass(Player, pass);
                                return;
                            }
                        }
                        if (item->Passing > rand() % 100) {
                            pass = CheckForPass(Player, 1);
                            if (pass != -3) {
                                if (pass < 0) {
                                    SetUpPass(Player, pass, 0, 0);
                                } else {
                                    SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                }
                                return;
                            }
                        }
                    } else {
                        if (item->Passing > rand() % 100) {
                            pass = CheckForPass(Player, 1);
                            if (pass != -3) {
                                if (pass < 0) {
                                    SetUpPass(Player, pass, 0, 0);
                                } else {
                                    SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                }
                                return;
                            }
                        }
                        if (item->Vision > rand() % 100) {
                            pass = CheckForSpacePass(Player, 0);
                            if (pass != -3) {
                                SetUpSpacePass(Player, pass);
                                return;
                            }
                        }
                    }

                    if (item->Passing > rand() % 100) {
                        pass = CheckForHighPass(Player);
                        if (pass != -3) {
                            SetUpHighPass(Player, pass);
                            return;
                        }
                    }
                    if (item->Vision > rand() % 100) {
                        pass = CheckForHighSpacePass(Player);
                        if (pass != -3) {
                            SetUpHighSpacePass(Player, pass);
                            return;
                        }
                    }

                    if (goal_distance > 1600 && sprite[Player].Position < 5) {
                        if (sprite[nearest_order[team ^ 1][0]].realdist < 27) {
                            SetUpPanic(Player, sprite[Player].dir);
                            return;
                        } else {
                            GetPanicDir(Player);
                            SetUpPanic(Player, ideal_direction);
                            return;
                        }
                    }

                    AngleToCoords(direction, 100, 256);
                    if (sprite[35].ypos - MoveY < GOALLINE_TOP || sprite[35].ypos - MoveY > GOALLINE_BOTTOM ||
                            sprite[35].xpos + MoveX < TOUCHLINE_LEFT || sprite[35].xpos + MoveX > TOUCHLINE_RIGHT) {
                        xvball = 0;
                        yvball = 0;
                        NewAction(Player, ACTION_PLAYER_FOOT_ON_BALL);
                        return;
                    }
                }

                if (rand() % (item->Intelligence + 1) > dribble_ease) {
                    if ((team == which_way && sprite_ypos < last_defender[team ^ 1]) ||
                        (team != which_way && sprite_ypos > last_defender[team ^ 1]) ||
                        (direction > 30 && direction < 98) || (direction > 158 && direction < 226)) {
                        pass = CheckForCross(Player);
                        if (pass != -3) {
                            if (SetUpCross(Player, pass, sprite[pass].xpos, sprite[pass].ypos, direction) == 0) {
                                return;
                            }
                        }

                        if (item->EarlyCross == 0 || rand() % (item->Dribble + 1) > dribble_ease) {
                            if (GetRandOf(item->Passing, 100) < item->Passing) {
                                pass = CheckForForwardPass(Player, 0);
                                if (pass != -3) {
                                    if (pass < 0) {
                                        SetUpPass(Player, pass, 0, 0);
                                    } else {
                                        SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                    }
                                    return;
                                }
                            }
                            if (GetRandOf(item->Vision, 100) < item->Vision) {
                                pass = CheckForAttackingPass(Player);
                                if (pass != -3) {
                                    SetUpAttackSpacePass(Player, pass);
                                    return;
                                }
                            }
                            if (item->Vision > rand() % 100) {
                                pass = CheckForSpacePass(Player, 0);
                                if (pass != -3) {
                                    SetUpSpacePass(Player, pass);
                                    return;
                                }
                                pass = CheckForHighSpacePass(Player);
                                if (pass != -3) {
                                    SetUpHighSpacePass(Player, pass);
                                    return;
                                }
                            }
                            if (item->Passing > rand() % 100) {
                                pass = CheckForPass(Player, 0);
                                if (pass != -3) {
                                    if (pass < 0) {
                                        SetUpPass(Player, pass, 0, 0);
                                    } else {
                                        SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                    }
                                    return;
                                }
                            }
                            if (item->Passing > rand() % 100) {
                                pass = CheckForHighPass(Player);
                                if (pass != -3) {
                                    SetUpHighPass(Player, pass);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    if ((team == which_way && sprite_ypos < last_defender[team ^ 1]) ||
                        (team != which_way && sprite_ypos > last_defender[team ^ 1]) ||
                        (direction > 30 && direction < 98) || (direction > 158 && direction < 226)) {
                        if (100 - item->Passing < dribble_ease + rand() % 50) {
                            if (GetRandOf(item->Passing, 100) < item->Passing) {
                                pass = CheckForForwardPass(Player, 0);
                                if (pass != -3) {
                                    if (pass < 0) {
                                        SetUpPass(Player, pass, 0, 0);
                                    } else {
                                        SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                    }
                                    return;
                                }
                            }
                            pass = CheckForCross(Player);
                            if (pass != -3) {
                                if (SetUpCross(Player, pass, sprite[pass].xpos, sprite[pass].ypos, direction) == 0) {
                                    return;
                                }
                            }
                            if (item->Vision > rand() % 100) {
                                pass = CheckForAttackingPass(Player);
                                if (pass != -3) {
                                    SetUpAttackSpacePass(Player, pass);
                                    return;
                                }
                            }
                            if (item->Vision > rand() % 100) {
                                pass = CheckForSpacePass(Player, 0);
                                if (pass != -3) {
                                    SetUpSpacePass(Player, pass);
                                    return;
                                }
                            }
                            if (item->Vision > rand() % 100) {
                                pass = CheckForHighSpacePass(Player);
                                if (pass != -3) {
                                    SetUpHighSpacePass(Player, pass);
                                    return;
                                }
                            }
                            if (item->Passing > rand() % 100) {
                                pass = CheckForPass(Player, 0);
                                if (pass != -3) {
                                    if (pass < 0) {
                                        SetUpPass(Player, pass, 0, 0);
                                    } else {
                                        SetUpPass(Player, pass, sprite[pass].xpos, sprite[pass].ypos);
                                    }
                                    return;
                                }
                            }
                            if (item->Passing > rand() % 100) {
                                pass = CheckForHighPass(Player);
                                if (pass != -3) {
                                    SetUpHighPass(Player, pass);
                                    return;
                                }
                            }
                        }
                    }
                }
            }

            if (item->frame == 11 || item->frame == 27) {
                if (direction >= 0) {
                    if ((item->dir < direction && direction - item->dir < 128) ||
                            (item->dir > direction && item->dir - direction > 128)) {
                        angle = abs(direction - item->dir);
                        if (angle > 128) {
                            angle = 256 - angle;
                        }
                        if (angle < 24) {
                            item->dir = direction;
                        } else if (angle < 48) {
                            item->facing = direction;
                            if (StayOn(Player, 7) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN1R);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else if (angle < 80) {
                            item->facing = direction;
                            if (StayOn(Player, 16) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN2R);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else if (angle < 112) {
                            item->facing = direction;
                            if (StayOn(Player, 20) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN3R);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else {
                            item->facing = direction;
                            if (StayOn(Player, 12) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN4);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        }
                    } else {
                        angle = abs(direction - item->dir);
                        if (angle > 128) {
                            angle = 256 - angle;
                        }
                        if (angle < 24) {
                            item->dir = direction;
                        } else if (angle < 48) {
                            item->facing = direction;
                            if (StayOn(Player, 14) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN1L);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else if (angle < 80) {
                            item->facing = direction;
                            if (StayOn(Player, 10) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN2L);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else if (angle < 112) {
                            item->facing = direction;
                            if (StayOn(Player, 19) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN3L);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        } else {
                            item->facing = direction;
                            if (StayOn(Player, 12) == 0) {
                                NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN4);
                            } else {
                                SetUpNewBackHeel(Player);
                            }
                            return;
                        }
                    }
                } else {
                    AngleToCoords(item->dir, 200, 256);
                    if (sprite[35].ypos - MoveY > GOALLINE_TOP && sprite[35].ypos - MoveY < GOALLINE_BOTTOM &&
                            sprite[35].xpos + MoveX > TOUCHLINE_LEFT && sprite[35].xpos + MoveX < TOUCHLINE_RIGHT) {
                        TurnToPoint(Player, ideal_direction, 2);
                        TurnToPoint(Player, ideal_direction, 2);
                        TurnToPoint(Player, ideal_direction, 2);
                        TurnToPoint(Player, ideal_direction, 2);
                        dribble_type = 0;
                        angle = 0;
                        direction = item->dir;
                    }
                }
            }
        }
    }

    Movement(Player, 100, 1);
    AnimationLoop(Player, 70, 1, 0);

    if (item->kicked == 0 && item->poss) {
        if (doit && angle < 16 && direction >= 0) {
            item->dir = direction;
            switch (dribble_type) {
                case 0:
                    DribbleVelocity(item->dir, 200, Player);
                    item->inertia = 0;
                    set_offside_flags(Player);
                    break;

                case 1:
                    DribbleVelocity(item->dir, item->Dribble * 2, Player);
                    item->inertia = 1;
                    set_offside_flags(Player);
                    NewAction(Player, ACTION_PLAYER_DRIBBLED);
                    break;

                case 2:
                    if (rand() % 400 < item->Dribble) {
                        sprite[Player].KeyActions[KEY_RUN]++;
                    }
                    sprite[Player].RunsMade++;
                    DribbleVelocity(item->dir, item->Dribble, Player);
                    item->inertia = 2;
                    set_offside_flags(Player);
                    NewAction(Player, ACTION_PLAYER_DOUBLE_DRIBBLE);
                    break;
            }
        } else if (direction >= 0) {
            TurnToPoint(Player, direction, 2);
            CentreBall(Player);
        } else {
            NewAction(Player, ACTION_PLAYER_FOOT_ON_BALL);
        }
    }
}

/*
================
RunToDefend

What a defender does about the opponent with the ball. Who is close enough runs to where the ball will be and tries a tackle.
Who is further away, and no nearer to the ball than that opponent, first runs into the way that the opponent will take to the
goal. A defender who has to run after the opponent runs past him on the inner side.
================
*/
void RunToDefend(short Player)
{
    short targetman;
    short targetx;
    short targety;
    short temp;
    short defend_distance;
    short override;

    ControlCheck(possession);
    targetman = controlled_player[possession];

    override = sprite[Player].realdist < sprite[targetman].realdist;

    defend_distance = goal_distance / 30 + 16;
    defend_distance += sprite[Player].realdist / 4;
    defend_distance = defend_distance * 100 / sprite[Player].Tackling;

    if (targetman < (Player / 16 ^ 1) * 16 || targetman > (Player / 16 ^ 1) * 16 + 16) {
        RunToPoint(Player, predicted_xpos_close, predicted_ypos_close, 0);
        return;
    }

    if (defend_distance > 100 && override == 0) {
        temp = FindIdealDirection(targetman, 1, team ^ 1);

        defend_distance = goal_distance / 30 + 16;
        defend_distance += sprite[Player].realdist / 4;
        defend_distance = defend_distance * 100 / sprite[Player].Tackling;

        AngleToCoords(temp, defend_distance, 256);
        targetx = sprite[targetman].xpos + MoveX;
        targety = sprite[targetman].ypos - MoveY;

        if (FindDistance(sprite_xpos, sprite_ypos, targetx, targety) < sprite[Player].realdist) {
            RunToPoint(Player, targetx, targety, 0);
            CheckForTackle(Player, targetman);
            return;
        }

        temp = abs(sprite[Player].bdir - sprite[targetman].bdir);
        if (temp > 128) {
            temp = 256 - temp;
        }

        if (sprite[targetman].realdist < sprite[Player].realdist && temp < 64) {
            targetx = sprite[targetman].xpos;
            targety = sprite[targetman].ypos;

            if (targetx < CENTRELINE_X) {
                targetx += 20;
            } else {
                targetx -= 20;
            }
            if (possession == which_way) {
                targety += 24;
            } else {
                targety -= 24;
            }

            RunToPoint(Player, targetx, targety, 0);
            return;
        }

        RunToPoint(Player, predicted_xpos_close, predicted_ypos_close, 0);
        CheckForTackle(Player, targetman);
        return;
    }

    temp = abs(sprite[Player].bdir - sprite[targetman].bdir);
    if (temp > 128) {
        temp = 256 - temp;
    }

    if (sprite[targetman].realdist < sprite[Player].realdist && temp < 64) {
        targetx = sprite[targetman].xpos;
        targety = sprite[targetman].ypos;

        if (targetx < CENTRELINE_X) {
            targetx += 20;
        } else {
            targetx -= 20;
        }
        if (possession == which_way) {
            targety += 24;
        } else {
            targety -= 24;
        }

        RunToPoint(Player, targetx, targety, 0);
        return;
    }

    RunToPoint(Player, predicted_xpos_close, predicted_ypos_close, 0);
    CheckForTackle(Player, targetman);
}

/*
================
DribbleVelocity

A dribbling player pushes the ball ahead in the direction Dir: further with more pace, and shorter by a quarter of Dribbling
================
*/
void DribbleVelocity(short Dir, short Dribbling, short Player)
{
    short pace;

    pace = sprite[Player].Pace;
    pace /= 5;
    if (pace < 0) {
        pace = 0;
    }

    AngleToCoords(Dir, pace + 90 - Dribbling / 4, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 0x32000;
    sprite[Player].kicked = pace / 2 + 16;
    sprite[Player].Struck = 1;
    player_last_touch = Player;
    IngameSFX(4);
}

/*
================
PushVelocity

Lets a player push the ball a little way in the direction Dir; the larger Scale is, the further it goes
================
*/
void PushVelocity(short Dir, short Player, short Scale)
{
    AngleToCoords(Dir, Scale * 15, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 0x32000;
    sprite[Player].kicked = 16;
    sprite[Player].Struck = 1;
    player_last_touch = Player;
}

/*
================
SlideToPoint

Moves a player by one step in each direction towards a place, whatever he is doing
================
*/
void SlideToPoint(short Player, short TargetX, short TargetY)
{
    if (sprite[Player].xpos < TargetX) {
        sprite[Player].xpos_long += 0x10000;
    } else if (sprite[Player].xpos > TargetX) {
        sprite[Player].xpos_long -= 0x10000;
    }

    if (sprite[Player].ypos < TargetY) {
        sprite[Player].ypos_long += 0x10000;
    } else if (sprite[Player].ypos > TargetY) {
        sprite[Player].ypos_long -= 0x10000;
    }

    sprite[Player].xpos = sprite[Player].xpos_long / 0x10000;
    sprite[Player].ypos = sprite[Player].ypos_long / 0x10000;
}

/*
================
FindIdealDirection

The direction in which a player with the ball wants to go: to the middle of the other team's goal once he is past its last
defender or near its penalty area, straight ahead along the wing, or towards the corner for somebody who is told to cross early.
With Mode 1 it is always the goal. Whenever Mode isn't 2, goal_distance is worked out anew for the player.
================
*/
short FindIdealDirection(short Player, short Mode, short Team)
{
    short TargetX;
    short TargetY;
    short direction;
    short needy;
    short closest;

    needy = 0;

    closest = FindDistance(sprite[nearest_order[team ^ 1][0]].xpos, sprite[nearest_order[team ^ 1][0]].ypos,
            sprite[Player].xpos, sprite[Player].ypos) * sprite[Player].Dribble / 100;

    if (gamegoals[Team] < gamegoals[Team ^ 1]) {
        needy += gamegoals[Team ^ 1] - gamegoals[Team];
    }

    if (sprite[Player].ShootOnSight) {
        needy += 2;
    }

    if (sprite[Player].GoalsScored) {
        needy += sprite[Player].GoalsScored;
    }

    if (Team == which_way) {
        if (sprite[Player].ypos <= last_defender[Team ^ 1] && Mode == 0) {
            if ((needy == 0 || sprite[Player].EarlyCross == 0) &&
                    (sprite[Player].xpos < TOUCHLINE_LEFT + (sprite[Player].Dribble + sprite[Player].Spirit + 100) ||
                    sprite[Player].xpos > TOUCHLINE_RIGHT - (sprite[Player].Dribble + (GetStatMutate(Player, sprite[Player].Spirit / 2) + 100)))) {
                TargetX = sprite[Player].xpos;
                TargetY = GOALLINE_BOTTOM;
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else if (sprite[Player].EarlyCross) {
                TargetY = GOALLINE_BOTTOM;
                if (sprite[Player].xpos < CENTRELINE_X - YARD_SCALE * 15) {
                    TargetX = TOUCHLINE_LEFT + 50;
                }
                if (sprite[Player].xpos > CENTRELINE_X + YARD_SCALE * 15) {
                    TargetX = TOUCHLINE_RIGHT - 50;
                }
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else if (sprite[Player].ypos < PENALTY_AREA_BOTTOM - (sprite[Player].Shooting + sprite[Player].Intelligence + sprite[Player].Dribble)) {
                TargetX = sprite[Player].xpos;
                TargetY = GOALLINE_BOTTOM;
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else {
                TargetX = CENTRELINE_X;
                TargetY = GOALLINE_BOTTOM;
            }
        } else {
            TargetX = CENTRELINE_X;
            TargetY = GOALLINE_BOTTOM;
        }
    } else {
        if (sprite[Player].ypos >= last_defender[Team ^ 1] && Mode == 0) {
            if ((needy == 0 || sprite[Player].EarlyCross == 0) &&
                    (sprite[Player].xpos < TOUCHLINE_LEFT + (sprite[Player].Dribble + sprite[Player].Spirit + 100) ||
                    sprite[Player].xpos > TOUCHLINE_RIGHT - (sprite[Player].Dribble + (GetStatMutate(Player, sprite[Player].Spirit / 2) + 100)))) {
                TargetX = sprite[Player].xpos;
                TargetY = GOALLINE_TOP;
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else if (sprite[Player].EarlyCross) {
                TargetY = GOALLINE_TOP;
                if (sprite[Player].xpos < CENTRELINE_X - YARD_SCALE * 15) {
                    TargetX = TOUCHLINE_LEFT + 50;
                }
                if (sprite[Player].xpos > CENTRELINE_X + YARD_SCALE * 15) {
                    TargetX = TOUCHLINE_RIGHT - 50;
                }
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else if (sprite[Player].ypos > PENALTY_AREA_TOP + (sprite[Player].Shooting + sprite[Player].Intelligence + sprite[Player].Dribble)) {
                TargetX = sprite[Player].xpos;
                TargetY = GOALLINE_TOP;
                if (closest > YARD_SCALE * 10) {
                    TargetX = CENTRELINE_X;
                }
            } else {
                TargetX = CENTRELINE_X;
                TargetY = GOALLINE_TOP;
            }
        } else {
            TargetX = CENTRELINE_X;
            TargetY = GOALLINE_TOP;
        }
    }

    direction = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, TargetX, TargetY);

    if (Mode != 2) {
        FindGoalDistance(Player, Team);
    }

    return direction;
}

/*
================
FindGoalDistance

Leaves in goal_distance how far a player is from the goal that Team attacks
================
*/
void FindGoalDistance(short Player, short Team)
{
    short TargetX;
    short TargetY;

    TargetX = CENTRELINE_X;
    if (Team == which_way) {
        TargetY = GOALLINE_BOTTOM;
    } else {
        TargetY = GOALLINE_TOP;
    }

    goal_distance = FindDistance(sprite[Player].xpos, sprite[Player].ypos, TargetX, TargetY);
}

/*
================
SafeToStop

1 if no opponent is so near to the ball that he would get it from a player who stops; an opponent with composure is let nearer
================
*/
short SafeToStop(short Player)
{
    short to;
    short check;

    to = (Player / 16 ^ 1) * 16 + 16;

    for (check = (Player / 16 ^ 1) * 16; check < to; check++) {
        if (sprite[check].disabled == 0) {
            if (sprite[check].realdist < 300 - GetStatMutate(check, sprite[check].Composure)) {
                return 0;
            }
        }
    }

    return 1;
}

/*
================
NearestOrdering

Works for one of the two teams (team_toggle): measures how far each of its players is from the ball, brings nearest_order a step nearer to
the order of these distances, and decides who is the one that goes for the ball (controlled_player). That is the first of
the nearest three who isn't busy; when he is on the way to the ball, a second one who comes from another side goes, too.
================
*/
void NearestOrdering(void)
{
    short temp;
    short temp2;
    short temp3;
    short tempx;
    short tempy;
    short count;
    short direction;
    short dir;
    short depth;
    short found;

    tempx = CENTRELINE_X;
    if (possession == which_way) {
        tempy = GOALLINE_BOTTOM;
    } else {
        tempy = GOALLINE_TOP;
    }

    direction = FindDirection256(sprite[35].xpos, sprite[35].ypos, tempx, tempy);

    for (count = 0; count < 16; count++) {
        temp = nearest_order[team_toggle][count];

        if (temp > 31) {
            // the place is empty: a player of the team who has none gets it
            if (team_toggle) {
                for (temp2 = 16; temp2 < 32; temp2++) {
                    found = 0;
                    for (temp3 = 0; temp3 < 16; temp3++) {
                        if (nearest_order[team_toggle][temp3] == temp2) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        nearest_order[team_toggle][count] = temp2;
                    }
                }
            } else {
                for (temp2 = 0; temp2 < 16; temp2++) {
                    found = 0;
                    for (temp3 = 0; temp3 < 16; temp3++) {
                        if (nearest_order[team_toggle][temp3] == temp2) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        nearest_order[team_toggle][count] = temp2;
                    }
                }
            }
            temp = nearest_order[team_toggle][count];
        }

        sprite[temp].realdist = FindDistance(sprite[temp].xpos, sprite[temp].ypos, sprite[35].xpos, sprite[35].ypos);
        sprite[temp].bdist = sprite[temp].realdist;

        if (sprite[temp].disabled) {
            sprite[temp].bdist = 30000;
        } else {
            sprite[temp].bdist = FindDistance(sprite[temp].xpos, sprite[temp].ypos, predicted_xpos_close, predicted_ypos_close);

            if (PlayerActive(temp) == 0) {
                sprite[temp].bdist += 1000;
            }

            if (possession != team_toggle) {
                dir = (sprite[temp].bdir + 128) & 0xFF;
                dir = abs(dir - direction);
                if (dir > 128) {
                    dir = 256 - dir;
                }

                dir *= ball_speed;
                dir += 150;
                sprite[temp].bdist = sprite[temp].bdist * dir / 150;
            }
        }
    }

    for (depth = 0; depth < 1; depth++) {
        for (count = 0; count < 15; count++) {
            if (sprite[nearest_order[team_toggle][count + 1]].bdist < sprite[nearest_order[team_toggle][count]].bdist &&
                    nearest_order[team_toggle][count + 1] != team_toggle * 16) {
                temp = nearest_order[team_toggle][count];
                temp2 = nearest_order[team_toggle][count + 1];

                if (temp < 32 && temp2 < 32) {
                    nearest_order[team_toggle][count] = temp2;
                    nearest_order[team_toggle][count + 1] = temp;
                }
            }
        }
    }

    found = 0;
    if (gamegoals[team_toggle] - gamegoals[team_toggle ^ 1] == 1) {
        found = 1;
    }

    ControlCheck(team_toggle);

    if ((sprite[controlled_player[team_toggle]].realdist > 128 && sprite[controlled_player[team_toggle]].action != ACTION_PLAYER_RECEIVING) ||
            (PlayerActive(controlled_player[team_toggle]) == 0 && sprite[controlled_player[team_toggle]].poss == 0)) {
        if (PlayerActive(nearest_order[team_toggle][0])) {
            if (controlled_player[team_toggle] != nearest_order[team_toggle][0] || possession == team_toggle) {
                ClrRunIntelligence(team_toggle, nearest_order[team_toggle][0]);
            }
            controlled_player[team_toggle] = nearest_order[team_toggle][0];

            if (sprite[nearest_order[team_toggle][1]].action != ACTION_PLAYER_RUNNING_TO_BALL && possession != team_toggle && found) {
                temp = sprite[nearest_order[team_toggle][0]].bdir;
                temp2 = sprite[nearest_order[team_toggle][1]].bdir;
                if (temp > temp2) {
                    temp = temp - temp2;
                } else {
                    temp = temp2 - temp;
                }
                if (temp > 128) {
                    temp = 256 - temp;
                }

                if (temp > 64) {
                    NewAction(nearest_order[team_toggle][1], ACTION_PLAYER_RUNNING_TO_BALL);
                }
            }
        } else if (PlayerActive(nearest_order[team_toggle][1])) {
            if (controlled_player[team_toggle] != nearest_order[team_toggle][1] || (possession == team_toggle && found)) {
                ClrRunIntelligence(team_toggle, nearest_order[team_toggle][1]);
            }
            controlled_player[team_toggle] = nearest_order[team_toggle][1];

            if (sprite[nearest_order[team_toggle][2]].action != ACTION_PLAYER_RUNNING_TO_BALL && possession != team_toggle) {
                temp = sprite[nearest_order[team_toggle][1]].bdir;
                temp2 = sprite[nearest_order[team_toggle][2]].bdir;
                if (temp > temp2) {
                    temp = temp - temp2;
                } else {
                    temp = temp2 - temp;
                }
                if (temp > 128) {
                    temp = 256 - temp;
                }

                if (temp > 64) {
                    NewAction(nearest_order[team_toggle][2], ACTION_PLAYER_RUNNING_TO_BALL);
                }
            }
        } else if (PlayerActive(nearest_order[team_toggle][2])) {
            if ((controlled_player[team_toggle] != nearest_order[team_toggle][2] || possession == team_toggle) && found) {
                ClrRunIntelligence(team_toggle, nearest_order[team_toggle][2]);
            }
            controlled_player[team_toggle] = nearest_order[team_toggle][2];

            if (sprite[nearest_order[team_toggle][3]].action != ACTION_PLAYER_RUNNING_TO_BALL && possession != team_toggle) {
                temp = sprite[nearest_order[team_toggle][2]].bdir;
                temp2 = sprite[nearest_order[team_toggle][3]].bdir;
                if (temp > temp2) {
                    temp = temp - temp2;
                } else {
                    temp = temp2 - temp;
                }
                if (temp > 128) {
                    temp = 256 - temp;
                }

                if (temp > 64) {
                    NewAction(nearest_order[team_toggle][3], ACTION_PLAYER_RUNNING_TO_BALL);
                }
            }
        }

        sprite[controlled_player[team_toggle]].Involvement++;
    } else if (game_status == STATUS_GAME_IN_PROGRESS && sprite[controlled_player[team_toggle]].action < ACTION_PLAYER_RUNNING_TO_BALL) {
        NewAction(controlled_player[team_toggle], ACTION_PLAYER_RUNNING_TO_BALL);
    }
}

/*
================
CollisionDetection

The opponent into whom Player would run if he went 7 steps further on, as his number and one, or 0. Opponents who are busy with
something else don't count. Now and then the player doesn't look.
================
*/
short CollisionDetection(short Player)
{
    short check;
    short targetx;
    short targety;

    targetx = sprite_xpos;
    targety = sprite_ypos;

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        AngleToCoords(sprite[Player].dir, 7, 256);
        targetx += MoveX;
        targety -= MoveY;

        if (rand() % 25 == 0) {
            return 0;
        }

        for (check = (Player / 16 ^ 1) * 16; check < (Player / 16 ^ 1) * 16 + 16; check++) {
            if (sprite[check].disabled == 0) {
                if (check != Player) {
                    if (PlayerActive(check)) {
                        if (abs(targetx - sprite[check].xpos) < 8) {
                            if (abs(targety - sprite[check].ypos) < 8) {
                                return check + 1;
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}

/*
================
CheckForCross

Looks for a team mate to whom a player at the side of the pitch, near the goal line of the opponents, can cross the ball. Returns his
number, -2 for the feed area that the tactics give the player, or -3 if a cross isn't possible.
================
*/
short CheckForCross(short Player)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;
    short zone_height;

    ideal_direction = FindIdealDirection(Player, 1, team);
    range = sprite[Player].Vision * 8 + 800;

    best = 256;
    feeder = -1;
    zone_height = 480;

    FeedAreaX = 0;
    FeedAreaY = 0;

    zone_height -= sprite[Player].Intelligence * 2;
    if (sprite[Player].EarlyCross == 1) {
        zone_height /= 2;
    } else if (sprite[Player].EarlyCross == 2) {
        zone_height = 480;
    }

    if (zone_height < YARD_SCALE * 20) {
        zone_height = YARD_SCALE * 20;
    }

    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    } else if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
    }

    angle = abs(sprite[Player].dir - ideal_direction);
    if (angle > 128) {
        angle = 256 - angle;
    }
    if (angle > 76) {
        return -3;
    }

    found = -3;

    if (sprite_xpos < TOUCHLINE_RIGHT - 352 && sprite_xpos > TOUCHLINE_LEFT + 352) {
        return -3;
    }
    if (sprite_ypos < GOALLINE_BOTTOM - zone_height && sprite_ypos > GOALLINE_TOP + zone_height) {
        return -3;
    }

    if (sprite_ypos < CENTRELINE_Y) {
        if (which_way == team) {
            return -3;
        }
    } else {
        if (which_way != team) {
            return -3;
        }
    }

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        viability = abs(sprite_xpos - FeedAreaX);
        viability += abs(sprite_ypos - FeedAreaY);

        if (viability > YARD_SCALE * 24 && viability < YARD_SCALE * 60) {
            angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
            if (angle > 128) {
                angle = 256 - angle;
            }

            if (angle < 42) {
                best = 0;
                found = -2;
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 300) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_RECEIVING) {
            continue;
        }

        if (sprite[Player].EarlyCross == 1) {
            if (which_way != team) {
                viability = sprite[temp].ypos - GOALLINE_TOP;
            } else {
                viability = GOALLINE_BOTTOM - sprite[temp].ypos;
            }
            if (viability > YARD_SCALE * 18 + (100 - sprite[Player].Passing)) {
                continue;
            }
        }

        viability = (sprite[temp].bdir + 128) & 0xFF;
        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (angle < 42) {
            if (temp == feeder) {
                found = temp;
                best = 0;
            } else if (angle < best) {
                best = angle;
                found = temp;
            }
        }
    }

    sprite[Player].CrossingOpportunities++;
    sprite[Player].UsefulCrosses++;
    return found;
}

/*
================
CheckForAttackingPass

The team mate to whom a player can pass best on the way to the goal, among those who stand free near the last defender: the one with
the smallest turn, somebody whom the tactics name (Feed) before all others. A team mate behind him gets the ball by a back
heel. -2 is the place FeedAreaX, FeedAreaY that the tactics ask for, -3 nobody.
================
*/
short CheckForAttackingPass(short Player)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;
    short backheel;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    FeedAreaX = 0;
    FeedAreaY = 0;

    range = sprite[Player].Vision * 8 + 600;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];
        backheel = 0;

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 120) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_RUNNING_TO_BALL) {
            continue;
        }

        viability = CheckAttackingPass(Player, temp);
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[temp].realdist < 192 && angle > 112) {
            backheel++;
        }

        if (angle > 80 && backheel == 0) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 2;
        }

        if (angle - 32 > sprite[Player].Passing && backheel == 0) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}

/*
================
CheckForPass

The team mate to whom a player can pass best, seen from where he looks. With Mode 1 it is about twice as far away as otherwise,
and the direction counts less. See CheckForAttackingPass for Feed, back heels and the numbers -2 and -3.
================
*/
short CheckForPass(short Player, short Mode)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;
    short backheel;

    ideal_direction = sprite[Player].dir;
    range = sprite[Player].Vision * 8 + 150;

    best = 256;
    feeder = -1;

    if (Mode != 1) {
        range /= 2;
    }

    FeedAreaX = 0;
    FeedAreaY = 0;

    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];
        backheel = 0;

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (Mode == 1) {
            if (sprite[temp].realdist < 90) {
                continue;
            }
        } else {
            if (sprite[temp].realdist < 120) {
                continue;
            }
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_RUNNING_TO_BALL) {
            continue;
        }

        viability = CheckPassClear(Player, temp);
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[temp].realdist < 192 && angle > 112) {
            backheel++;
        }

        if (angle > 80 && backheel == 0) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 4;
        }

        if (angle - 32 > sprite[Player].Passing && backheel == 0) {
            continue;
        }

        if (Mode == 1) {
            if (temp == feeder) {
                found = temp;
                best = 0;
            } else if (angle < best) {
                best = angle;
                found = temp;
            }
        } else {
            if (angle >= 72 - sprite[Player].Greed / 4 && backheel == 0) {
                continue;
            }

            if (temp == feeder) {
                found = temp;
                best = 0;
            } else if (angle < best) {
                best = angle;
                found = temp;
            }
        }
    }

    return found;
}

/*
================
CheckForHeader

The team mate to whom a player can head the ball best: the one with the smallest turn, not far away. -3 if there is none.
================
*/
short CheckForHeader(short Player)
{
    short ideal_direction;
    short range;
    short found;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    range = sprite[Player].Heading * 2 + 150;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 90) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_RUNNING_TO_BALL) {
            continue;
        }

        angle = abs(FindDirection256(sprite_xpos, sprite_ypos, sprite[temp].xpos, sprite[temp].ypos) - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (angle - 32 > sprite[Player].Agility) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}

/*
================
CheckForForwardPass

CheckForAttackingPass for team mates who are nearer and only have to stand free; the turn must be small. Mode isn't used.
================
*/
short CheckForForwardPass(short Player, short Mode)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;
    short backheel;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    FeedAreaX = 0;
    FeedAreaY = 0;

    range = sprite[Player].Vision * 8 + 150;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];
        backheel = 0;

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 120) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_RUNNING_TO_BALL) {
            continue;
        }

        viability = CheckPassClear(Player, temp);
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[temp].realdist < 192 && angle > 112) {
            backheel++;
        }

        if (angle > 80 && backheel == 0) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 2;
        }

        if (angle - 32 > sprite[Player].Passing && backheel == 0) {
            continue;
        }

        if (angle > 31 && backheel == 0) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}

/*
================
CheckForSpacePass

The team mate for whom a player can best play the ball into the space in front of him, see CheckForAttackingPass. With Mode 1 nobody
looks whether the way is free.
================
*/
short CheckForSpacePass(short Player, short Mode)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    FeedAreaX = 0;
    FeedAreaY = 0;

    range = sprite[Player].Vision * 8 + 400;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 240) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_DOUBLE_DRIBBLE) {
            continue;
        }

        if (Mode == 1) {
            viability = 0;
        } else {
            viability = CheckSpacePassClear(Player, temp);
        }
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        if (angle > 80) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 2;
        }

        if (angle - 32 > sprite[Player].Passing) {
            continue;
        }

        if (angle >= 72 - sprite[Player].Greed / 4) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}

/*
================
CheckForHighSpacePass

CheckForSpacePass with a high ball, for team mates who are further away
================
*/
short CheckForHighSpacePass(short Player)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    FeedAreaX = 0;
    FeedAreaY = 0;

    range = sprite[Player].Vision * 8 + 600;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 600) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_DOUBLE_DRIBBLE) {
            continue;
        }

        viability = CheckHighSpacePassClear(Player, temp);
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        if (angle > 80) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 2;
        }

        if (angle - 32 > sprite[Player].Passing) {
            continue;
        }

        if (angle >= 64 - sprite[Player].Greed / 4) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}

/*
================
CheckForHighPass

The team mate to whom a player can best play a high ball, see CheckForAttackingPass
================
*/
short CheckForHighPass(short Player)
{
    short ideal_direction;
    short range;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short feeder;

    ideal_direction = FindIdealDirection(Player, 1, team);

    best = 256;
    feeder = -1;

    FeedAreaX = 0;
    FeedAreaY = 0;

    range = sprite[Player].Vision * 8 + 500;
    if (sprite[Player].Feed > 0) {
        feeder = position_swap_table[team][sprite[Player].Feed];
    }

    found = -3;

    if (sprite[Player].FeedAreaY >= 0) {
        FindFeedArea(Player, team);
        temp = FindNearestToPoint(FeedAreaX, FeedAreaY, Player);
        if (FindDistance(FeedAreaX, FeedAreaY, sprite[temp].xpos, sprite[temp].ypos) < YARD_SCALE * 20) {
            viability = abs(sprite_xpos - FeedAreaX);
            viability += abs(sprite_ypos - FeedAreaY);

            if (viability > YARD_SCALE * 30 && viability < YARD_SCALE * 60) {
                angle = abs(FindDirection256(sprite_xpos, sprite_ypos, FeedAreaX, FeedAreaY) - ideal_direction);
                if (angle > 128) {
                    angle = 256 - angle;
                }

                if (angle < 42) {
                    best = 0;
                    found = -2;
                }
            }
        }
    }

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        if (sprite[temp].realdist > range) {
            continue;
        }
        if (sprite[temp].realdist < 500) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }
        if (sprite[temp].action > ACTION_PLAYER_DOUBLE_DRIBBLE) {
            continue;
        }

        viability = CheckHighPassClear(Player, temp);
        if (viability == -1) {
            continue;
        }

        angle = abs(viability - sprite[Player].dir);
        if (angle > 128) {
            angle = 256 - angle;
        }
        if (angle > 80) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (sprite[Player].EarlyCross == 1 && goal_distance < 1000) {
            angle *= 2;
        }
        if (sprite[Player].ShootOnSight == 2) {
            angle /= 2;
        }

        if (angle - 32 > sprite[Player].Passing) {
            continue;
        }

        if (angle >= 64 - sprite[Player].Greed / 4) {
            continue;
        }

        if (temp == feeder) {
            found = temp;
            best = 0;
        } else if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    if (angle > 80) {
        return -3;
    }

    return found;
}

/*
================
CheckAttackingPass

The direction from the player who is being worked on to a team mate, if that one stands near the last defender and not too near to
the goal, otherwise -1. A player with composure notices more often that the team mate is offside.
================
*/
short CheckAttackingPass(short Player, short Mate)
{
    short angle;

    angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[Mate].xpos, sprite[Mate].ypos);

    if (rand() % 50 < sprite[Player].Composure && sprite[Mate].offside) {
        return -1;
    }

    if (team == which_way) {
        if (GOALLINE_BOTTOM - sprite[Mate].ypos > YARD_SCALE * 30) {
            if (abs(last_defender[team ^ 1] - sprite[Mate].ypos) < YARD_SCALE * 10) {
                return angle;
            } else {
                return -1;
            }
        }
    } else {
        if (sprite[Mate].ypos - GOALLINE_TOP > YARD_SCALE * 30) {
            if (abs(last_defender[team ^ 1] - sprite[Mate].ypos) < YARD_SCALE * 10) {
                return angle;
            } else {
                return -1;
            }
        }
    }

    return -1;
}

/*
================
CheckPassClear

The direction for a pass along the ground from Player to Mate, or -1 if an opponent who could be there in time stands too near
to its way, or if Mate is offside and Player notices it. The nearer an opponent is, the wider the way must be.
================
*/
short CheckPassClear(short Player, short Mate)
{
    short angle;
    short nme;
    short temp;
    short angle_to_them;
    short thin;
    short target_distance;

    angle = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, sprite[Mate].xpos, sprite[Mate].ypos);
    target_distance = sprite[Mate].realdist;

    if (rand() % 50 < GetStatMutate(Player, sprite[Player].Intelligence) &&
            (sprite[Mate].offside || (last_defender[team ^ 1] < sprite[Mate].ypos && team == which_way) ||
            (last_defender[team ^ 1] > sprite[Mate].ypos && team != which_way))) {
        return -1;
    }

    angle_to_them = abs(sprite[Mate].bdir - sprite[Mate].dir);
    if (angle_to_them > 128) {
        angle_to_them = 256 - angle_to_them;
    }
    target_distance += angle_to_them * 2;

    for (nme = 0; nme < 11; nme++) {
        temp = nearest_order[team ^ 1][nme];

        angle_to_them = abs(sprite[temp].bdir - sprite[temp].dir);
        if (angle_to_them > 128) {
            angle_to_them = 256 - angle_to_them;
        }

        if (target_distance < sprite[temp].realdist - 128 + angle_to_them * 2) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }

        angle_to_them = (sprite[temp].bdir + 128) & 0xFF;

        thin = sprite[temp].realdist / 10;
        thin = 24 - thin;
        if (thin < 0) {
            thin = 0;
        }

        if (abs(angle - angle_to_them) > 240 - thin || abs(angle - angle_to_them) < thin + 16) {
            return -1;
        }
    }

    return angle;
}

/*
================
CheckSpacePassClear

CheckPassClear for a pass into the space in front of Mate, 140 further on in the direction in which he wants to go
================
*/
short CheckSpacePassClear(short Player, short Mate)
{
    short angle;
    short nme;
    short temp;    // our name: the other three call it so
    short angle_to_them;    // our name
    short thin;
    short target_distance;

    target_distance = sprite[Mate].realdist;

    if (rand() % 50 < GetStatMutate(Player, sprite[Player].Composure) && sprite[Mate].offside) {
        return -1;
    }

    angle = FindIdealDirection(Mate, 2, team);
    AngleToCoords(angle, 140, 256);
    angle = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, sprite[Mate].xpos + MoveX, sprite[Mate].ypos - MoveY);
    target_distance += 280;

    for (nme = 0; nme < 11; nme++) {
        temp = nearest_order[team ^ 1][nme];

        if (sprite[temp].realdist > target_distance) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }

        angle_to_them = (sprite[temp].bdir + 128) & 0xFF;

        thin = sprite[temp].realdist / 10;
        thin = 32 - thin;
        if (thin < 0) {
            thin = 0;
        }

        if (abs(angle - angle_to_them) > 240 - thin || abs(angle - angle_to_them) < thin + 16) {
            return -1;
        }
    }

    return angle;
}

/*
================
CheckHighSpacePassClear

CheckSpacePassClear for a high ball. Only opponents much nearer or much further away than its target count.
================
*/
short CheckHighSpacePassClear(short Player, short Mate)
{
    short angle;
    short nme;
    short temp;
    short angle_to_them;
    short thin;
    short target_distance;

    target_distance = sprite[Mate].realdist;

    if (rand() % 50 < GetStatMutate(Player, sprite[Player].Composure) && sprite[Mate].offside) {
        return -1;
    }

    angle = FindIdealDirection(Mate, 2, team);
    AngleToCoords(angle, 140, 256);
    angle = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, sprite[Mate].xpos + MoveX, sprite[Mate].ypos - MoveY);
    target_distance += 280;

    for (nme = 0; nme < 11; nme++) {
        temp = nearest_order[team ^ 1][nme];

        // nothing reads this; CheckHighPassClear adds it to the distance below
        angle_to_them = abs(sprite[temp].bdir - sprite[temp].dir);
        if (angle_to_them > 128) {
            angle_to_them = 256 - angle_to_them;
        }

        if (abs(target_distance - sprite[temp].realdist) < 200) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }

        angle_to_them = (sprite[temp].bdir + 128) & 0xFF;

        thin = sprite[temp].realdist / 10;
        thin = 32 - thin;
        if (thin < 0) {
            thin = 0;
        }

        if (abs(angle - angle_to_them) > 240 - thin || abs(angle - angle_to_them) < thin + 16) {
            return -1;
        }
    }

    return angle;
}

/*
================
CheckHighPassClear

CheckPassClear for a high ball. Only opponents much nearer or much further away than Mate count.
================
*/
short CheckHighPassClear(short Player, short Mate)
{
    short angle;
    short nme;
    short temp;
    short angle_to_them;
    short thin;
    short target_distance;

    angle = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, sprite[Mate].xpos, sprite[Mate].ypos);
    target_distance = sprite[Mate].realdist;

    if (rand() % 50 < GetStatMutate(Player, sprite[Player].Composure) && sprite[Mate].offside) {
        return -1;
    }

    FindIdealDirection(Mate, 2, team);

    angle_to_them = abs(sprite[Mate].bdir - sprite[Mate].dir);
    if (angle_to_them > 128) {
        angle_to_them = 256 - angle_to_them;
    }
    target_distance += angle_to_them * 2;

    for (nme = 0; nme < 11; nme++) {
        temp = nearest_order[team ^ 1][nme];

        angle_to_them = abs(sprite[temp].bdir - sprite[temp].dir);
        if (angle_to_them > 128) {
            angle_to_them = 256 - angle_to_them;
        }

        if (abs(target_distance - (sprite[temp].realdist + angle_to_them * 2)) < 200) {
            continue;
        }
        if (sprite[temp].disabled) {
            continue;
        }

        angle_to_them = (sprite[temp].bdir + 128) & 0xFF;

        thin = sprite[temp].realdist / 10;
        thin = 32 - thin;
        if (thin < 0) {
            thin = 0;
        }

        if (abs(angle - angle_to_them) > 240 - thin || abs(angle - angle_to_them) < thin + 16) {
            return -1;
        }
    }

    return angle;
}

/*
================
SetUpCross

Lets a player cross the ball to the team mate Pass, who stands at Passx, Passy: -1 is a shot-like ball in front of the goal, -2 the
place FeedAreaX, FeedAreaY. With a direction in Dir he does it only with a foot that he can use, and 1 comes back if he
can't. The other foot sends the team mate to a place that is up to 100 off.
================
*/
short SetUpCross(short Player, short Pass, short Passx, short Passy, short Dir)
{
    short direction;
    short ahead;
    short space;
    short okay;
    short bad;

    bad = 0;
    pass_to = Pass;
    okay = 0;

    if (Pass == -1) {
        ShootToPoint(Player, 3);
        Passy = shot_desty;
        Passx = shot_destx;

        ahead = rand() % 140;
        if (Passy < CENTRELINE_Y) {
            if (Passy + ahead < GOALLINE_TOP) {
                ahead = 0;
            }
            Passy += ahead;
            space = sprite_ypos - GOALLINE_TOP;
        } else {
            if (Passy - ahead > GOALLINE_BOTTOM) {
                ahead = 0;
            }
            Passy -= ahead;
            space = GOALLINE_BOTTOM - sprite_ypos;
        }

        pass_destx = Passx;
        pass_desty = Passy;
    } else if (Pass == -2) {
        // BUG: nothing sets space here
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    } else {
        if (Passy < CENTRELINE_Y) {
            space = sprite_ypos - GOALLINE_TOP;
        } else {
            space = GOALLINE_BOTTOM - sprite_ypos;
        }

        pass_destx = Passx;
        pass_desty = Passy;
        okay = 1;
    }

    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    if (sprite[Player].inertia > 1) {
        if (StayOn(Player, 92)) {
            space = 0;
        }
    }
    if (sprite[Player].inertia) {
        if (StayOn(Player, 87)) {
            space = 0;
        }
    } else {
        if (StayOn(Player, 25)) {
            space = 0;
        }
    }

    // BUG: an `else` is missing behind this: the next test begins the cross anew, and Info is never 2
    if (sprite[Player].inertia > 1 && space > 140) {
        if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
            if (sprite[Player].LeftLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_LEFT);
            } else {
                return 1;
            }
            if (sprite[Player].LeftLogic == 0) {
                bad++;
            }
        } else {
            if (sprite[Player].RightLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_RIGHT);
            } else {
                return 1;
            }
            if (sprite[Player].RightLogic == 0) {
                bad++;
            }
        }
        sprite[Player].Info = 2;
    }

    if (sprite[Player].inertia && space > 90) {
        if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
            if (sprite[Player].LeftLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_LEFT);
            } else {
                return 1;
            }
            if (sprite[Player].LeftLogic == 0) {
                bad++;
            }
        } else {
            if (sprite[Player].RightLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_RIGHT);
            } else {
                return 1;
            }
            if (sprite[Player].RightLogic == 0) {
                bad++;
            }
        }
        sprite[Player].Info = 1;
    } else {
        if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
            if (sprite[Player].LeftLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_LEFT);
            } else {
                return 1;
            }
            if (sprite[Player].LeftLogic == 0) {
                bad++;
            }
        } else {
            if (sprite[Player].RightLogic || Dir < 0) {
                NewAction(Player, ACTION_PLAYER_CROSSED_RIGHT);
            } else {
                return 1;
            }
            if (sprite[Player].RightLogic == 0) {
                bad++;
            }
        }
        sprite[Player].Info = 0;
    }

    if (bad) {
        Passy += rand() % 200 - 100;
    }

    if (okay) {
        sprite[Pass].ActionX = Passx;
        sprite[Pass].ActionY = Passy;
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
    }

    return 0;
}

/*
================
SetUpPass

Lets a player pass the ball along the ground to the team mate Pass, who stands at Passx, Passy, or with -2 to the place FeedAreaX,
FeedAreaY. The motion depends on how fast he runs and how far he has to turn; to somebody near behind him it is a back heel.
================
*/
void SetUpPass(short Player, short Pass, short Passx, short Passy)
{
    short direction;
    short pass_distance;
    short angle;

    pass_to = Pass;

    if (Pass == -2) {
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    } else {
        pass_destx = Passx;
        pass_desty = Passy;
        sprite[Pass].ActionX = Passx;
        sprite[Pass].ActionY = Passy;
    }

    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    pass_distance = FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    angle = abs(direction - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (sprite[Player].inertia == 0) {
        if (angle > 112 && angle < 144 && pass_distance < 192) {
            NewAction(Player, ACTION_PLAYER_BACKHEELED);
        } else if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_PASSED);
        }
    } else if (sprite[Player].inertia == 1) {
        if (abs(direction - sprite[Player].dir) > 112 && abs(direction - sprite[Player].dir) < 144 && pass_distance < 192) {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_BACKHEEL);
        } else if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        }
    } else {
        if (abs(direction - sprite[Player].dir) > 112 && abs(direction - sprite[Player].dir) < 144 && pass_distance < 192) {
            NewAction(Player, ACTION_PLAYER_RUN_BACKHEEL);
        } else if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_PASS);
        }
    }

    sprite[Player].Info = 0;
}

/*
================
SetUpAttackSpacePass

Lets a player pass the ball into the space in front of the team mate Pass, who runs there: 280 ahead of him, or 140 when he is
within 45 yards of the goal. With -2 it goes to the place FeedAreaX, FeedAreaY.
================
*/
void SetUpAttackSpacePass(short Player, short Pass)
{
    short direction;
    short angle;
    short ideal;
    short dist;

    dist = 280;
    pass_to = Pass;

    if (Pass == -2) {
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    } else {
        ideal = FindIdealDirection(Pass, 2, team);

        if (team == which_way) {
            if (GOALLINE_BOTTOM - sprite[Pass].ypos < YARD_SCALE * 45) {
                dist = 140;
            }
        } else {
            if (sprite[Pass].ypos - GOALLINE_TOP < YARD_SCALE * 45) {
                dist = 140;
            }
        }

        AngleToCoords(ideal, dist, 256);
        pass_destx = sprite[Pass].xpos + MoveX;
        pass_desty = sprite[Pass].ypos - MoveY;
        sprite[Pass].ActionX = pass_destx;
        sprite[Pass].ActionY = pass_desty;
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
    }

    FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    angle = abs(direction - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (sprite[Player].inertia == 0) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_PASSED);
        }
    } else if (sprite[Player].inertia == 1) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        }
    } else {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_PASS);
        }
    }

    sprite[Player].Info = 3;
}

/*
================
SetUpSpacePass

Lets a player pass the ball into the space 140 in front of the team mate Pass, who runs there. With a negative Pass it goes to the
place FeedAreaX, FeedAreaY.
================
*/
void SetUpSpacePass(short Player, short Pass)
{
    short direction;
    short angle;

    pass_to = Pass;

    if (Pass >= 0) {
        direction = FindIdealDirection(Pass, 2, team);
        AngleToCoords(direction, 140, 256);
        pass_destx = sprite[Pass].xpos + MoveX;
        pass_desty = sprite[Pass].ypos - MoveY;
        sprite[Pass].ActionX = pass_destx;
        sprite[Pass].ActionY = pass_desty;
        FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
    } else {
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    }

    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    angle = abs(direction - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (sprite[Player].inertia == 0) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_PASSED);
        }
    } else if (sprite[Player].inertia == 1) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        }
    } else {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_PASS);
        }
    }

    sprite[Player].Info = 1;
}

/*
================
SetUpHighPass

SetUpPass with a high ball and without back heels; the team mate's place is looked up here
================
*/
void SetUpHighPass(short Player, short Pass)
{
    short angle;
    short direction;

    pass_to = Pass;

    if (Pass == -2) {
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    } else {
        pass_destx = sprite[Pass].xpos;
        pass_desty = sprite[Pass].ypos;
        sprite[Pass].ActionX = pass_destx;
        sprite[Pass].ActionY = pass_desty;
    }

    FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    angle = abs(direction - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (sprite[Player].inertia == 0) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_PASSED);
        }
    } else if (sprite[Player].inertia == 1) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        }
    } else {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_PASS);
        }
    }

    sprite[Player].Info = 2;
}

/*
================
SetUpHighSpacePass

SetUpSpacePass with a high ball
================
*/
void SetUpHighSpacePass(short Player, short Pass)
{
    short direction;
    short angle;

    pass_to = Pass;

    if (Pass >= 0) {
        direction = FindIdealDirection(Pass, 2, team);
        AngleToCoords(direction, 140, 256);
        pass_destx = sprite[Pass].xpos + MoveX;
        pass_desty = sprite[Pass].ypos - MoveY;
        sprite[Pass].ActionX = pass_destx;
        sprite[Pass].ActionY = pass_desty;
        FindDistance(sprite_xpos, sprite_ypos, pass_destx, pass_desty);
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
    } else {
        pass_destx = FeedAreaX;
        pass_desty = FeedAreaY;
    }

    direction = FindDirection256(sprite_xpos, sprite_ypos, pass_destx, pass_desty);

    angle = abs(direction - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (sprite[Player].inertia == 0) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_PASSED);
        }
    } else if (sprite[Player].inertia == 1) {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        }
    } else {
        if (angle > 63 && angle < 129) {
            if ((sprite[Player].dir < direction && direction - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > direction && sprite[Player].dir - direction > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_PASS_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_PASS);
        }
    }

    sprite[Player].Info = 2;
}

/*
================
FindShotTarget

Chooses the place on the goal line at which a player shoots, for shot_destx and shot_desty: the side that the goalkeeper leaves
open, less exactly for a player who shoots badly. With Mode 2, a penalty, PenSkills counts, too. Returns how far the goalkeeper is.
================
*/
short FindShotTarget(short Player, short Mode)
{
    short TargetY;
    short angletoleft;    // our name
    short angletoright;
    short angletokeeper;
    short aimangleleft;
    short aimangleright;
    short keeper_distance;

    keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[position_swap_table[team ^ 1][0]].xpos,
            sprite[position_swap_table[team ^ 1][0]].ypos);

    if (team == which_way) {
        TargetY = GOALLINE_BOTTOM + 10;
    } else {
        TargetY = GOALLINE_TOP - 10;
    }

    angletoleft = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT + 5, TargetY);
    angletoright = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT - 5, TargetY);
    angletokeeper = FindDirection256(sprite_xpos, sprite_ypos, sprite[position_swap_table[team ^ 1][0]].xpos,
            sprite[position_swap_table[team ^ 1][0]].ypos);

    aimangleleft = abs(angletokeeper - angletoleft);
    if (aimangleleft > 128) {
        aimangleleft = 256 - aimangleleft;
    }

    aimangleright = abs(angletokeeper - angletoright);
    if (aimangleright > 128) {
        aimangleright = 256 - aimangleright;
    }

    if (sprite_xpos < CENTRELINE_X) {
        aimangleleft /= 2;
    } else {
        aimangleright /= 2;
    }

    if (Mode == 2) {
        if (rand() % 100 < GetStatMutate(Player, sprite[Player].Composure)) {
            if (aimangleright < aimangleleft) {
                shot_destx = GOALPOST_LEFT - (10 - sprite[Player].Shooting / 12);
                shot_destx += rand() % ((120 - PenSkills[team]) / 2 + 1);
            } else {
                shot_destx = GOALPOST_RIGHT + (10 - sprite[Player].Shooting / 12);
                shot_destx -= rand() % ((120 - PenSkills[team]) / 2 + 1);
            }
        } else {
            shot_destx = CENTRELINE_X;
            if (rand() % 2 == 0) {
                shot_destx -= rand() % 100;
            } else {
                shot_destx += rand() % 100;
            }
        }
    } else if (zball < 30 && goal_distance <= YARD_SCALE * 8) {
        if (rand() % 250 < sprite[Player].Intelligence + sprite[Player].Shooting) {
            if (aimangleright < aimangleleft) {
                shot_destx = CENTRELINE_X;
                shot_destx -= rand() % (101 - sprite[Player].Shooting);
            } else {
                shot_destx = CENTRELINE_X;
                shot_destx += rand() % (101 - sprite[Player].Shooting);
            }
        } else {
            shot_destx = CENTRELINE_X;
            shot_destx -= rand() % 100;
            shot_destx += rand() % 100;
        }
    } else {
        if (rand() % 250 < sprite[Player].Intelligence + sprite[Player].Shooting) {
            if (aimangleright < aimangleleft) {
                shot_destx = GOALPOST_LEFT - 20;
                shot_destx += rand() % (101 - sprite[Player].Shooting);
            } else {
                shot_destx = GOALPOST_RIGHT + 20;
                shot_destx -= rand() % (101 - sprite[Player].Shooting);
            }
        } else {
            shot_destx = CENTRELINE_X;
            shot_destx -= rand() % 100;
            shot_destx += rand() % 100;
        }
    }

    shot_desty = TargetY;

    return keeper_distance;
}

/*
================
ShootToPoint

What a player with the ball does near the goal. With Mode 0 he plays a team mate free, goes round the goalkeeper, or shoots with a
motion that fits his speed, the turn and how near the goalkeeper is; the harder shot has Info 1. With another Mode only the
target is chosen, see FindShotTarget.
================
*/
void ShootToPoint(short Player, short Mode)
{
    short angle;
    short dir;
    short shotangle;
    short pass;
    short passed_keeper;
    short keeper_distance;

    passed_keeper = 0;

    keeper_distance = FindShotTarget(Player, Mode);

    if (Mode == 0) {
        dir = FindIdealDirection(Player, 1, team);
        if (sprite_ypos > CENTRELINE_Y) {
            angle = abs(128 - dir);
        } else {
            angle = dir;
        }
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (team != which_way && sprite[Player].ypos < sprite[position_swap_table[team ^ 1][0]].ypos) {
            passed_keeper++;
        } else if (team == which_way && sprite[Player].ypos > sprite[position_swap_table[team ^ 1][0]].ypos) {
            passed_keeper++;
        }

        shotangle = abs(dir - sprite[Player].dir);
        if (shotangle > 128) {
            shotangle = 256 - shotangle;
        }

        if (keeper_distance < goal_distance && angle >= 20 && keeper_distance < YARD_SCALE * 15 &&
                rand() % 100 < sprite[Player].Passing && passed_keeper == 0) {
            pass = CheckForSpacePass(Player, 1);
            if (pass != -3) {
                SetUpSpacePass(Player, pass);
                sprite[Player].Info = 4;
                return;
            }
        }

        if (angle > 40 && keeper_distance < goal_distance && rand() % 2 == 0) {
            pass = CheckForSpacePass(Player, 1);
            if (pass != -3) {
                SetUpSpacePass(Player, pass);
                return;
            }

            FeedAreaX = CENTRELINE_X;
            FeedAreaY = sprite_ypos;
            SetUpPass(Player, -2, FeedAreaX, FeedAreaY);
            return;
        }

        if (angle >= 15 && angle <= 45 && goal_distance > YARD_SCALE * 15 && rand() % 100 < sprite[Player].Composure &&
                rand() % 2 == 0 && shotangle <= 32) {
            if (sprite[Player].inertia == 0) {
                NewAction(Player, ACTION_PLAYER_CURL_SHOT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_CURL_SHOT);
            }

            if (sprite_xpos < CENTRELINE_X) {
                shot_destx = GOALPOST_RIGHT + 36;
            } else {
                shot_destx = GOALPOST_LEFT - 36;
            }
            return;
        }

        if (keeper_distance < ((100 - sprite[Player].Dribble) / 8 + 5) * YARD_SCALE && goal_distance > YARD_SCALE * 10 &&
                passed_keeper == 0 && rand() % 100 < sprite[Player].Composure && rand() % 3 == 0) {
            if (rand() % 2 == 0) {
                sprite[Player].dir = dir + (rand() % 16 + 20);
            } else {
                sprite[Player].dir = dir - (rand() % 16 + 20);
            }
            sprite[Player].dir &= 0xFF;

            DribbleVelocity(sprite[Player].dir, sprite[Player].Dribble, Player);
            NewAction(Player, ACTION_PLAYER_DOUBLE_DRIBBLE);
            set_offside_flags(Player);

            if (keeper_distance <= YARD_SCALE * 5) {
                if (sprite[position_swap_table[team ^ 1][0]].action == ACTION_KEEPER_WATCHING_GAME) {
                    SetUpSmotherAttempt(position_swap_table[team ^ 1][0]);
                }
            }
        } else if (rand() % 75 < GetStatMutate(Player, sprite[Player].Composure) || passed_keeper || keeper_distance < YARD_SCALE * 5) {
            if (keeper_distance < YARD_SCALE * 5) {
                if (passed_keeper == 0) {
                    NewAction(Player, ACTION_PLAYER_SLIDE_SHOT);
                } else {
                    if (sprite[Player].inertia == 0) {
                        NewAction(Player, ACTION_PLAYER_SIDE_FOOT_SHOT);
                    } else {
                        NewAction(Player, ACTION_PLAYER_RUN_SIDE_FOOT_SHOT);
                    }
                }
            } else if (keeper_distance < YARD_SCALE * 15) {
                if (sprite[Player].inertia == 0) {
                    NewAction(Player, ACTION_PLAYER_SIDE_FOOT_SHOT);
                } else {
                    NewAction(Player, ACTION_PLAYER_RUN_SIDE_FOOT_SHOT);
                }
            } else if (sprite[Player].inertia == 0) {
                NewAction(Player, ACTION_PLAYER_KICKED);
            } else if (sprite[Player].inertia == 1) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUNNING_SHOT);
            }
        } else {
            if (sprite[Player].inertia == 0) {
                NewAction(Player, ACTION_PLAYER_KICKED);
            } else if (sprite[Player].inertia == 1) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUNNING_SHOT);
            }
        }

        if (shotangle >= 48) {
            if (sprite[Player].inertia) {
                if ((sprite[Player].dir < dir && dir - sprite[Player].dir < 128) ||
                        (sprite[Player].dir > dir && sprite[Player].dir - dir > 128)) {
                    NewAction(Player, ACTION_PLAYER_RUN_KICK_RIGHT);
                } else {
                    NewAction(Player, ACTION_PLAYER_RUN_KICK_LEFT);
                }
            } else {
                if ((sprite[Player].dir < dir && dir - sprite[Player].dir < 128) ||
                        (sprite[Player].dir > dir && sprite[Player].dir - dir > 128)) {
                    NewAction(Player, ACTION_PLAYER_DRIBBLE_KICK_RIGHT);
                } else {
                    NewAction(Player, ACTION_PLAYER_DRIBBLE_KICK_LEFT);
                }
            }
        }

        sprite[Player].Info = 0;
        if (rand() % 200 < sprite[Player].Shooting || goal_distance >= YARD_SCALE * 30) {
            sprite[Player].Info = 1;
        }
    }
}

/*
================
FakeBallMove

Lets the ball fly on in thought, for up to `distance` frames, to see where the player at xpos, ypos can reach it. prediction_xpos and
prediction_ypos are the place where it comes nearest, prediction_height, prediction_distance and prediction_frames how high and
how far away it is there and when. With reason 0 the ball must come to him through the air, at the height of his head or chest;
with reason 1 it is where it crosses his way.
================
*/
void FakeBallMove(short distance, short xpos, short ypos, short player, short reason)
{
    long xvball_temp;
    long yvball_temp;
    long zvball_temp;
    long xball_temp;
    long yball_temp;
    long zball_temp;
    short i;
    short bounce;
    short max_height;
    short accuratedist;
    long xball_fake;
    long yball_fake;
    long zball_fake;
    short tempx;
    short tempy;
    short nearest;
    short frames;
    short height;
    short curl_timer_fake;
    static long xball_long;
    static long yball_long;
    static long zball_long;    // BUG: these three hide those of the ball and are always 0
    long xball_long_fake;    // our name
    long yball_long_fake;    // our name
    long zball_long_fake;    // our name
    long xvball_fake;    // our name
    long yvball_fake;    // our name
    long zvball_fake;    // our name

    bounce = 0;
    max_height = 0;

    xball_fake = xball;
    yball_fake = yball;
    zball_fake = zball;
    xball_long_fake = xball_long;
    yball_long_fake = yball_long;
    zball_long_fake = zball_long;
    xvball_fake = xvball;
    yvball_fake = yvball;
    zvball_fake = zvball;

    nearest = 10000;
    frames = 0;
    height = 0;
    curl_timer_fake = curl_timer;

    xball_long_fake = (xball_long_fake & 0xFFFF) + xball_fake * 65536;
    yball_long_fake = (yball_long_fake & 0xFFFF) + yball_fake * 65536;
    zball_long_fake = (zball_long_fake & 0xFFFF) + zball_fake * 65536;

    xvball_temp = xvball_fake;
    yvball_temp = yvball_fake;
    zvball_temp = zvball_fake;
    xball_temp = xball_long_fake;
    yball_temp = yball_long_fake;
    zball_temp = zball_long_fake;

    for (i = 0; i < distance; i++) {
        if ((zball_fake == 0 && ball_kicked == 0 && curl_timer_fake != 0) || ball_with_player != 0) {
            curl_timer_fake = 0;
        }

        if (curl_timer_fake != 0) {
            curl_timer_fake--;
            xvball_temp += curl_x;
            yvball_temp += curl_y;
            zvball_temp += curl_z;
        }

        if (zball_fake >= 30) {
            xvball_temp += wind_x;
            yvball_temp += wind_y;
        }

        xvball_temp = xvball_temp * air_friction / 1000;
        yvball_temp = yvball_temp * air_friction / 1000;

        zvball_temp -= ball_acceleration;
        zball_temp += zvball_temp;

        if (zball_temp < 0) {
            zvball_temp = -zvball_temp;
            zball_temp += zvball_temp;
            zvball_temp = zvball_temp * ground_elasticity_times_1000 / 1000;
            xvball_temp = xvball_temp * ground_friction_times_1000 / 1000;
            yvball_temp = yvball_temp * ground_friction_times_1000 / 1000;
            bounce++;
        }

        xball_temp += xvball_temp;
        yball_temp += yvball_temp;

        if (xvball_temp > -4095 && xvball_temp < 4095) {
            xvball_temp = 0;
        }
        if (yvball_temp > -4095 && yvball_temp < 4095) {
            yvball_temp = 0;
        }

        tempx = abs(xpos - (xball_temp / 65536));
        tempy = abs(ypos - (yball_temp / 65536));

        if (tempy < tempx) {
            tempy /= 2;
        } else {
            tempx /= 2;
        }
        accuratedist = tempx + tempy;

        if (reason == 0) {
            if (accuratedist < nearest && bounce == 0) {
                if ((zball_temp / 65536 < 140 && max_height <= 140) ||
                        (zball_temp / 65536 >= 140 && zball_temp / 65536 <= sprite[player].Heading / 2 + 140 && max_height > 140) ||
                        (zball_temp / 65536 >= 70 && zball_temp / 65536 <= sprite[player].Heading / 2 + 140 && max_height < 280)) {
                    nearest = accuratedist;
                    frames = i;
                    height = zball_temp / 65536;
                    prediction_xpos = xball_temp / 65536;
                    prediction_ypos = yball_temp / 65536;
                } else if (max_height < zball_temp / 65536) {
                    max_height = zball_temp / 65536;
                }
            } else {
                break;
            }
        } else if (reason == 1) {
            if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
                if (abs(xball_temp / 65536 - sprite_xpos) < 150) {
                    if (zball_temp / 65536 < sprite[player].Heading / 2 + 140) {
                        if (accuratedist < nearest) {
                            nearest = accuratedist;
                            frames = i;
                            height = zball_temp / 65536;
                            prediction_xpos = xball_temp / 65536;
                            prediction_ypos = yball_temp / 65536;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                if (abs(yball_temp / 65536 - sprite_ypos) < 10) {
                    if (accuratedist < nearest) {
                        nearest = accuratedist;
                        frames = i;
                        height = zball_temp / 65536;
                        prediction_xpos = xball_temp / 65536;
                        prediction_ypos = yball_temp / 65536;
                    } else {
                        break;
                    }
                }
            }
        }
    }

    prediction_distance = nearest;
    prediction_frames = frames;
    prediction_height = height;
}

/*
================
CheckForTackle

Lets a defender near the opponent with the ball decide whether he tries a tackle, and which one: he pulls the shirt or hooks the ball
away from behind, slides in from the side, or takes the ball cleanly from the front. Aggression and a good position make him
try more often, a yellow card less often; inside his own penalty area he is careful.
================
*/
void CheckForTackle(short Player, short Target)
{
    short targetdir;    // our name
    short targetdist;
    short actualdir;
    short yourdir;
    short yourdist;
    short angle;
    short viewangle;
    short tackle;
    short defend_distance;
    short tempx;
    short tempy;

    targetdir = sprite[Target].bdir;
    targetdist = sprite[Target].realdist;
    actualdir = sprite[Player].dir;
    yourdir = sprite[Player].bdir;
    yourdist = sprite[Player].realdist;

    tempx = sprite[Target].xpos;
    tempy = sprite[Target].ypos;
    AngleToCoords(sprite[Target].dir, sprite[Target].Pace / 6, 256);
    tempx += MoveX;
    tempy -= MoveY;

    if (zball <= 30) {
        angle = abs(yourdir - targetdir);
        if (angle > 128) {
            angle = 256 - angle;
        }

        viewangle = abs(yourdir - actualdir);
        if (viewangle > 128) {
            viewangle = 256 - viewangle;
        }

        if (viewangle <= sprite[Player].Tackling) {
            FindIdealDirection(Target, 1, team ^ 1);

            defend_distance = (goal_distance + 16) / (sprite[Player].Tackling + sprite[Player].Intelligence) / 2 + 1;
            if (sprite[Player].yellow_card_flag) {
                defend_distance *= 2;
            }
            if (ball_dir == 256) {
                defend_distance /= 8;
            }
            if (defend_distance < 1) {
                defend_distance = 1;
            }

            if (team == which_way) {
                if (sprite[Target].ypos < PENALTY_AREA_TOP && sprite[Target].xpos < PENALTY_AREA_RIGHT && sprite[Target].xpos > PENALTY_AREA_LEFT) {
                    defend_distance += sprite[Player].Tackling * 3;
                    if (targetdist < yourdist && angle > 78 && viewangle < 50) {
                        defend_distance = 1;
                    }
                }
            } else {
                if (sprite[Target].ypos > PENALTY_AREA_BOTTOM && sprite[Target].xpos < PENALTY_AREA_RIGHT &&
                        sprite[Target].xpos > PENALTY_AREA_LEFT) {
                    defend_distance += sprite[Player].Tackling * 3;
                    if (targetdist < yourdist && angle > 78 && viewangle < 50) {
                        defend_distance = 1;
                    }
                }
            }

            if (targetdist < yourdist && angle < 48 && angle > 8 && yourdist < 40 && frame_count % defend_distance == 0) {
                tackle = (100 - sprite[Player].Tackling) / 4;
                if (tackle < 1) {
                    tackle = 1;
                }

                if (rand() % 100 > sprite[Player].Tackling && yourdist < 32 && clock_counter % tackle == 0) {
                    sprite[Player].Info = Target;    // BUG: NewAction sets it to 0 again
                    NewAction(Player, ACTION_PLAYER_PULL_SHIRT);
                    sprite[Player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
                } else if (clock_counter % tackle == 0) {
                    sprite[Player].ChallengesMade++;
                    NewAction(Player, ACTION_PLAYER_HOOK_TACKLE_2);
                    sprite[Player].dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_xpos, predicted_ypos);
                }
            } else {
                tackle = (100 - sprite[Player].Tackling) / 4;
                if (tackle < 1) {
                    tackle = 1;
                }

                if (rand() % tackle == 0 || rand() % defend_distance == 0) {
                    tackle = 200 - sprite[Player].Aggression;
                    if (tackle < 1) {
                        tackle = 1;
                    }

                    if (targetdist < yourdist && angle > 47 && angle < 79 && yourdist < 48) {
                        if (rand() % (sprite[Player].Aggression + tackle) == 0) {
                            sprite[Player].ChallengesMade++;
                            NewAction(Player, ACTION_PLAYER_DIRTY_TACKLE);
                            sprite[Player].dir = FindDirection256(sprite_xpos, sprite_ypos, tempx, tempy);
                        } else {
                            sprite[Player].ChallengesMade++;
                            NewAction(Player, ACTION_PLAYER_SLIDE_TACKLE);
                            sprite[Player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
                        }
                    } else if (targetdist < yourdist && angle > 78 && yourdist < 32) {
                        sprite[Player].ChallengesMade++;
                        NewAction(Player, ACTION_PLAYER_CLEAN_TACKLE);
                        sprite[Player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
                    }
                }
            }
        }
    }
}

/*
================
PitchCheck

Keeps the player who is being worked on on the pitch or close to it, and takes his place over from the finer sprite_xpos_long and
sprite_ypos_long
================
*/
void PitchCheck(void)
{
    if (sprite_xpos < TOUCHLINE_LEFT - 2) {
        sprite_xpos_long = (TOUCHLINE_LEFT - 2) * 65536;
    } else if (sprite_xpos > TOUCHLINE_RIGHT + 10) {
        sprite_xpos_long = (TOUCHLINE_RIGHT + 10) * 65536;
    }

    if (sprite_ypos < GOALLINE_TOP - 10) {
        sprite_ypos_long = (GOALLINE_TOP - 10) * 65536;
    } else if (sprite_ypos > GOALLINE_BOTTOM + 10) {
        sprite_ypos_long = (GOALLINE_BOTTOM + 10) * 65536;
    }

    sprite_xpos = sprite_xpos_long / 65536;
    sprite_ypos = sprite_ypos_long / 65536;
}

/*
================
KnockPlayer

What happens to a player when Tackler has reached him: he skips over the foot and perhaps takes the ball with him, or he falls, and a
fall can cost him strength or hurt him; a dirty tackle is worse. 0 if he fell just now, 1 if not.
================
*/
short KnockPlayer(short Player, short Tackler)
{
    short skip;
    short maybe;
    short dribble;
    short tackle;
    short avoid;
    short nailed;

    skip = 0;
    dribble = sprite[Player].Dribble;
    tackle = sprite[Tackler].Tackling;
    avoid = 0;

    if (sprite[Player].Struck) {
        return 1;
    }
    if (sprite[Player].Hit) {
        return 1;
    }
    if (sprite[Tackler].Struck) {
        return 1;
    }

    nailed = 0;
    if (sprite[Tackler].action == ACTION_PLAYER_DIRTY_TACKLE) {
        nailed = 1;
    }

    if (dribble >= tackle) {
        if (rand() % (50 - (dribble - tackle)) < sprite[Player].Agility) {    // BUG: a division by 0 when Dribble is 50 above Tackling
            avoid = 1;
            if (sprite[Player].action > ACTION_PLAYER_RUN_FOOT_ON_BALL && sprite[Player].action < ACTION_PLAYER_INTERCEPT) {
                sprite[Tackler].kicked = 16;
            }
        }
    } else {
        if (rand() % (tackle - dribble + 50) < sprite[Player].Agility) {
            avoid = 1;
        }
        if (sprite[Player].action > ACTION_PLAYER_RUN_FOOT_ON_BALL && sprite[Player].action < ACTION_PLAYER_INTERCEPT) {
            sprite[Tackler].kicked = 16;
        }
    }

    if (sprite[Tackler].action == ACTION_PLAYER_SLIDE_TACKLE || sprite[Tackler].action == ACTION_PLAYER_MILLING ||
            sprite[Tackler].action == ACTION_PLAYER_DIRTY_TACKLE) {
        if (avoid && sprite[Player].Hit == 0 && nailed == 0 && ActionData[sprite[Player].action].Skip) {
            sprite[Player].ChallengesAvoided++;
            NewAction(Player, ACTION_PLAYER_SKIPPING);
            sprite[Tackler].Struck = 1;
            sprite[Player].Hit = 1;

            if (sprite[Player].poss || sprite[Player].realdist < 6) {
                DribbleVelocity(sprite[Player].dir, sprite[Player].Dribble, Player);
                if (rand() % 200 < sprite[Player].Dribble) {
                    sprite[Tackler].kicked = 16;
                }
            }
            skip = 1;
        } else if (sprite[Player].Hit == 0) {
            if (FallDirection(sprite[Player].dir, sprite[Tackler].dir) == ACTION_PLAYER_FALLEN_FORWARDS) {
                NewAction(Player, ACTION_PLAYER_FALLEN_FORWARDS);
            } else {
                NewAction(Player, ACTION_PLAYER_FALLEN_BACKWARDS);
            }
            sprite[Tackler].Struck = 1;
            sprite[Player].Hit = 1;
            sprite[Player].kicked = 16;
            sprite[Player].poss = 0;

            if (rand() % 100 > sprite[Player].Resilience - nailed * 25) {
                if (nailed) {
                    if (rand() % 20 < 10 && players_lost[team ^ 1] < 4) {
                        sprite[Player].Injured = 1;
                    }
                } else {
                    if (rand() % 80 < 10 && players_lost[team ^ 1] < 4) {
                        sprite[Player].Injured = 1;
                    }
                }

                maybe = nailed * 10 + (rand() % 10 + 100);

                sprite[Player].Pace = sprite[Player].Pace * 100 / maybe;
                if (sprite[Player].Pace < 10) {
                    sprite[Player].Pace = 10;
                }

                sprite[Player].Stamina = sprite[Player].Stamina * 100 / maybe;
                if (sprite[Player].Stamina < 10) {
                    sprite[Player].Stamina = 10;
                }

                sprite[Player].Fatigue = sprite[Player].Fatigue * maybe / 100;
                sprite[Player].KnocksTaken += (maybe - 100) / 2;
            }

            IngameSFX(7);
        } else {
            skip = 1;
        }
    } else {
        if (avoid && sprite[Player].Hit == 0 && ActionData[sprite[Player].action].Skip) {
            sprite[Player].ChallengesAvoided++;
            NewAction(Player, ACTION_PLAYER_SKIPPING);
            sprite[Tackler].Struck = 1;
            sprite[Player].Hit = 1;

            if (sprite[Player].poss || sprite[Player].realdist < 6) {
                DribbleVelocity(sprite[Player].dir, sprite[Player].Dribble, Player);
            }
            if (GetRandOf(sprite[Player].Dribble, 200) < sprite[Player].Dribble) {
                sprite[Tackler].kicked = 16;
            }
            skip = 1;
        } else if (sprite[Player].Hit == 0) {
            if (FallDirection(sprite[Player].dir, sprite[Tackler].dir) == ACTION_PLAYER_FALLEN_FORWARDS) {
                NewAction(Player, ACTION_PLAYER_FALLEN_FORWARDS);
            } else {
                NewAction(Player, ACTION_PLAYER_FALLEN_BACKWARDS);
            }
            sprite[Tackler].Struck = 1;
            sprite[Player].Hit = 1;
            sprite[Player].poss = 0;
            sprite[Player].kicked = 16;
        } else {
            skip = 1;
        }
    }

    return skip;
}

/*
================
FallDirection

The action of a player who is tackled: a tackler from the front brings the player down backwards, one from behind or from
the side the other way
================
*/
short FallDirection(short Dir_PlayerWithBall, short DirPlayerTackling)
{
    short angle;    // our name

    angle = (DirPlayerTackling - Dir_PlayerWithBall) & 0xFF;

    if (angle < 64 || angle > 192) {
        return ACTION_PLAYER_FALLEN_BACKWARDS;
    }

    return ACTION_PLAYER_FALLEN_FORWARDS;
}

/*
================
SetUpPanic

Lets a player hit the ball far away, to get rid of it, in the direction Ideal. If that would be a shot at the goal, he aims past the post
instead, and it is a pass to nobody. The motion depends on how fast he runs and how far he has to turn.
================
*/
void SetUpPanic(short Player, short Ideal)
{
    short post1;
    short post2;
    short targety;
    short speed;
    short shotangle;
    short dir;

    speed = 0;

    if (team != which_way) {
        targety = GOALLINE_TOP;
    } else {
        targety = GOALLINE_BOTTOM;
    }

    post1 = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT, targety);
    post2 = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT, targety);

    if (targety > CENTRELINE_Y) {
        if (Ideal < post1 && Ideal > post2) {
            Ideal = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT - 16, targety);
            speed = 1;
        }
    } else if ((post1 > 128 && post2 > 128) || (post1 < 128 && post2 < 128)) {
        if (Ideal > post1 && Ideal < post2) {
            Ideal = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT - 16, targety);
            speed = 1;
        }
    } else {
        if (Ideal > post1 || Ideal < post2) {
            Ideal = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT - 16, targety);
            speed = 1;
        }
    }

    Ideal &= 0xFF;
    AngleToCoords(Ideal, 1200, 256);
    shot_destx = sprite_xpos + MoveX;
    shot_desty = sprite_ypos - MoveY;

    dir = FindDirection256(sprite_xpos, sprite_ypos, shot_destx, shot_desty);
    shotangle = abs(dir - sprite[Player].dir);
    if (shotangle > 128) {
        shotangle = 256 - shotangle;
    }

    if (speed) {
        if (shotangle > 47) {
            if ((sprite[Player].dir < dir && dir - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > dir && sprite[Player].dir - dir > 128)) {
                NewAction(Player, ACTION_PLAYER_PASS_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_PASS_LEFT);
            }
            pass_to = -1;
            pass_destx = shot_destx;
            pass_desty = shot_desty;
        } else {
            NewAction(Player, ACTION_PLAYER_KICKED);
        }
    } else if (sprite[Player].inertia == 0) {
        if (shotangle > 47) {
            if ((sprite[Player].dir < dir && dir - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > dir && sprite[Player].dir - dir > 128)) {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_KICK_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_DRIBBLE_KICK_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
        }
    } else {
        if (shotangle > 47) {
            if ((sprite[Player].dir < dir && dir - sprite[Player].dir < 128) ||
                    (sprite[Player].dir > dir && sprite[Player].dir - dir > 128)) {
                NewAction(Player, ACTION_PLAYER_RUN_KICK_RIGHT);
            } else {
                NewAction(Player, ACTION_PLAYER_RUN_KICK_LEFT);
            }
        } else {
            NewAction(Player, ACTION_PLAYER_RUNNING_SHOT);
        }
    }

    if (sprite[Player].action == ACTION_PLAYER_RUN_KICK_RIGHT || sprite[Player].action == ACTION_PLAYER_RUN_KICK_LEFT ||
            sprite[Player].action == ACTION_PLAYER_DRIBBLE_KICK_RIGHT || sprite[Player].action == ACTION_PLAYER_DRIBBLE_KICK_LEFT) {
        sprite[Player].Info = 2;
    } else {
        sprite[Player].Info = 1;
    }
    sprite[Player].Clearances++;
}

/*
================
HeadingDecisions

What a player does about a ball that comes to him through the air: every few frames, more often if he heads well, it works out where and
how high the ball will be when it reaches him. Then he heads or chests it, volleys, passes it on with a cushioned header, or
steps aside; now and then somebody without much intelligence uses his hand.
================
*/
void HeadingDecisions(short player)
{
    short direction;
    short ideal_direction;
    short angle;
    short closest_distance;
    short loop;
    short dist;
    short mate;    // our name

    if ((ball_speed > 4 || zball >= 140) && zball >= 30) {
        angle = abs(((sprite[player].bdir + 128) & 0xFF) - ball_dir);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (angle <= 32) {
            sprite[player].timing++;

            if (sprite[player].timing % ((100 - sprite[player].Heading) / 5 + 1) == 0) {
                FakeBallMove(sprite[player].Heading, sprite_xpos, sprite_ypos, player, 0);

                if (prediction_distance != 10000 && prediction_height >= 30) {
                    ideal_direction = FindIdealDirection(player, 1, team);
                    closest_distance = 10000;
                    direction = FindDirection256(prediction_xpos, prediction_ypos, sprite_xpos, sprite_ypos);
                    FindGoalDistance(player, team);

                    if (rand() % 100 < sprite[player].Vision) {
                        for (loop = (team ^ 1) * 16; loop < (team ^ 1) * 16 + 16; loop++) {
                            if (sprite[loop].disabled) {
                                dist = 10000;
                            } else {
                                dist = FindDistance(sprite[loop].xpos, sprite[loop].ypos, sprite[player].xpos, sprite[player].ypos);
                            }
                            if (dist < closest_distance) {
                                closest_distance = dist;
                            }
                        }
                    }

                    if (prediction_height >= 110 && prediction_height <= 140 && prediction_frames > 16 && prediction_frames < 33 &&
                            prediction_distance < 64 - ball_speed * 2) {
                        sprite[player].ActionX = prediction_xpos;
                        sprite[player].ActionY = prediction_ypos;

                        if (goal_distance > 256 && prediction_height <= 140) {
                            mate = CheckForShortPass(player);
                            if (mate >= 0) {
                                pass_destx = sprite[mate].xpos;
                                pass_desty = sprite[mate].ypos;
                                sprite[mate].ActionX = pass_destx;
                                sprite[mate].ActionY = pass_desty;
                                NewAction(player, ACTION_PLAYER_CUSHION_HEADING);
                                sprite[player].Info = prediction_frames;
                                pass_to = mate;
                            } else {
                                if (goal_distance < 400 && rand() % 400 < sprite[player].Agility) {
                                    if (prediction_distance < 16) {
                                        NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                                    } else {
                                        NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                                    }
                                }
                                sprite[player].Info = prediction_frames;
                            }
                        }
                    } else if (prediction_height >= 140 && prediction_height <= sprite[player].Heading / 2 + 140 && prediction_frames > 16 &&
                            prediction_frames < 34 && prediction_distance < 64 - ball_speed && goal_distance > 400) {
                        sprite[player].ActionX = prediction_xpos;
                        sprite[player].ActionY = prediction_ypos;

                        if (closest_distance < 160 || goal_distance < 200) {
                            SetUpHeader(player, ideal_direction, 1);
                            return;
                        } else {
                            if (goal_distance < 400 && rand() % 400 < sprite[player].Agility) {
                                if (prediction_distance < 16) {
                                    NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                                } else {
                                    NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                                }
                            } else {
                                NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                            }
                            sprite[player].Info = prediction_frames;
                        }
                    } else if (prediction_height >= 140 && prediction_height <= sprite[player].Heading / 2 + 140 && prediction_frames > 16 &&
                            prediction_frames < 34 && prediction_distance < 64 - ball_speed) {
                        sprite[player].ActionX = prediction_xpos;
                        sprite[player].ActionY = prediction_ypos;

                        if (closest_distance < 160 || goal_distance < 200) {
                            SetUpHeader(player, ideal_direction, 0);
                            return;
                        } else {
                            if (goal_distance < 400 && rand() % 400 < sprite[player].Agility) {
                                if (prediction_distance < 16) {
                                    NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                                } else {
                                    NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                                }
                            } else {
                                NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                            }
                            sprite[player].Info = prediction_frames;
                        }
                    } else if (prediction_height >= 700 && prediction_height <= 1400 && prediction_frames > 11 && prediction_frames < 23 &&
                            prediction_distance < 8) {
                        if (goal_distance < 400 && rand() % 400 < sprite[player].Agility) {
                            if (prediction_distance < 16) {
                                NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                            } else {
                                NewAction(player, ACTION_PLAYER_JUMPING_CHEST);
                            }
                        }
                    } else if (prediction_height >= 700 && prediction_height <= 1400 &&
                            rand() % 100 > GetStatMutate(player, sprite[player].Intelligence) && prediction_frames > 10 &&
                            prediction_frames < 21 && prediction_distance < 12) {
                        NewAction(player, ACTION_PLAYER_HANDBALL);
                    } else if (prediction_height >= 300 && prediction_height <= 1400 && prediction_frames > 4 && prediction_frames < 17 &&
                            prediction_distance < 15 && ball_with_keeper == 0) {
                        sprite[player].ActionX = prediction_xpos;
                        sprite[player].ActionY = prediction_ypos;

                        if (goal_distance < YARD_SCALE * 35) {
                            ShootToPoint(player, 1);
                            if (sprite[player].inertia == 0) {
                                NewAction(player, ACTION_PLAYER_VOLLEYING);
                            } else if (sprite[player].inertia == 1) {
                                NewAction(player, ACTION_PLAYER_RUN_VOLLEY);
                            } else {
                                NewAction(player, ACTION_PLAYER_SPRINT_VOLLEY);
                            }
                            sprite[player].Info = prediction_frames;

                            if (goal_distance < YARD_SCALE * 15 && rand() % 100 < sprite[player].Agility) {
                                NewAction(player, ACTION_PLAYER_DIVE_HEADING);
                                sprite[player].Info = prediction_frames;
                            }
                        } else {
                            NewAction(player, ACTION_PLAYER_LAYOFF);
                        }
                    } else if (prediction_height >= 30 && prediction_height <= 90 && prediction_frames > 11 && prediction_frames < 23 &&
                            prediction_distance < 20) {
                        sprite[player].ActionX = prediction_xpos;
                        sprite[player].ActionY = prediction_ypos;

                        if (sprite[player].dir < direction) {
                            if (direction - sprite[player].dir < 128) {
                                NewAction(player, ACTION_PLAYER_REACT_RIGHT);
                            } else {
                                NewAction(player, ACTION_PLAYER_REACT_LEFT);
                            }
                        } else {
                            if (sprite[player].dir - direction < 128) {
                                NewAction(player, ACTION_PLAYER_REACT_LEFT);
                            } else {
                                NewAction(player, ACTION_PLAYER_REACT_RIGHT);
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
SetUpHeader

Chooses the kind of header with which a player sends the ball in the direction Ideal, by the angle between it and the way he looks. With
Mode 0 near the goal it is a header at the goal, and there somebody agile can even try an overhead kick. Info gets the
number of frames until the ball is there.
================
*/
void SetUpHeader(short Player, short Ideal, short Mode)
{
    short angle;

    angle = abs(Ideal - sprite[Player].dir);
    if (angle > 128) {
        angle = 256 - angle;
    }

    if (Mode == 1) {
        if (angle > 96) {
            if (goal_distance < YARD_SCALE * 20 && rand() % 400 < sprite[Player].Agility && prediction_distance < 16) {
                NewAction(Player, ACTION_PLAYER_OVERHEAD_KICKING);
                sprite[Player].Info = prediction_frames;
            } else {
                NewAction(Player, ACTION_PLAYER_DIRECTIONAL_HEADING);
                sprite[Player].Info = prediction_frames;
            }
        } else if (angle < 32) {
            NewAction(Player, ACTION_PLAYER_DEFENSIVE_HEADING);
            sprite[Player].Info = prediction_frames;
        } else {
            NewAction(Player, ACTION_PLAYER_DIRECTIONAL_HEADING);
            sprite[Player].Info = prediction_frames;
        }
    } else {
        if (angle > 96) {
            if (goal_distance < YARD_SCALE * 20 && rand() % 400 < sprite[Player].Agility && prediction_distance < 16) {
                NewAction(Player, ACTION_PLAYER_OVERHEAD_KICKING);
                sprite[Player].Info = prediction_frames;
            } else {
                NewAction(Player, ACTION_PLAYER_BACK_HEADING);
                sprite[Player].Info = prediction_frames;
            }
        } else if (angle < 20) {
            if (goal_distance < YARD_SCALE * 20 && rand() % 400 < sprite[Player].Agility && prediction_distance < 16) {
                NewAction(Player, ACTION_PLAYER_OVERHEAD_KICKING);
                sprite[Player].Info = prediction_frames;
            } else {
                if (GetRandOf(sprite[Player].Heading, 100) < sprite[Player].Heading) {
                    if (rand() % 2 && goal_distance < YARD_SCALE * 10) {
                        ShootToPoint(Player, 3);
                        NewAction(Player, ACTION_PLAYER_DOWNWARD_HEADING);
                        sprite[Player].Info = prediction_frames;
                    } else {
                        ShootToPoint(Player, 3);
                        NewAction(Player, ACTION_PLAYER_POWER_HEADING);
                        sprite[Player].Info = prediction_frames;
                    }
                } else {
                    NewAction(Player, ACTION_PLAYER_DEFENSIVE_HEADING);
                    sprite[Player].Info = prediction_frames;
                }
            }
        } else {
            if (goal_distance < YARD_SCALE * 20 && rand() % 400 < sprite[Player].Agility && prediction_distance < 16) {
                NewAction(Player, ACTION_PLAYER_OVERHEAD_KICKING);
                sprite[Player].Info = prediction_frames;
            } else {
                ShootToPoint(Player, 3);
                NewAction(Player, ACTION_PLAYER_DIRECTIONAL_HEADING);
                sprite[Player].Info = prediction_frames;
            }
        }
    }
}

/*
================
PredictBounce

Works out where the ball in the air will come down, and sends every player of the own team who is nearer than Range to that place there,
to win the ball. Nothing happens when the place is the corner 0, 0.
================
*/
void PredictBounce(short Range)
{
    static long xball_long;
    static long yball_long;
    static long zball_long;    // BUG: these three hide those of the ball and are always 0
    long xvball_temp;
    long yvball_temp;
    long zvball_temp;
    long xball_temp;
    long yball_temp;
    long zball_temp;
    long xball_fake;
    long yball_fake;
    long zball_fake;
    long xball_long_fake;
    long yball_long_fake;
    long zball_long_fake;
    long xvball_fake;
    long yvball_fake;
    long zvball_fake;
    short curl_timer_fake;
    short dist;
    short loop;

    xball_fake = xball;
    yball_fake = yball;
    zball_fake = zball;
    xball_long_fake = xball_long;
    yball_long_fake = yball_long;
    zball_long_fake = zball_long;
    xvball_fake = xvball;
    yvball_fake = yvball;
    zvball_fake = zvball;
    curl_timer_fake = curl_timer;

    BounceX = 0;
    BounceY = 0;

    xball_temp = (xball_long_fake & 0xFFFF) | (xball_fake << 16);
    yball_temp = (yball_long_fake & 0xFFFF) | (yball_fake << 16);
    zball_temp = (zball_long_fake & 0xFFFF) | (zball_fake << 16);
    xvball_temp = xvball_fake;
    yvball_temp = yvball_fake;
    zvball_temp = zvball_fake;

    bounce_marker = 0;
    while (bounce_marker == 0) {
        if (curl_timer_fake) {
            curl_timer_fake--;
            xvball_temp += curl_x;
            yvball_temp += curl_y;
            zvball_temp += curl_z;
        }

        if (zball_temp >= 30) {
            xvball_temp += wind_x;
            yvball_temp += wind_y;
        }

        xvball_temp = xvball_temp * air_friction / 1000;
        yvball_temp = yvball_temp * air_friction / 1000;

        zvball_temp -= ball_acceleration;
        zball_temp += zvball_temp;

        if (zball_temp < 0) {
            zvball_temp = -zvball_temp;
            zball_temp += zvball_temp;
            zvball_temp = zvball_temp * ground_elasticity_times_1000 / 1000;
            xvball_temp = xvball_temp * ground_friction_times_1000 / 1000;
            yvball_temp = yvball_temp * ground_friction_times_1000 / 1000;
        }

        xball_temp += xvball_temp;
        yball_temp += yvball_temp;

        if (xvball_temp > -4095 && xvball_temp < 4095) {
            xvball_temp = 0;
        }
        if (yvball_temp > -4095 && yvball_temp < 4095) {
            yvball_temp = 0;
        }

        if (zvball_temp < 0 && zball_temp / 65536 <= 140) {
            bounce_marker++;
        }
        if (bounce_marker) {
            BounceX = xball_temp / 65536;
            BounceY = yball_temp / 65536;
        }
    }

    if (BounceX + BounceY > 0) {
        for (loop = team * 16; loop < team * 16 + 16; loop++) {
            if (sprite[loop].disabled) {
                dist = 10000;
            } else {
                dist = FindDistance(sprite[loop].xpos, sprite[loop].ypos, BounceX, BounceY);
            }
            if (dist < Range && !sprite[loop].disabled && sprite[loop].action < ACTION_PLAYER_RECEIVING) {
                NewAction(loop, ACTION_PLAYER_INTERCEPT);
            }
        }
    }
}

/*
================
CheckForShot

Tells whether a player shoots at the goal now. He does it at once from near, or with the keeper close in front of him; from farther away
chance decides, and his position, the score, his orders and the goals he has scored make him more or less eager.
================
*/
short CheckForShot(short Player, short Direction)
{
    short ideal_direction;
    short bias;
    short keeper_distance;
    short dir;
    short needy;
    short closest;

    ideal_direction = FindIdealDirection(Player, 1, team);
    bias = 0;
    needy = 0;

    closest = FindDistance(sprite[nearest_order[team ^ 1][0]].xpos, sprite[nearest_order[team ^ 1][0]].ypos,
            sprite[Player].xpos, sprite[Player].ypos) * sprite[Player].Shooting / 100;
    keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[position_swap_table[team ^ 1][0]].xpos,
            sprite[position_swap_table[team ^ 1][0]].ypos);

    keeper_distance /= YARD_SCALE;

    dir = abs(sprite[Player].dir - ideal_direction);
    if (dir > 128) {
        dir = 256 - dir;
    }

    if (sprite[Player].Agility < dir - 48 && goal_distance > YARD_SCALE * 15) {
        return 0;
    }
    if (goal_distance < YARD_SCALE * 24 && Direction <= 0) {
        return 1;
    }
    if (goal_distance < YARD_SCALE * 12) {
        return 1;
    }

    if (ideal_direction < 64) {
        bias = ideal_direction;
    } else if (ideal_direction > 192) {
        bias = 256 - ideal_direction;
    } else if (ideal_direction >= 64 && ideal_direction <= 128) {
        bias = 128 - ideal_direction;
    } else if (ideal_direction >= 128 && ideal_direction <= 192) {
        bias = ideal_direction - 128;
    }

    if (bias > 48) {
        if (keeper_distance <= 0) {
            keeper_distance = 1;
        }
        if (rand() % (keeper_distance * 4) == 0) {
            return 1;
        }
        if (keeper_distance < 15) {
            return 1;
        }
    } else {
        if (keeper_distance < 20) {
            return 1;
        }
    }

    if (sprite[Player].Position > 7) {
        needy++;
    }
    if (gamegoals[team] < gamegoals[team ^ 1]) {
        needy += gamegoals[team ^ 1] - gamegoals[team];
    }
    if (sprite[Player].ShootOnSight == 1) {
        needy += 2;
    }
    if (sprite[Player].GoalsScored) {
        needy += sprite[Player].GoalsScored;
    }

    if (goal_distance / YARD_SCALE > 35) {
        return 0;
    }

    if (bias < 32) {
        bias /= 4;
    }
    if (closest > YARD_SCALE * 5) {
        goal_distance += closest;
    }

    if (team == which_way) {
        if (sprite_ypos > last_defender[team ^ 1]) {
            goal_distance *= 2;
        }
    } else if (sprite_ypos < last_defender[team ^ 1]) {
        goal_distance *= 2;
    }

    return rand() % 50 <= sprite[Player].Shooting + needy * 5 - bias - goal_distance / 10;
}

/*
================
SetUpSPFKTactics

Moves the places of the players for a free kick near the penalty area 100 units in from its sides, and 100 units towards the goal if they are
well on that half of the pitch but behind the ball. The keepers, the wall and the player who takes the free kick keep theirs.
================
*/
void SetUpSPFKTactics(short Player)
{
    short loop;

    for (loop = 0; loop < 32; loop++) {
        if (loop == position_swap_table[0][0] || loop == position_swap_table[1][0]) {
            continue;
        }
        if (loop == Player) {
            continue;
        }
        if (sprite[loop].disabled) {
            continue;
        }
        if (sprite[loop].action == ACTION_PLAYER_SPFK_WALL) {
            continue;
        }

        if (sprite[loop].targetx > PENALTY_AREA_RIGHT - 100) {
            sprite[loop].targetx -= 100;
        }
        if (sprite[loop].targetx < PENALTY_AREA_LEFT + 100) {
            sprite[loop].targetx += 100;
        }

        if (freekick_y > CENTRELINE_Y) {
            if (sprite[loop].targety < CENTRELINE_Y + 100) {
                continue;
            }
            if (sprite[loop].targety < freekick_y) {
                sprite[loop].targety += 100;
            }
        } else {
            if (sprite[loop].targety > CENTRELINE_Y - 100) {
                continue;
            }
            if (sprite[loop].targety > freekick_y) {
                sprite[loop].targety -= 100;
            }
        }

        if (sprite[loop].targety < GOALLINE_TOP) {
            sprite[loop].targety = GOALLINE_TOP + 64;
        }
        if (sprite[loop].targety > GOALLINE_BOTTOM) {
            sprite[loop].targety = GOALLINE_TOP - 64;    // BUG: this should be GOALLINE_BOTTOM - 64
        }
    }
}

/*
================
SetUpSPFK

Aims a free kick straight at the goal: past the side of the wall that leaves the larger part of the goal open, up to 20 units inside
the post there. If neither side is open the ball goes to the middle.
================
*/
void SetUpSPFK(short Player)
{
    short TargetY;
    short angletoright;
    short aimangleleftwall;
    short loop;
    short leftwallx;
    short leftwally;
    short rightwallx;
    short rightwally;
    short angletoleft;          // our name
    short aimanglerightwall;    // our name

    leftwallx = 10000;
    rightwallx = 0;

    for (loop = 0; loop < 32; loop++) {
        if (sprite[loop].action == ACTION_PLAYER_SPFK_WALL) {
            if (sprite[loop].targetx < leftwallx) {
                leftwallx = sprite[loop].targetx;
                leftwally = sprite[loop].targety;
            }
            if (sprite[loop].targetx > rightwallx) {
                rightwallx = sprite[loop].targetx;
                rightwally = sprite[loop].targety;
            }
        }
    }

    if (team == which_way) {
        TargetY = GOALLINE_BOTTOM + 5;
    } else {
        TargetY = GOALLINE_TOP - 5;
    }

    angletoleft = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT - 5, TargetY);
    angletoright = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT + 5, TargetY);
    aimangleleftwall = FindDirection256(sprite_xpos, sprite_ypos, leftwallx, leftwally);
    aimanglerightwall = FindDirection256(sprite_xpos, sprite_ypos, rightwallx, rightwally);

    aimangleleftwall -= angletoleft;
    angletoright -= aimanglerightwall;

    if (aimangleleftwall < 0 && angletoright < 0) {
        shot_destx = CENTRELINE_X;
        shot_desty = TargetY;
    } else if (aimangleleftwall > angletoright) {
        shot_destx = GOALPOST_LEFT - rand() % 20;
        shot_desty = TargetY;
    } else {
        shot_destx = GOALPOST_RIGHT + rand() % 20;
        shot_desty = TargetY;
    }
}

/*
================
FindNearestToPoint

The player of the team at work whose place in the formation is nearest to a point; 0 if there is none. The goalkeeper,
void_player and those who are busy or out of the game don't count.
================
*/
short FindNearestToPoint(short coord_x, short coord_y, short void_player)
{
    short distance;
    short player;
    short found;
    short p;       // our name
    short dist;    // our name

    found = 0;
    distance = 0x7FFF;

    for (player = 1; player < 11; player++) {
        p = position_swap_table[team][player];
        if (p != void_player) {
            if (sprite[p].action <= ACTION_PLAYER_DOUBLE_DRIBBLE && sprite[p].disabled == 0) {
                dist = FindDistance(sprite[p].targetx, sprite[p].targety, coord_x, coord_y);
                if (dist <= distance) {
                    distance = dist;
                    found = p;
                }
            }
        }
    }

    return found;
}

/*
================
Register_Player

Notes the time of the match when a player comes on; a second call notes the time when he goes off
================
*/
void Register_Player(short Player)
{
    if (sprite[Player].TimeOn == 0 && game_counter) {
        sprite[Player].TimeOn = game_counter;
    } else if (game_counter) {
        sprite[Player].TimeOff = game_counter;
    }
}

/*
================
AddFatigue

Now and then makes the players weaker, those with little stamina first: they lose some of their abilities, and a light injury can pass.
The score changes the mood of a player with little spirit. In the team that is behind he loses spirit and gets aggressive if his captain
is no good leader; in the team that leads a good captain gives him spirit and makes him calmer.
================
*/
void AddFatigue(void)
{
    short player;

    for (player = 0; player < 32; player++) {
        if (!sprite[player].disabled && rand() % 200 > sprite[player].Stamina) {
            if (sprite[player].Fatigue < sprite[player].Pace / 3) {
                if (rand() % 200 < sprite[player].Resilience && game_status == 0) {
                    if (sprite[player].Injured == 1) {
                        sprite[player].Injured = 0;
                    }
                }
                if (player != position_swap_table[0][0] && player != position_swap_table[1][0] && rand() % 8 == 0) {
                    sprite[player].Fatigue++;
                }
                if (sprite[player].Pace > 2) {
                    sprite[player].Pace--;
                }
                if (sprite[player].Power > 2) {
                    sprite[player].Power--;
                }
                if (sprite[player].Agility > 2) {
                    sprite[player].Agility--;
                }
                if (sprite[player].Stamina > 2) {
                    sprite[player].Stamina--;
                }
                if (sprite[player].Spirit > 2) {
                    sprite[player].Spirit--;
                }
            }
        }

        if (!sprite[player].disabled) {
            if (rand() % 100 > GetStatMutate(player, sprite[player].Spirit / 2)) {
                if (gamegoals[player / 16] < gamegoals[(player / 16) ^ 1]) {
                    if (sprite[captain[player / 16]].disabled || rand() % 100 >= sprite[captain[player / 16]].Leadership) {
                        if (rand() % 4 == 0) {
                            if (sprite[player].Spirit > 2) {
                                sprite[player].Spirit--;
                            }
                        }
                        if (rand() % 4 == 0) {
                            if (sprite[player].Aggression < 99) {
                                sprite[player].Aggression++;
                            }
                        }
                    }
                } else if (gamegoals[player / 16] > gamegoals[(player / 16) ^ 1]) {
                    if (sprite[captain[player / 16]].disabled || rand() % 100 <= sprite[captain[player / 16]].Leadership) {
                        if (rand() % 4 == 0) {
                            if (sprite[player].Spirit < 99) {
                                sprite[player].Spirit++;
                            }
                        }
                        if (rand() % 4 == 0) {
                            if (sprite[player].Aggression > 2) {
                                sprite[player].Aggression--;
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
NewTouch

Another player than before is at the ball: his touch is counted, and the pass, set piece or cross that brought it is counted for both if it
came from his own team, or as an interception if it came from the other one
================
*/
void NewTouch(short Player)
{
    GetEnterInfo();

    if (player_last_touch != Player && game_status == 0 && ball_with_keeper == 0 && ball_with_player == 0) {
        ClrRunIntelligence(Player / 16, Player);
        sprite[Player].bdist = 0;
        sprite[Player].realdist = 0;
        sprite[Player].Touches++;

        if ((player_that_passed == player_last_touch && player_passed_to == Player) ||
                (player_that_passed >= 0 && player_passed_to == player_last_touch)) {
            sprite[player_that_passed].CompletedPasses++;
            if (pass_style == 0) {
                sprite[player_that_passed].PassesToComplete[sprite[Player].Shirt - 1]++;
            } else {
                sprite[player_that_passed].PassesToSpaceComplete++;
            }
            sprite[Player].PassesReceived++;
            player_that_passed = -1;
        } else if ((player_that_deadball == player_last_touch && player_deadball_to == Player) ||
                (player_that_deadball > 0 && player_deadball_to == player_last_touch)) {
            sprite[player_that_deadball].KeyActions[KEY_PASS]++;
            sprite[Player].CrossesReceivedSetPiece++;
            player_that_deadball = -1;
        } else if ((player_that_crossed == player_last_touch && player_crossed_to == Player) ||
                (player_that_crossed > 0 && player_crossed_to == player_last_touch)) {
            sprite[player_that_crossed].KeyActions[KEY_CROSS]++;
            sprite[Player].CrossesReceivedOpenPlay++;
            player_that_crossed = -1;
        } else if (player_that_deadball != -1 && player_deadball_to != Player && player_that_deadball / 16 != Player / 16) {
            CheckForKeyInterception(Player);
            sprite[Player].Interceptions++;
            player_that_deadball = -1;
        } else if (player_that_crossed != -1 && player_crossed_to != Player && player_that_crossed / 16 != Player / 16) {
            CheckForKeyInterception(Player);
            sprite[Player].Interceptions++;
            player_that_crossed = -1;
        } else if (player_that_passed != -1 && player_passed_to != Player && player_that_passed / 16 != Player / 16) {
            CheckForKeyInterception(Player);
            sprite[Player].Interceptions++;
            player_that_passed = -1;
        }

        if (player_that_shot != -1 && Player != position_swap_table[0][0] && Player != position_swap_table[1][0] &&
                player_that_shot != Player) {
            player_that_shot = -1;
        }

        PreviousTouch = player_last_touch;
        player_last_touch = Player;
    }
}

/*
================
CheckForKeyTackle

Counts a tackle in the own penalty area among the key actions of a player, and tells whether it was one
================
*/
short CheckForKeyTackle(short Player)
{
    if (team != which_way) {
        if (sprite_ypos > PENALTY_AREA_BOTTOM && sprite_xpos > PENALTY_AREA_LEFT && sprite_xpos < PENALTY_AREA_RIGHT) {
            sprite[Player].KeyActions[KEY_TACKLE]++;
            return 1;
        }
    } else {
        if (sprite_ypos < PENALTY_AREA_TOP && sprite_xpos > PENALTY_AREA_LEFT && sprite_xpos < PENALTY_AREA_RIGHT) {
            sprite[Player].KeyActions[KEY_TACKLE]++;
            return 1;
        }
    }
    return 0;
}

/*
================
CheckForKeyInterception

Counts an interception in the own penalty area among the key actions of a player, and tells whether it was one
================
*/
short CheckForKeyInterception(short Player)
{
    if (team != which_way) {
        if (sprite_ypos > PENALTY_AREA_BOTTOM && sprite_xpos > PENALTY_AREA_LEFT && sprite_xpos < PENALTY_AREA_RIGHT) {
            sprite[Player].KeyActions[KEY_INTERCEPTION]++;
            return 1;
        }
    } else {
        if (sprite_ypos < PENALTY_AREA_TOP && sprite_xpos > PENALTY_AREA_LEFT && sprite_xpos < PENALTY_AREA_RIGHT) {
            sprite[Player].KeyActions[KEY_INTERCEPTION]++;
            return 1;
        }
    }
    return 0;
}

/*
================
CheckForKeyClearance

Counts a clearance in the own penalty area, with the opponent who is played near, among the key actions of a player, and tells whether it
was one
================
*/
short CheckForKeyClearance(short Player)
{
    if (sprite[controlled_player[(Player / 16) ^ 1]].realdist < 72) {
        if (Player / 16 != which_way) {
            if (sprite[Player].ypos > PENALTY_AREA_BOTTOM && sprite[Player].xpos > PENALTY_AREA_LEFT &&
                    sprite[Player].xpos < PENALTY_AREA_RIGHT) {
                sprite[Player].KeyActions[KEY_CLEARANCE]++;
                return 1;
            }
        } else {
            if (sprite[Player].ypos < PENALTY_AREA_TOP && sprite[Player].xpos > PENALTY_AREA_LEFT &&
                    sprite[Player].xpos < PENALTY_AREA_RIGHT) {
                sprite[Player].KeyActions[KEY_CLEARANCE]++;
                return 1;
            }
        }
    }
    return 0;
}

/*
================
GetStatMutate

Gives the ability of a player as it is at the place that the tactics give him: if he isn't good in the middle, or on the left or right side
of the pitch, chance decides whether he has only a part of it
================
*/
short GetStatMutate(short Player, short Stat)
{
    short side;
    short pos;
    short Team;

    Team = Player / 16;
    pos = GetPosInSwapTable(Player, Team);    // called without a prototype
    if (Team == 0) {
        side = InGameTactics[0][pos].HoldX;
    } else {
        side = InGameTactics[Team][pos].HoldX;
    }

    if (side >= 4 && side <= 11) {
        if (rand() % 3 >= sprite[Player].CentreLogic) {
            return Stat / (6 - sprite[Player].CentreLogic) + 1;
        }
    } else if (side < 4) {
        if (rand() % 3 >= sprite[Player].LeftLogic) {
            return Stat / (6 - sprite[Player].LeftLogic) + 1;
        }
    } else if (side > 11) {
        if (rand() % 3 >= sprite[Player].RightLogic) {
            return Stat / (6 - sprite[Player].RightLogic) + 1;
        }
    }
    return Stat;
}

/*
================
GetPosInSwapTable

Gives the place of a player in the line-up of his team, 0 for the keeper
================
*/
short GetPosInSwapTable(short Player, short Team)
{
    short i;

    for (i = 0; i < 11; i++) {
        if (position_swap_table[Team][i] == Player) {
            return i;
        }
    }
    ExitPrintf("Couldn't find player is swap table");
    return 0;
}

/*
================
GetRandOf

Gives a random number between Value - Stat and Value; 0 if one of the two isn't above 0
================
*/
short GetRandOf(short Stat, short Value)
{
    if (Value > 0 && Stat > 0) {
        Stat = Value - rand() % (Stat + 1);
        rand();
        return Stat;
    }
    return 0;
}

/*
================
SetUpShortCorner

Sends a player to the corner for a short one: of the ten who are nearest to the ball the one who shoots and heads worst, but not the
kicker and not the keeper
================
*/
void SetUpShortCorner(short Kicker)
{
    short cornerteam;
    short players;
    short best;
    short best_value;

    cornerteam = Kicker / 16;
    best = -1;
    best_value = 200;

    for (players = 0; players < 10; players++) {
        if (!sprite[nearest_order[cornerteam][players]].disabled) {
            if (nearest_order[cornerteam][players] != Kicker) {
                if (nearest_order[cornerteam][players] != position_swap_table[cornerteam][0]) {
                    if (sprite[nearest_order[cornerteam][players]].Shooting + sprite[nearest_order[cornerteam][players]].Heading <
                            best_value) {
                        best = nearest_order[cornerteam][players];
                        best_value = sprite[best].Shooting + sprite[best].Heading;
                    }
                }
            }
        }
    }

    if (best >= 0) {
        NewAction(best, ACTION_PLAYER_RUN_SHORT);
        if (corner_x < CENTRELINE_X) {
            sprite[best].targetx = TOUCHLINE_LEFT + 32;
        } else {
            sprite[best].targetx = TOUCHLINE_RIGHT - 32;
        }
        if (corner_y < CENTRELINE_Y) {
            sprite[best].targety = GOALLINE_TOP + 96;
        } else {
            sprite[best].targety = GOALLINE_BOTTOM - 96;
        }
    }
}

/*
================
SetUpCornerDefence

Sends three players of the team that defends a corner to their places, each time the nearest one: to both posts, and to a place between the
corner and the penalty area
================
*/
void SetUpCornerDefence(short DefenceTeam)
{
    short found;

    team = DefenceTeam;

    if (corner_y < CENTRELINE_Y) {
        found = FindNearestToPoint(GOALPOST_LEFT, GOALLINE_TOP, -1);
        NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
        sprite[found].targetx = GOALPOST_LEFT;
        sprite[found].targety = GOALLINE_TOP + 10;
    } else {
        found = FindNearestToPoint(GOALPOST_LEFT, GOALLINE_BOTTOM, -1);
        NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
        sprite[found].targetx = GOALPOST_LEFT;
        sprite[found].targety = GOALLINE_BOTTOM - 10;
    }

    if (corner_y < CENTRELINE_Y) {
        found = FindNearestToPoint(GOALPOST_RIGHT, GOALLINE_TOP, -1);
        NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
        sprite[found].targetx = GOALPOST_RIGHT;
        sprite[found].targety = GOALLINE_TOP + 10;
    } else {
        found = FindNearestToPoint(GOALPOST_RIGHT, GOALLINE_BOTTOM, -1);
        NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
        sprite[found].targetx = GOALPOST_RIGHT;
        sprite[found].targety = GOALLINE_BOTTOM - 10;
    }

    if (corner_y < CENTRELINE_Y) {
        if (corner_x < CENTRELINE_X) {
            found = FindNearestToPoint(PENALTY_AREA_LEFT, GOALLINE_TOP, -1);
            NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
            sprite[found].targetx = PENALTY_AREA_LEFT - YARD_SCALE * 5;
            sprite[found].targety = GOALLINE_TOP + YARD_SCALE * 3;
        } else {
            found = FindNearestToPoint(PENALTY_AREA_RIGHT, GOALLINE_TOP, -1);
            NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
            sprite[found].targetx = PENALTY_AREA_RIGHT + YARD_SCALE * 5;
            sprite[found].targety = GOALLINE_TOP + YARD_SCALE * 3;
        }
    } else {
        if (corner_x < CENTRELINE_X) {
            found = FindNearestToPoint(PENALTY_AREA_LEFT, GOALLINE_BOTTOM, -1);
            NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
            sprite[found].targetx = PENALTY_AREA_LEFT - YARD_SCALE * 5;
            sprite[found].targety = GOALLINE_BOTTOM - YARD_SCALE * 3;
        } else {
            found = FindNearestToPoint(PENALTY_AREA_RIGHT, GOALLINE_BOTTOM, -1);
            NewAction(found, ACTION_PLAYER_CORNER_DEFEND);
            sprite[found].targetx = PENALTY_AREA_RIGHT + YARD_SCALE * 5;
            sprite[found].targety = GOALLINE_BOTTOM - YARD_SCALE * 3;
        }
    }
}

/*
================
StayOn

Tells whether a player who runs on in his direction for a number of frames leaves the pitch
================
*/
short StayOn(short Player, short Frames)
{
    short space;
    short tempx;
    short tempy;

    AngleToCoords(sprite[Player].dir, 2, 256);
    tempx = MoveX * Frames;
    tempy = -MoveY * Frames;

    if (sprite_xpos + tempx < TOUCHLINE_LEFT) {
        space = 1;
    } else if (sprite_xpos + tempx > TOUCHLINE_RIGHT) {
        space = 1;
    } else if (sprite_ypos + tempy < GOALLINE_TOP) {
        space = 1;
    } else {
        space = sprite_ypos + tempy > GOALLINE_BOTTOM;
    }
    return space;
}

/*
================
SetUpNewBackHeel

Lets a player turn round with the ball: he plays it 50 units behind himself, and it is a pass to nobody
================
*/
void SetUpNewBackHeel(short Player)
{
    NewAction(Player, ACTION_PLAYER_DRIBBLE_TURN4);
    pass_to = -1;
    AngleToCoords((sprite[Player].dir + 128) & 0xFF, 50, 256);
    pass_destx = sprite_xpos + MoveX;
    pass_desty = sprite_ypos - MoveY;
}

/*
================
ActivateImpetus

Something happened that gives the team new heart which attacks the goal on the side of the ball: its impetus grows and that of the
other team gets smaller. With 6, a goal, it is the other way round if the team that let it in is one goal behind now.
================
*/
void ActivateImpetus(short Impetus)
{
    GetEnterInfo();

    if (sprite[35].ypos < CENTRELINE_Y) {
        if (which_way == 0) {
            if (gamegoals[0] + 1 == gamegoals[1] && Impetus == 6) {
                team_impetus[0] = 12;
                team_impetus[1] = 0;
            } else {
                team_impetus[0] -= Impetus * 2;
                team_impetus[1] += Impetus;
            }
        } else {
            if (gamegoals[1] + 1 == gamegoals[0] && Impetus == 6) {
                team_impetus[0] = 0;
                team_impetus[1] = 12;
            } else {
                team_impetus[0] += Impetus;
                team_impetus[1] -= Impetus * 2;
            }
        }
    } else {
        if (which_way) {
            if (gamegoals[0] + 1 == gamegoals[1] && Impetus == 6) {
                team_impetus[0] = 12;
                team_impetus[1] = 0;
            } else {
                team_impetus[0] -= Impetus * 2;
                team_impetus[1] += Impetus;
            }
        } else {
            if (gamegoals[1] + 1 == gamegoals[0] && Impetus == 6) {
                team_impetus[0] = 0;
                team_impetus[1] = 12;
            } else {
                team_impetus[0] += Impetus;
                team_impetus[1] -= Impetus * 2;
            }
        }
    }

    if (team_impetus[0] < 0) {
        team_impetus[0] = 0;
    }
    if (team_impetus[1] < 0) {
        team_impetus[1] = 0;
    }
}

/*
================
CurlIntelligence

Gives a shot its curl: the nearer the goal, the more. A good player bends the ball from the side of Xtarget to the middle; otherwise
chance may bend it the wrong way or anyhow. An Xtarget below 0 leaves it to chance.
================
*/
void CurlIntelligence(short Player, short Xtarget)
{
    short temp;
    short curl_value;

    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    FindGoalDistance(Player, Player / 16);
    curl_value = goal_distance / YARD_SCALE;
    curl_value -= 20;
    curl_value = 30 - curl_value;
    if (curl_value <= 0) {
        curl_value = 1;
    }
    curl_value *= 125;

    if (rand() % 300 < sprite[Player].Shooting + sprite[Player].Intelligence + sprite[Player].Composure && Xtarget >= 0) {
        if (Xtarget < CENTRELINE_X) {
            curl_x = curl_value + 7000;
        } else {
            curl_x = -(curl_value + 7000);
        }
    } else {
        temp = rand() % 3;
        if (temp == 0 && Xtarget >= 0) {
            if (Xtarget < CENTRELINE_X) {
                curl_x = -(curl_value + 7000);
            } else {
                curl_x = curl_value + 7000;
            }
        } else if (temp == 1) {
            curl_x = rand() % (curl_value * 2 + 14000);
            curl_x -= curl_value + 7000;
        }

        temp = rand() % 8000;
        temp -= 4000;
        curl_y = temp;
        curl_z = rand() % 4000 * 10 - 20000;
    }
    curl_timer = rand() % 25 + 10;
}

/*
================
FindFeedArea

Works out the place to which a player is to play the ball, from the field that the tactics give him: the pitch has 15 fields across and 18
along
================
*/
void FindFeedArea(short Player, short Team)
{
    short across;    // our name
    short along;     // our name
    short place;     // our name

    across = sprite[Player].FeedAreaX;
    along = sprite[Player].FeedAreaY;

    place = PITCH_LENGTH / 18;
    place *= along;
    FeedAreaY = place;

    place = PITCH_WIDTH / 15;
    place *= across;
    FeedAreaX = place;

    if (Team != which_way) {
        FeedAreaY = PITCH_LENGTH - FeedAreaY;
        FeedAreaX = PITCH_WIDTH - FeedAreaX;
    }
    FeedAreaY += GOALLINE_TOP;
    FeedAreaX += TOUCHLINE_LEFT;
}

/*
================
ControlCheck

Gives a team whose controlled player isn't set (255) the player who is nearest to the ball
================
*/
void ControlCheck(short side)
{
    if (controlled_player[side] == 255) {
        controlled_player[side] = nearest_order[side][0];
    }
}

/*
================
StoreGameEvent

Enters an event of the match, a goal or a card for example, with its minute into the list that the manager's part of the game gets, and
ends the list behind it
================
*/
void StoreGameEvent(short Type, short Side, short Player, short Data)
{
    ExitGameInfoT *Info;

    Info = GetExitInfo();
    Info->GameEvents[RecordGameEvent].EventType = Type;
    Info->GameEvents[RecordGameEvent].MatchPortion = match_portion;
    Info->GameEvents[RecordGameEvent].Time = GetTimeSeconds() / 60;
    Info->GameEvents[RecordGameEvent].Team = Side;
    Info->GameEvents[RecordGameEvent].Player = Player;
    Info->GameEvents[RecordGameEvent].Data = Data;
    RecordGameEvent++;
    Info->GameEvents[RecordGameEvent].EventType = GAME_EVENT_NULL;
}

/*
================
PlayerActive

Tells whether a player can act at the moment: some actions never let him, and some only until he has struck the ball
================
*/
short PlayerActive(short Player)
{
    if (ActionData[sprite[Player].action].Active == 0) {
        return 0;
    }
    if (ActionData[sprite[Player].action].Active == 2 && sprite[Player].Struck) {
        return 0;
    }
    return 1;
}

/*
================
GetPanicDir

Chooses the direction in which a player under pressure clears the ball: to the left, to the right or up the pitch, whichever is nearest to
the way he looks. With nobody near he takes the ideal direction.
================
*/
short GetPanicDir(short Player)
{
    short ideal_direction;
    short left;
    short centre;
    short right;

    if (sprite[nearest_order[(Player / 16) ^ 1][0]].realdist < 148 - sprite[Player].Tackling) {
        left = FindDirection256(sprite_xpos, sprite_ypos, TOUCHLINE_LEFT, sprite_ypos);
        right = FindDirection256(sprite_xpos, sprite_ypos, TOUCHLINE_RIGHT, sprite_ypos);
        if (possession == which_way) {
            centre = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
        } else {
            centre = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
        }

        ideal_direction = sprite[Player].dir;
        left = abs(left - ideal_direction);
        if (left > 128) {
            left = 256 - left;
        }
        right = abs(right - ideal_direction);
        if (right > 128) {
            right = 256 - right;
        }
        centre = abs(centre - ideal_direction);
        if (centre > 128) {
            centre = 256 - centre;
        }

        if (left < right || left < centre) {
            ideal_direction = FindDirection256(sprite_xpos, sprite_ypos, TOUCHLINE_LEFT, sprite_ypos);
        } else if (centre < right || centre < left) {
            if (possession == which_way) {
                ideal_direction = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
            } else {
                ideal_direction = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
            }
        } else {
            ideal_direction = FindDirection256(sprite_xpos, sprite_ypos, TOUCHLINE_RIGHT, sprite_ypos);
        }
    } else {
        ideal_direction = FindIdealDirection(Player, 0, team);
    }
    return ideal_direction;
}

/*
================
LogPass

Counts a pass of a player's team in the ten minutes of the match in which it happens; the last field takes all from the 110th minute on
================
*/
void LogPass(short Player)
{
    short Team;    // our name
    short Time;    // our name

    Team = Player / 16;
    Time = GetTimeSeconds() / 60;
    Time /= 10;
    if (Time > 10) {
        Time = 11;
    }
    PassMinutes[Team][Time]++;
}

/*
================
LogShot

Counts a shot of a player's team in the ten minutes of the match in which it happens; the last field takes all from the 110th minute on
================
*/
void LogShot(short Player)
{
    short Team;    // our name
    short Time;    // our name

    Team = Player / 16;
    Time = GetTimeSeconds() / 60;
    Time /= 10;
    if (Time > 10) {
        Time = 11;
    }
    ShotMinutes[Team][Time]++;
}

/*
================
ShouldIStayOrShouldIGo

Decides whether a player runs to the ball or does Action. The nearest one of his team, the controlled one and whoever is nearer than that one
run; so do others who are near to where the ball will be, if their team hasn't got it and a goal is close. Everybody else takes up
Action.
================
*/
void ShouldIStayOrShouldIGo(short Player, short Action)
{
    short distance;
    short fromowngoal;
    short fromtheirgoal;

    distance = FindDistance(sprite[Player].xpos, sprite[Player].ypos, predicted_xpos_far, predicted_ypos_far);

    if (which_way == Player / 16) {
        fromowngoal = FindDistance(sprite[Player].xpos, sprite[Player].ypos, CENTRELINE_X, GOALLINE_TOP);
        fromtheirgoal = FindDistance(sprite[Player].xpos, sprite[Player].ypos, CENTRELINE_X, GOALLINE_BOTTOM);
    } else if (which_way == Player / 16) {    // BUG: this should be !=; as it is, the two distances aren't set for the other team
        fromtheirgoal = FindDistance(sprite[Player].xpos, sprite[Player].ypos, CENTRELINE_X, GOALLINE_TOP);
        fromowngoal = FindDistance(sprite[Player].xpos, sprite[Player].ypos, CENTRELINE_X, GOALLINE_BOTTOM);
    }

    if (Player == nearest_order[Player / 16][0] || Player == controlled_player[Player / 16] ||
            distance < sprite[controlled_player[Player / 16]].realdist) {
        if (sprite[Player].action != ACTION_PLAYER_RUNNING_TO_BALL) {
            NewAction(Player, ACTION_PLAYER_RUNNING_TO_BALL);
        }
        return;
    }

    if (distance < YARD_SCALE * 10 + sprite[Player].Spirit) {
        if (player_with_ball != -1 && player_with_ball / 16 == Player / 16) {
            if (sprite[Player].action != Action) {
                NewAction(Player, Action);
            }
            return;
        }
        if (player_last_touch / 16 == Player / 16 && sprite[player_last_touch].kicked) {
            if (sprite[Player].action != Action) {
                NewAction(Player, Action);
            }
            return;
        }
        if (fromowngoal < distance * 3 || fromtheirgoal < distance * 3) {
            if (sprite[Player].action != ACTION_PLAYER_RUNNING_TO_BALL) {
                NewAction(Player, ACTION_PLAYER_RUNNING_TO_BALL);
            }
            return;
        }
    }

    if (sprite[Player].action != Action) {
        NewAction(Player, Action);
    }
}
