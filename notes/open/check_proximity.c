// check_proximity (ko/global.c, 148 bytes): 0 of 37 instructions differ, but what stood in front of two of its `return -1;` can't be seen
//
// OPEN: with the plain returns alone 24 of 37 instructions differ, with `targetx <= zone` and an `else` around the second half 20. The original
// keeps both distances in the registers of their parameters (1A3440, 1A3464), and it doesn't make one conditional move of the last two returns.
// The compiler does that when targetx is named once more behind the second comparison, in a statement that leaves no code. The lines fit: 255
// `if`, 260 the next statement, 261 `if`, 264 `return -1;`, 266 `return 0;`, so each block has a line in front of its `return -1;`. What stood
// there can't be seen: `targetx = 0;` in the second block alone, `targetx = 0;` or `max_height = targetx;` in front of `return 0;`, and `targetx
// = 0; return targetx;` at the end match as well. The same with targety alone gives 10 of 37, with a local 14 or 24, with `return targetx;` in
// both blocks 10, one `if` with `||` 20, tests in another order 14 to 25. World Challenge doesn't have the function.
/*
================
check_proximity

Tells whether the player or official who is moved just now has reached a place, up to zone away in each direction, with the ball not above
max_height: 0 if so, otherwise -1
================
*/
short check_proximity(short targetx, short targety, short zone, short max_height)
{
    if (zball <= max_height) {
        targetx = abs(targetx - sprite_xpos);
        if (targetx > zone) {
            targetx = 0;    // guess: nothing reads it
            return -1;
        }

        targety = abs(targety - sprite_ypos);
        if (targety > zone) {
            targetx = 0;    // guess: the same
            return -1;
        }

        return 0;
    }

    return -1;
}
