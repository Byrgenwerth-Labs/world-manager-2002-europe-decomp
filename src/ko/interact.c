// interact.c -- replay recording and playback

#include "common.h"

int ReplayStep_HoldBut = 0;
ReplayT *Replay;
ReplayHeaderT ReplayHeader;
int ReplayFrame;
int ReplayOn;
int StartReplay;
int StopReplay;
int ReplayType;
int ReplayHighLight;
int ReplayStyle;

/*
================
ReplayButtons

Chooses the next frame from the selected replay control. The step buttons move one frame per press, and when cheats are on,
stepping forward also cycles the match score. At the end, playback pauses on the last frame or stops if the controls are disabled.
================
*/
void ReplayButtons(void)
{
    static short count = 0;

    switch (ReplayType) {
    case 0:    // rewind
        ReplayFrame -= 3;
        break;

    case 1:    // step back
        if (!ReplayStep_HoldBut) {
            ReplayStep_HoldBut = 2;
            ReplayFrame--;
        }
        break;

    case 2:    // pause
        break;

    case 3:    // step forward
        if (!ReplayStep_HoldBut) {
            if (CheatsActivated) {
                count = (count + 1) % 4;

                switch (count) {
                case 0:
                    gamegoals[0] = 1;
                    gamegoals[1] = 0;
                    break;

                case 1:
                    gamegoals[0] = 0;
                    gamegoals[1] = 1;
                    break;

                case 2:
                    gamegoals[0] = 1;
                    gamegoals[1] = 1;
                    break;

                case 3:
                    gamegoals[0] = 0;
                    gamegoals[1] = 0;
                    break;
                }
            }

            ReplayStep_HoldBut = 2;
            ReplayFrame++;
        }
        break;

    case 4:    // play
        ReplayFrame++;
        break;

    case 5:    // fast forward
        ReplayFrame += 3;
        break;

    case 6:    // stop
        StopReplay = 1;
        break;
    }

    if (ReplayFrame >= ReplayHeader.OnceThrough - 1 && ReplayType != 0 && ReplayType != 1) {
        if (ReplayStyle == 4) {
            StopReplay = 1;
        } else {
            ReplayType = 2;
            ReplayFrame = ReplayHeader.OnceThrough - 1;
        }
    } else if (ReplayFrame < 0) {
        ReplayFrame = 0;
        ReplayType = 2;
    }
}

/*
================
StoreFrame

Records the players, referee and ball for one frame.
Before a replay, the game saves a separate frame so the match can resume where it left off.
================
*/
void StoreFrame(ReplayT *Frame)
{
    int x;
    short sprt;

    for (sprt = 0, x = 0; sprt < 33; sprt++) {
        if (sprite[sprt].MotionNum != -1) {
            if (x >= 23) {
                break;
            }

            Frame->PeopleSpriteReplay[x].SpriteNum = sprt;
            Frame->PeopleSpriteReplay[x].xpos = sprite[sprt].xpos;
            Frame->PeopleSpriteReplay[x].ypos = sprite[sprt].ypos;
            Frame->PeopleSpriteReplay[x].MotionNum = sprite[sprt].MotionNum;
            Frame->PeopleSpriteReplay[x].MotionFrame = sprite[sprt].MotionFrame;
            Frame->PeopleSpriteReplay[x].MotionDir = sprite[sprt].MotionDir;
            x++;
        }
    }

    // With fewer than 23 people on the pitch, sprite number 33 marks the end.
    if (x < 23) {
        Frame->PeopleSpriteReplay[x].SpriteNum = sprt;
    }

    Frame->BallSpriteReplay.xpos = sprite[35].xpos;
    Frame->BallSpriteReplay.ypos = sprite[35].ypos;
    Frame->BallHeight = zball;
    Frame->BallWithKeeper = ball_with_keeper;
    Frame->BallWithPlayer = ball_with_player;
    Frame->GameStatus = game_status;
    Frame->ScrollTarget = scroll_target;
    Frame->CrowdFrame = CrowdFrame;
    Frame->RefereeAction = sprite[32].action;
}

/*
================
GetFrame

Restores a saved frame for playback or for the return to live play. Players absent from that frame disappear from view.
================
*/
void GetFrame(ReplayT *Frame)
{
    int x;
    short sprt;

    for (x = 0; x < 33; x++) {
        sprite[x].MotionNum = -1;
    }

    for (x = 0; x < 23; x++) {
        sprt = Frame->PeopleSpriteReplay[x].SpriteNum;
        if (sprt >= 33) {
            break;
        }

        sprite[sprt].xpos = Frame->PeopleSpriteReplay[x].xpos;
        sprite[sprt].ypos = Frame->PeopleSpriteReplay[x].ypos;
        sprite[sprt].MotionNum = Frame->PeopleSpriteReplay[x].MotionNum;
        sprite[sprt].MotionFrame = Frame->PeopleSpriteReplay[x].MotionFrame;
        sprite[sprt].MotionDir = Frame->PeopleSpriteReplay[x].MotionDir;
    }

    sprite[35].xpos = Frame->BallSpriteReplay.xpos;
    sprite[35].ypos = Frame->BallSpriteReplay.ypos;
    zball = Frame->BallHeight;
    ball_with_keeper = Frame->BallWithKeeper;
    ball_with_player = Frame->BallWithPlayer;
    game_status = Frame->GameStatus;
    scroll_target = Frame->ScrollTarget;
    CrowdFrame = Frame->CrowdFrame;
    sprite[32].action = Frame->RefereeAction;
}

/*
================
Replay3D

Plays the selected frame, then applies the replay controls. ReplayFrame counts from zero at the oldest recorded frame.
At least one frame must be recorded first.
================
*/
void Replay3D(void)
{
    long Frame;    // our name

    Frame = ReplayFrame + ReplayHeader.CurrentFrame;
    Frame %= ReplayHeader.OnceThrough;

    GetFrame(&Replay[Frame]);
    ReplayButtons();
}

/*
================
SetReplay

Records one frame of play, replacing the oldest frame once the buffer is full
================
*/
void SetReplay(void)
{
    StoreFrame(&Replay[ReplayHeader.CurrentFrame]);

    // CurrentFrame wraps round the buffer, while OnceThrough counts the frames available to play.
    ReplayHeader.CurrentFrame++;
    ReplayHeader.CurrentFrame %= 400;

    if (ReplayHeader.OnceThrough < 400) {
        ReplayHeader.OnceThrough++;
    }
}

/*
================
SetupReplay

Reserves space for 400 frames and starts with an empty recording
================
*/
void SetupReplay(void)
{
    AllocateMemory((void **) &Replay, 400 * sizeof(ReplayT), MEMORY_MANUAL_FREE);
    ResetReplay();
}

/*
================
ResetReplay

Discards the recording and keeps the buffer for the next one
================
*/
void ResetReplay(void)
{
    ReplayHeader.CurrentFrame = 0;
    ReplayHeader.OnceThrough = 0;
}

/*
================
DestroyReplay

Frees the memory reserved for the replay
================
*/
void DestroyReplay(void)
{
    FreeMemory((void **) &Replay);
}
