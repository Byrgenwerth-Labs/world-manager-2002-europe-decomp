// ps2_pad.c -- buttons, analogue sticks, vibration and connection checks for both pads

#include "common.h"

static int DirectionReading256(void);
static int DirectionReading(void);
static int ControllerConnectionCheckInternal(int port, int *port1);
int Actuators[2] = { 0 };
u_int paddata;
u_int paddata2;
int analogue_direction;
int analogue_direction2;
int analogue_direction256;
int analogue_direction2562;
int large_left_motor[2];
int small_right_motor[2];
static u_char rdata[32];
static u_long128 pad_dma_buf[16];
static u_long128 pad_dma_buf2[16];
static unsigned char act_direct[6];
static unsigned char act_align[6];
float Zoo;

static int DisconnectionCountdown[];

/*
================
PadInit

Opens both pad ports and prepares the settings for the two vibration motors
================
*/
void PadInit(void)
{
    int i;

    scePadInit(0);
    scePadPortOpen(0, 0, pad_dma_buf);
    scePadPortOpen(1, 0, pad_dma_buf2);

    act_align[0] = 0;
    act_align[1] = 1;
    for (i = 2; i < 6; i++) {
        act_align[i] = 0xFF;
    }
}

/*
================
DirectionReading256

The left stick's direction in 256 steps clockwise from up, or -1 when it is centred
================
*/
static int DirectionReading256(void)
{
    int x;
    int y;
    int ret;

    if (rdata[6] < 64 || rdata[6] > 192 || rdata[7] < 64 || rdata[7] > 192) {
        x = rdata[6];
        y = rdata[7];
    } else if (rdata[6] < 64 || rdata[6] > 192 || rdata[7] < 64 || rdata[7] > 192) {
        // BUG: the test is for the left stick again, so the right stick never gives a direction here
        x = rdata[4];
        y = rdata[5];
    } else {
        return -1;
    }

    x -= 128;
    y -= 128;

    ret = (atan2f(y, x) + 3.1415927f) * 256 / 6.2831855f;
    return (ret + 192) % 256;
}

/*
================
DirectionReading

The stick's direction from 0 to 7 clockwise from up. The left stick takes precedence, and -1 means both are centred.
================
*/
static int DirectionReading(void)
{
    u_char x;
    u_char y;
    short leftright;
    short updown;
    static short GetDir[3][3] = {
        { 7, 0, 1 },
        { 6, -1, 2 },
        { 5, 4, 3 }
    };

    if (rdata[6] < 64 || rdata[6] > 192 || rdata[7] < 64 || rdata[7] > 192) {
        x = rdata[6];
        y = rdata[7];
    } else {
        x = rdata[4];
        y = rdata[5];
    }

    if (x < 64) {
        leftright = 0;
    } else if (x > 192) {
        leftright = 2;
    } else {
        leftright = 1;
    }

    if (y < 64) {
        updown = 0;
    } else if (y > 192) {
        updown = 2;
    } else {
        updown = 1;
    }

    return GetDir[updown][leftright];
}

/*
================
PadRead

Reads the buttons and stick directions of both pads. The result has one bit set for each button held on the first pad.
================
*/
u_int PadRead(void)
{
    int state;

    paddata = paddata2 = 0;
    analogue_direction = analogue_direction2 = -1;
    analogue_direction256 = analogue_direction2562 = -1;

    state = scePadGetState(0, 0);
    if ((state == scePadStateStable || state == scePadStateFindCTP1) && scePadRead(0, 0, rdata) > 0) {
        paddata = ((rdata[2] << 8) | rdata[3]) ^ 0xFFFF;

        if ((rdata[1] >> 4) == 7) {
            analogue_direction = DirectionReading();
            analogue_direction256 = DirectionReading256();
        }
    }

    state = scePadGetState(1, 0);
    if ((state == scePadStateStable || state == scePadStateFindCTP1) && scePadRead(1, 0, rdata) > 0) {
        paddata2 = ((rdata[2] << 8) | rdata[3]) ^ 0xFFFF;

        if ((rdata[1] >> 4) == 7) {
            analogue_direction2 = DirectionReading();
            analogue_direction2562 = DirectionReading256();
        }
    }

    return paddata;
}

static int DisconnectionCountdown[] = { 50, 50 };

/*
================
ControllerConnectionCheckInternal

Reports the connection through *port1 and drives the vibration motors. A pending setup request leaves *port1 unchanged.
================
*/
static int ControllerConnectionCheckInternal(int port, int *port1)
{
    static int SettingUpActuators[2] = { 0 };
    int state;

    if (SettingUpActuators[port]) {
        if (scePadGetReqState(port, 0) == scePadReqStateFaild) {
            SettingUpActuators[port] = 0;
        } else if (scePadGetReqState(port, 0) == scePadReqStateComplete) {
            SettingUpActuators[port] = 0;
            Actuators[port] = 1;
        }
    }

    if (SettingUpActuators[port]) {
        return;
    }

    state = scePadGetState(port, 0);
    if (state != scePadStateStable && state != scePadStateFindCTP1) {
        if (DisconnectionCountdown[port] == 0) {
            *port1 = 0;
        } else {
            if (DisconnectionCountdown[port] == -1) {
                DisconnectionCountdown[port] = 50;
            }
            DisconnectionCountdown[port]--;
            *port1 = 1;
        }
        return;
    }

    *port1 = 1;

    if (DisconnectionCountdown[port] >= 0) {
        Actuators[port] = 0;

        if (scePadInfoAct(port, 0, -1, 0) && scePadSetActAlign(port, 0, act_align)) {
            SettingUpActuators[port] = 1;
        }
    }
    DisconnectionCountdown[port] = -1;

    if (Actuators[port]) {
        act_direct[0] = small_right_motor[port];
        act_direct[1] = large_left_motor[port];
        scePadSetActDirect(port, 0, act_direct);
    }
}

/*
================
ControllerConnectionCheck

Reports 1 for each connected pad and 0 for a missing one. A pad that was present still counts for the first 50 missed checks.
================
*/
void ControllerConnectionCheck(int *port1, int *port2)
{
    ControllerConnectionCheckInternal(0, port1);
    ControllerConnectionCheckInternal(1, port2);
}

/*
================
InitControllerConnectionCheck

Gives each pad 25 checks to answer at the start of a match before it counts as missing
================
*/
void InitControllerConnectionCheck(void)
{
    DisconnectionCountdown[0] = 25;
    DisconnectionCountdown[1] = 25;
}
