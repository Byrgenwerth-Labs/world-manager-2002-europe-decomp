// statmenu.c -- the figures of the last match for the screens that show them

#include "common.h"

short LastHumanMatchSlotNo = 0;
PlayerStatsFlagsT statflag;

/*
================
GetPlayerMatchStatsAddr

What a player of one of the two teams did in the last match; index counts the players within their team
================
*/
Football_PlayerMatchRecordT *GetPlayerMatchStatsAddr(short team, short index)
{
    static Football_PlayerMatchRecordT *plr;
    TeamReturnT *team_info;

    team_info = &GetExitInfo()->TeamReturn[team];
    plr = &team_info->PlayerRetInfo[index].MatchRecord;
    return plr;
}
