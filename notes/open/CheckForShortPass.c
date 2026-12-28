// CheckForShortPass (ko/global98.c, 540 bytes): 0 of 135 instructions differ, but the form of one condition can't be seen
//
// OPEN: what stood in the condition "realdist > 250 + backheel". The original loads 250 into a register (1B6588) and compares it there (slt),
// which it does not do for a plain number (slti with 251), and it gives backheel a register in front of the address of sprite, as if it was used
// once more. backheel is 0 there in every case. So a sum or product of 250 and backheel stood there; which one can not be seen. The plain number
// and conditions with "backheel == 0" differ in 18 of 135 instructions, a local with the value 250, which the other functions of this kind have as
// range, in 14 to 16, one of the recorded locals in its place in 8 to 22; 250 - backheel, 250 * (backheel + 1) and 250 << backheel match, too.
/*
================
CheckForShortPass

The team mate near by, 90 to 250 away, to whom a player can pass best: the one whose direction needs the smallest turn from
where he looks. Somebody who stands behind him gets the ball by a back heel. Returns -3 if there is nobody.
================
*/
short CheckForShortPass(short Player)
{
    short ideal_direction;
    short found;
    short viability;
    short angle;
    short best;
    short mate;
    short temp;
    short backheel;

    ideal_direction = sprite[Player].dir;
    best = 256;
    found = -3;

    for (mate = 1; mate < 11; mate++) {
        temp = nearest_order[team][mate];
        backheel = 0;

        if (temp == Player) {
            continue;
        }
        if (temp == position_swap_table[team][0]) {
            continue;
        }
        // guess: that backheel stood here. Proven is that the number was only worked out when backheel was known to be 0
        if (sprite[temp].realdist > 250 + backheel) {    // guess: backheel is always 0 here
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

        if (angle > 48 && backheel == 0) {
            continue;
        }

        angle = abs(viability - ideal_direction);
        if (angle > 128) {
            angle = 256 - angle;
        }

        if (angle - 32 > sprite[Player].Passing && backheel == 0) {
            continue;
        }

        if (angle < best) {
            best = angle;
            found = temp;
        }
    }

    return found;
}
