// funcs2.c -- the day's matches: the slot of the player's own match, and the name and picture of its competition

#include "common.h"

GlobalFlags2000T GlobalFlags2000;
WhichFunctionT WhichFunction;

/*
================
PM2000_SetupCompNameBuffer

Writes the name of the competition that a fixture belongs to into CompNameBuffer, with the division or the group of the player's own team
================
*/
void PM2000_SetupCompNameBuffer(short slot, short lines)
{
    short line;
    short TempGroup;

    for (line = 0; line < 2; line++) {
        CompNameBuffer[line][0] = '\0';
    }

    slot = FixtureInfo[slot].Competition;

    if (slot == FIXTURE_FRIENDLY) {
        sprintf(CompNameBuffer[0], "%s", GetTextAddr(169));
    } else if (slot == FIXTURE_QUALIFIER) {
        sprintf(CompNameBuffer[0], "%s %s %d", GetTextAddr(811), GetTextAddr(813), PMW_GetDivision(PMW_GetNationBase()));
    } else if (slot == FIXTURE_WORLDCUP_GROUP) {
        TempGroup = PMW_GetWorldCupGroup(PMW_GetNationBase());
        if (TempGroup < 4) {
            sprintf(CompNameBuffer[0], "%s %s", GetTextAddr(812), GetTextAddr(1550 + TempGroup));
        } else {
            sprintf(CompNameBuffer[0], "%s %s", GetTextAddr(812), GetTextAddr(1691 + TempGroup - 4));
        }
    } else if (slot == FIXTURE_PLAYOFF_LEG1) {
        sprintf(CompNameBuffer[0], "%s", GetTextAddr(1008));
    } else if (slot == FIXTURE_PLAYOFF_LEG2) {
        sprintf(CompNameBuffer[0], "%s", GetTextAddr(1009));
    } else if (slot == FIXTURE_WORLDCUP_ROUND2) {
        // BUG: no number for the %d, here and in the next three
        sprintf(CompNameBuffer[0], "%s %s %d", GetTextAddr(812), GetTextAddr(117));
    } else if (slot == FIXTURE_WORLDCUP_QUARTER) {
        sprintf(CompNameBuffer[0], "%s %s %d", GetTextAddr(812), GetTextAddr(122));
    } else if (slot == FIXTURE_WORLDCUP_SEMI) {
        sprintf(CompNameBuffer[0], "%s %s %d", GetTextAddr(812), GetTextAddr(123));
    } else if (slot == FIXTURE_WORLDCUP_FINAL) {
        sprintf(CompNameBuffer[0], "%s %s %d", GetTextAddr(812), GetTextAddr(124));
    } else {
        sprintf(CompNameBuffer[0], "%s", GetTextAddr(-1));
    }
}

/*
================
PM2000_CheckMultitaskPredictStatus

Is called again and again while matches are worked out in the background, and lets the player use the menu of the match day meanwhile
================
*/
void PM2000_CheckMultitaskPredictStatus(void)
{
    static short started = FALSE;
    static long StartTime;
    static long LastVisit;

    if (!started) {
        LastVisit = StartTime = InterruptCounter;
        started = TRUE;
    }

    // guess: that the time was compared with that of the last visit. Something looked at it here, and nothing of it is left
    if (InterruptCounter > LastVisit) {
        // nothing under this test in the release
    }

    if (GlobalFlags2000.DoMultitaskPredict) {
        CheckForMatchdayMenuMouseClick();
    }
    LastVisit = InterruptCounter;
}

/*
================
PM2000_GetMatchdaySlotForHuman
================
*/
short PM2000_GetMatchdaySlotForHuman(short day_no)
{
    short team;    // our name

    team = PMW_FindHumanTeam();
    return PM2000_GetMatchdaySlotForTeam(team, day_no);
}

/*
================
PM2000_GetMatchdaySlotForTeam

The number of a team's fixture on a day, or -1 if it has none
================
*/
short PM2000_GetMatchdaySlotForTeam(short team, short day_no)
{
    short i;
    short slot;

    slot = -1;
    for (i = 0; i < MAX_FIXTURES; i++) {
        if (FixtureInfo[i].FixtureDate == day_no) {
            if (FixtureInfo[i].HomeTeam == team || FixtureInfo[i].AwayTeam == team) {
                slot = i;
                break;
            }
        } else if (FixtureInfo[i].FixtureDate > day_no) {
            break;
        }
    }
    return slot;
}

/*
================
GetCompCup

The picture of a fixture's competition, counted from I_PREMIER. Only friendly matches are left of the club football here: for every other competition
of this game the result is undefined.
================
*/
short GetCompCup(short slot)
{
    if (FixtureInfo[slot].Competition >= 0 && FixtureInfo[slot].Competition <= 3) {
        if (PMW_GetDivision(FixtureInfo[slot].HomeTeam) == 0) {
            return 0;    // I_PREMIER
        } else if (PMW_GetDivision(FixtureInfo[slot].HomeTeam) == 1) {
            return 8;    // I_LOWLEG2
        } else if (PMW_GetDivision(FixtureInfo[slot].HomeTeam) == 2) {
            return 9;    // I_LOWLEG3
        } else if (PMW_GetDivision(FixtureInfo[slot].HomeTeam) == 3) {
            return 10;    // I_LOWLEG4
        }
        return 4;    // I_LOWERLEG
    }

    if (FixtureInfo[slot].Competition >= 5 && FixtureInfo[slot].Competition <= 20) {
        return 1;    // I_FA
    } else if (FixtureInfo[slot].Competition >= 21 && FixtureInfo[slot].Competition <= 36) {
        return 3;    // I_WORTHINGTON
    } else if (FixtureInfo[slot].Competition >= 37 && FixtureInfo[slot].Competition <= 52) {
        return 11;    // I_AUTO
    } else if (FixtureInfo[slot].Competition >= 53 && FixtureInfo[slot].Competition <= 68) {
        return 2;    // I_GENERIC
    } else if (FixtureInfo[slot].Competition >= 69 && FixtureInfo[slot].Competition <= 84) {
        return 5;    // I_UEFA
    } else if (FixtureInfo[slot].Competition >= 85 && FixtureInfo[slot].Competition <= 116) {
        return 6;    // I_EUROPEAN
    } else if (FixtureInfo[slot].Competition == 4) {
        return 7;    // I_CHARITY
    } else if (FixtureInfo[slot].Competition == FIXTURE_FRIENDLY) {
        return 7;    // I_CHARITY
    }
    // BUG: nothing is returned for the other competitions
}
