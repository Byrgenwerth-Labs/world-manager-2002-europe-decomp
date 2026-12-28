// animator.c -- advancing player and ball animations during a match

#include "common.h"

/*
================
AnimationLoop

Goes on by Speed frames in a player's animation. At its end it starts again at the frame Loop.
================
*/
void AnimationLoop(short Player, short Motion, short Speed, short Loop)
{
    sprite[Player].MotionNum = Motion;
    sprite[Player].frame += Speed;
    if (sprite[Player].frame >= ReturnNumMotionFrames(Motion)) {
        sprite[Player].frame = Loop;
    }
    sprite[Player].MotionDir = (sprite[Player].dir + 64) & 0xFF;
    sprite[Player].MotionFrame = sprite[Player].frame;
}

/*
================
AnimationLoopReverse

The same as AnimationLoop() for a player who moves backwards: his body is turned the other way
================
*/
void AnimationLoopReverse(short Player, short Motion, short Speed, short Loop)
{
    sprite[Player].MotionNum = Motion;
    sprite[Player].frame += Speed;
    if (sprite[Player].frame >= ReturnNumMotionFrames(Motion)) {
        sprite[Player].frame = Loop;
    }
    sprite[Player].MotionDir = (sprite[Player].dir - 64) & 0xFF;
    sprite[Player].MotionFrame = sprite[Player].frame;
}

/*
================
Animation

Goes on by Speed frames in a player's animation and gives back 1. At its end it starts the action Next and gives back 0.
================
*/
short Animation(short Player, short Motion, short Speed, short Next)
{
    sprite[Player].MotionNum = Motion;
    if (sprite[Player].frame + Speed >= ReturnNumMotionFrames(Motion) || sprite[Player].frame + Speed <= 0) {
        NewAction(Player, Next);
        return 0;
    }

    sprite[Player].frame += Speed;
    sprite[Player].MotionDir = (sprite[Player].dir + 64) & 0xFF;
    sprite[Player].MotionFrame = sprite[Player].frame;
    return 1;
}

/*
================
LookInDirection

Lets a player stand and turns him towards a direction by one of 256 steps, the shorter way round
================
*/
void LookInDirection(short Player, short Dir)
{
    sprite[Player].MotionNum = 0;
    sprite[Player].frame++;
    if (sprite[Player].frame >= ReturnNumMotionFrames(0)) {
        sprite[Player].frame = 0;
    }

    sprite[Player].MotionDir = (sprite[Player].dir + 64) & 0xFF;
    if (Dir != sprite[Player].dir) {
        if (sprite[Player].dir < Dir) {
            if (Dir - sprite[Player].dir < 128) {
                sprite[Player].dir++;
            } else {
                sprite[Player].dir--;
            }
        } else if (sprite[Player].dir - Dir < 128) {
            sprite[Player].dir--;
        } else {
            sprite[Player].dir++;
        }
        sprite[Player].dir &= 0xFF;
    }
    sprite[Player].MotionFrame = sprite[Player].frame;
}

/*
================
Warning

Does nothing
================
*/
void Warning(void)
{
}

/*
================
animate_ball

Turns a ball without a direction of its own to where the player who dribbles it is going, and lets it roll on the screen
================
*/
void animate_ball(void)
{
    if (ball_dir == 256) {
        if (player_last_touch >= 0) {
            if (sprite[player_last_touch].poss && sprite[player_last_touch].action == ACTION_PLAYER_DRIBBLED) {
                ball_dir = sprite[player_last_touch].dir;
            }
        }
    }

    AnimateBall();
}
