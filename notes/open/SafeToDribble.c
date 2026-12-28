// SafeToDribble (ko/global98.c, 1768 bytes): 11 of 442 instructions differ, only in their registers
//
// OPEN: every statement and every line agree with the original. In front of the first loop the original puts "to" and the addresses of
// OppositionDist and SafeDistance into a0, a1 and a2, ours into v1, a0 and a1; the registers that the compiler hands out in turn for values from
// the stack are one step further there. So something in front of line 1419 needed one more of them, and it left no instruction: lines 1412 to 1418
// have none. The local twist is recorded in v0 in the original and vanishes in ours, so its use is a guess, too. Tried, about 45 forms: twist in
// eleven places (the limit of the angle, the result of FindDistance and of FindDirection256, test / 16, the distance that a player overlooks, the
// parameters), the limit in the condition or in front of the loop (52), to as from + 16 (25), PowerDist in two or three steps (33), a while loop
// (187), the two stores of a player who is out of the game exchanged (15), copies of the locals in the lines without code, and the function behind
// others.
/*
================
SafeToDribble

Which way a player with the ball had better go. For each of 16 directions, beginning with Direction, it finds how far the
nearest opponent or line on that side is; dir_choice prefers those near to Direction. Leaves in Distance how good the best one is
and returns it, or -1 if there is none. Players who dribble well see fewer opponents as a danger.
================
*/
short SafeToDribble(short Player, short Direction, short *Distance)
{
    short from;
    short to;
    short check;
    short angle;
    short test;
    short bad;
    short AngleToPlayer[32];
    short OppositionDist[32];
    short tempx;
    short tempy;
    short twist;
    short temp;
    short SafeDistance[16];
    short best;
    short best_direction;
    short CheckDist;
    short PowerDist;

    from = (Player / 16 ^ 1) * 16;
    to = (Player / 16 ^ 1) * 16 + 16;

    CheckDist = 10000 / (sprite[Player].Dribble + 1);
    PowerDist = CheckDist * 75 / 100;

    if (sprite[Player].ShootOnSight) {
        CheckDist = CheckDist * 9 / 10;
    }
    if (sprite[Player].GoalsScored == 2) {
        CheckDist = CheckDist * 8 / 10;
    }

    for (check = from; check < to; check++) {
        if (sprite[check].disabled) {
            OppositionDist[check] = 10000;
            AngleToPlayer[check] = 0;
        } else {
            tempx = sprite[check].xpos;
            tempy = sprite[check].ypos;

            if (FindDistance(sprite_xpos, sprite_ypos, tempx, tempy) > sprite[Player].Intelligence + 75) {
                AngleToCoords(sprite[check].dir, (sprite[Player].Intelligence + 75) / 2, 256);
                tempx += MoveX;
                tempy -= MoveY;
            }

            AngleToPlayer[check] = FindDirection256(sprite_xpos, sprite_ypos, tempx, tempy);
            OppositionDist[check] = FindDistance(sprite_xpos, sprite_ypos, tempx, tempy);

            if (check == position_swap_table[0][0] || check == position_swap_table[1][0]) {
                OppositionDist[check] *= 10;
            }
        }
    }

    for (test = 0; test < 256; test += 16) {
        angle = (test + Direction) & 0xFF;
        bad = 0;
        SafeDistance[test / 16] = 10000;

        AngleToCoords(angle, PowerDist, 256);
        if (sprite[Player].xpos + MoveX > TOUCHLINE_RIGHT || sprite[Player].xpos + MoveX < TOUCHLINE_LEFT ||
                sprite[Player].ypos - MoveY > GOALLINE_BOTTOM || sprite[Player].ypos - MoveY < GOALLINE_TOP) {
            bad = 1;
        }

        if (bad) {
            SafeDistance[test / 16] = 0;
        } else {
            for (check = from; check < to; check++) {
                temp = abs(AngleToPlayer[check] - angle);
                if (temp > 128) {
                    temp = 256 - temp;
                }

                twist = CheckDist / 8;
                if (temp <= twist) {
                    if (OppositionDist[check] < SafeDistance[test / 16]) {
                        SafeDistance[test / 16] = OppositionDist[check];
                    }
                }
            }

            if (angle < 48 || angle > 208) {
                if (sprite[Player].ypos - GOALLINE_TOP < SafeDistance[test / 16] && sprite[Player].ypos - GOALLINE_TOP < CheckDist) {
                    SafeDistance[test / 16] = sprite[Player].ypos - GOALLINE_TOP;
                }
            } else if (angle > 80 && angle < 176) {
                if (GOALLINE_BOTTOM - sprite[Player].ypos < SafeDistance[test / 16] && GOALLINE_BOTTOM - sprite[Player].ypos < CheckDist) {
                    SafeDistance[test / 16] = GOALLINE_BOTTOM - sprite[Player].ypos;
                }
            }

            if (angle > 16 && angle < 112) {
                if (TOUCHLINE_RIGHT - sprite[Player].xpos < SafeDistance[test / 16] && TOUCHLINE_RIGHT - sprite[Player].xpos < CheckDist) {
                    SafeDistance[test / 16] = TOUCHLINE_RIGHT - sprite[Player].xpos;
                }
            } else if (angle > 144 && angle < 240) {
                if (sprite[Player].xpos - TOUCHLINE_LEFT < SafeDistance[test / 16] && sprite[Player].xpos - TOUCHLINE_LEFT < CheckDist) {
                    SafeDistance[test / 16] = sprite[Player].xpos - TOUCHLINE_LEFT;
                }
            }

            if (SafeDistance[0] == 10000) {
                break;
            }
        }
    }

    best = 0;
    best_direction = -1;

    for (test = 0; test < 16; test++) {
        temp = SafeDistance[test] * dir_choice[test] / 100;
        if (temp > best) {
            best = temp;
            best_direction = (Direction + test * 16) & 0xFF;
        }
    }

    *Distance = best;

    return best_direction;
}
