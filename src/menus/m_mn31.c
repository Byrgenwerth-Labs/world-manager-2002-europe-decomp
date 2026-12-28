// m_mn31.c -- the analysis of the last match: the players of a team on the pitch with their grades, and the numbers of one of them

#include "common.h"

extern short DayNo;
static void FillAllVarsToMax(void);
static short Func_Deadball(HOTSPOT_ITEM *HS_Ptr);
static short Func_Coverage(HOTSPOT_ITEM *HS_Ptr);
static short Func_Overlay(HOTSPOT_ITEM *HS_Ptr);
static short Func_Option1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Option2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Option3(HOTSPOT_ITEM *HS_Ptr);
static void PlacePlayers_Special(short x, short y, short w, short h, short tabrow);
static void OverlayPlayers_Special(short x, short y, short w, short h, short tabrow);
static short Func_Defensive(HOTSPOT_ITEM *HS_Ptr);
static short Func_Possesion(HOTSPOT_ITEM *HS_Ptr);
static short Func_Distribution(HOTSPOT_ITEM *HS_Ptr);
static short Func_Attacking(HOTSPOT_ITEM *HS_Ptr);
static short Func_Performance(HOTSPOT_ITEM *HS_Ptr);
static short Func_Timeline(HOTSPOT_ITEM *HS_Ptr);
static short Func_PitchAction(HOTSPOT_ITEM *HS_Ptr);
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_CheckForPressOnPitch(HOTSPOT_ITEM *HS_Ptr);
static short PopUp_PutTicksOn(DROP_MENU_HEADER *DMHPtr);
static short PopUp_WhichDisplayInit(DROP_MENU_HEADER *DMHPtr);
static void DisplayVar1Ten(short x, short y, short w, short h, short tabrow);

static short PlayerPositions[15][18];
static PlayerTacticsT *TacticCreation;
static short PlayerViewing;
static short WhatAmIViewing;
static short OldWhatAmIViewing;
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;
static char String[16][100];
static char String1[400];
static char String2[16][200];
static char String3[200];
static char TempString[10];
static char TempString2[50];
static TeamReturnT *team_info;
static PlayerRetInfoT *plr_stats;
static short Bench[3];
static short Team;
static short OverlayPlayerPositions[15][18];
static short OverlayTeam;
static bool OverlayingTactics;
static short WhichDisplay;

/*
================
FillAllVarsToMax

A loop without contents: what it once set is gone
================
*/
static void FillAllVarsToMax(void)
{
    short i;

    for (i = 0; i < 14; i++) {
    }
}

static DROP_MENU_ITEM PlayerListBarNoSub[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar2, Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[1], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[2], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[3], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[4], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[5], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[6], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[7], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[8], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[9], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[10], Func_CheckForPressOnPitch, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PlayerListBar1Sub[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar2, Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[1], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[2], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[3], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[4], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[5], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[6], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[7], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[8], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[9], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[10], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[11], Func_CheckForPressOnPitch, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PlayerListBar2Sub[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar2, Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[1], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[2], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[3], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[4], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[5], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[6], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[7], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[8], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[9], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[10], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[11], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[12], Func_CheckForPressOnPitch, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM PlayerListBar3Sub[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) PCVar2, Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[1], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[2], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[3], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[4], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[5], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[6], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[7], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[8], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[9], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[10], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[11], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[12], Func_CheckForPressOnPitch, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar2[13], Func_CheckForPressOnPitch, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM ButtonsFor3Subs[] = {
    { EXMTP_BUTTON_IMM, { { 30, 440, 260, 30 } }, (void *) 574, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlayerListBar3Sub, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ButtonsFor2Subs[] = {
    { EXMTP_BUTTON_IMM, { { 30, 440, 260, 30 } }, (void *) 574, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlayerListBar2Sub, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ButtonsFor1Sub[] = {
    { EXMTP_BUTTON_IMM, { { 30, 440, 260, 30 } }, (void *) 574, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlayerListBar1Sub, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ButtonsFor0Subs[] = {
    { EXMTP_BUTTON_IMM, { { 30, 440, 260, 30 } }, (void *) 574, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PlayerListBarNoSub, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Func_Option1

Shows the first pair of columns beside the players
================
*/
static short Func_Option1(HOTSPOT_ITEM *HS_Ptr)
{
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Option2

Shows the second pair of columns
================
*/
static short Func_Option2(HOTSPOT_ITEM *HS_Ptr)
{
    WhichDisplay = 1;
    return MENU_REDRAW;
}

/*
================
Func_Option3

Shows the third pair of columns
================
*/
static short Func_Option3(HOTSPOT_ITEM *HS_Ptr)
{
    WhichDisplay = 2;
    return MENU_REDRAW;
}

static DROP_MENU_ITEM DisplayOptions[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_WhichDisplayInit },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var13, Func_Option1, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var13[1], Func_Option2, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var13[2], Func_Option3, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

/*
================
SetLastHumanMatchSlotNo

Finds the last match of the team in ViewSquad and leaves its number in LastHumanMatchSlotNo: that of today when the screen follows a match directly, otherwise one
before today
================
*/
void SetLastHumanMatchSlotNo(void)
{
    short i;
    short last_fixture_on_this_day;
    short slot;

    if (statflag.CameStraightFromMatch) {
        for (i = 0; i < MAX_FIXTURES; i++) {
            if (DayNo < FixtureInfo[i].FixtureDate) {
                break;
            }
        }
    } else {
        for (i = 0; i < MAX_FIXTURES; i++) {
            if (FixtureInfo[i].FixtureDate >= DayNo) {
                break;
            }
        }
    }

    if (i >= MAX_FIXTURES) {
        last_fixture_on_this_day = MAX_FIXTURES - 1;
    } else {
        last_fixture_on_this_day = i - 1;
    }

    LastHumanMatchSlotNo = 0;
    for (slot = last_fixture_on_this_day; slot >= 0; slot--) {
        if (FixtureInfo[slot].HomeTeam == ViewSquad || FixtureInfo[slot].AwayTeam == ViewSquad) {
            LastHumanMatchSlotNo = slot;
            break;
        }
    }
}

/*
================
Init_M_MN31

Shows the last match of the manager's team. When the screen comes up it works out which match that was and writes the heading. Then, each time, it puts the
players on the pitch by their team's tactics, takes the six numbers of each one that belong to what is shown (Temp1 to Temp6), and fills the lists: Var9 to
Var12 for the players, Var2 to Var5 for the chosen one. A keeper has numbers of his own.
================
*/
void Init_M_MN31(void)
{
    short Temp1;
    short Temp2;
    short Temp3;
    short Temp4;
    short Temp5;
    short Temp6;
    short overall;
    short minutesplayed;
    short col;
    short row;
    short i;
    short j;
    short Index;
    short Subs;
    short Flag;
    short ManOfMatch;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        PlayerViewing = 1;
        OverlayingTactics = FALSE;
        WhatAmIViewing = 2;
        OldWhatAmIViewing = 5;
        GameInfo = GetEnterInfo();
        ExitInfo = GetExitInfo();
        if (GameInfo->TeamInfo[0].HumanManaged) {
            Team = 0;
            OverlayTeam = 1;
        } else {
            Team = 1;
            OverlayTeam = 0;
        }
        SetLastHumanMatchSlotNo();
        WhichDisplay = 0;
        if (GameInfo->PlayOptions.AwayGoalsRule) {
            // BUG: for the visitors the brackets hold the goals of this match, and the sum of both stands outside
            sprintf(String1, "%s (%d) %d - %d (%d) %s", GameInfo->TeamInfo[0].Name,
                    GameInfo->TeamInfo[0].OldGoals + FixtureInfo[LastHumanMatchSlotNo].HomeScore, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                    GameInfo->TeamInfo[1].OldGoals + FixtureInfo[LastHumanMatchSlotNo].AwayScore, FixtureInfo[LastHumanMatchSlotNo].AwayScore,
                    GameInfo->TeamInfo[1].Name);
        } else {
            sprintf(String1, "%s %d - %d %s", GameInfo->TeamInfo[0].Name, FixtureInfo[LastHumanMatchSlotNo].HomeScore,
                    FixtureInfo[LastHumanMatchSlotNo].AwayScore, GameInfo->TeamInfo[1].Name);
        }
        PCVar1[0] = String1;
    }

    team_info = &ExitInfo->TeamReturn[Team];
    ManOfMatch = team_info->ManOfMatch;
    printf("\n Man Of Match:%d\n", ManOfMatch);

    if (Team == 0) {
        sprintf(String3, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[1].Name);
    } else {
        sprintf(String3, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[0].Name);
    }
    PCVar3[1] = String3;

    for (j = 0; j < 15; j++) {
        for (i = 0; i < 18; i++) {
            PlayerPositions[j][i] = -1;
            OverlayPlayerPositions[j][i] = -1;
        }
    }

    if (OverlayingTactics) {
        if (GameInfo->TeamInfo[Team].HumanManaged) {
            TacticCreation = GetHumanTacticData(GameInfo->TeamInfo[OverlayTeam].TacticNumber);
        } else {
            TacticCreation = GetHumanTacticData(HumanTacticNumber);
        }
        for (i = 1; i < 11; i++) {
            row = TacticCreation[i].HoldX;
            col = TacticCreation[i].HoldY;
            OverlayPlayerPositions[row][col] = i;
        }
        OverlayPlayerPositions[7][0] = 0;
    }

    if (GameInfo->TeamInfo[Team].HumanManaged) {
        TacticCreation = GetHumanTacticData(HumanTacticNumber);
    } else {
        TacticCreation = GetHumanTacticData(GameInfo->TeamInfo[Team].TacticNumber);
    }
    for (i = 1; i < 11; i++) {
        row = TacticCreation[i].HoldX;
        col = TacticCreation[i].HoldY;
        PlayerPositions[row][col] = i;
    }
    PlayerPositions[7][0] = 0;

    if (OldWhatAmIViewing != WhatAmIViewing) {
        ReplaceCursorAt(38, 84);
        OldWhatAmIViewing = WhatAmIViewing;
    }

    switch (WhatAmIViewing) {
    case 0:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(1305));
        PCVar2[14] = String2[14];
        Var1[10] = 1625;
        Var5[1] = 2639;
        Var13[0] = 2645;
        Var13[1] = 2646;
        Var13[2] = 2647;
        break;
    case 1:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(970));
        PCVar2[14] = String2[14];
        Var1[10] = 1626;
        Var5[1] = 2640;
        Var13[0] = 2648;
        Var13[1] = 2649;
        Var13[2] = 2650;
        break;
    case 3:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(48));
        PCVar2[14] = String2[14];
        Var1[10] = 1627;
        Var5[1] = 2641;
        Var13[0] = 2651;
        Var13[1] = 2652;
        Var13[2] = 2653;
        break;
    case 2:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(1683));
        PCVar2[14] = String2[14];
        Var1[10] = 1628;
        Var5[1] = 2642;
        Var13[0] = 2654;
        Var13[1] = 2655;
        Var13[2] = 2656;
        break;
    case 4:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(610));
        PCVar2[14] = String2[14];
        Var1[10] = 1629;
        Var5[1] = 2643;
        Var13[0] = 2657;
        Var13[1] = 2658;
        Var13[2] = 2659;
        break;
    case 5:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(243));
        PCVar2[14] = String2[14];
        Var1[10] = 1630;
        Var5[1] = 2644;
        Var13[0] = 2660;
        Var13[1] = 2661;
        Var13[2] = 2662;
        break;
    case 7:
        sprintf(String2[14], "%s: %s", GetTextAddr(898), GetTextAddr(1687));
        PCVar2[14] = String2[14];
        Var1[10] = 1687;
        Var5[1] = 2644;
        Var13[0] = 2660;
        Var13[1] = 2661;
        Var13[2] = 2662;
        break;
    }

    Subs = 0;
    for (Index = 1; Index < 17; Index++) {
        Flag = TRUE;
        plr_stats = &team_info->PlayerRetInfo[Index - 1];
        if (Index > 11) {
            Flag = plr_stats->MatchRecord.TimeOn > 0;
        }

        if (Flag == TRUE) {
            overall = plr_stats->MatchRecord.Performance;
            minutesplayed = plr_stats->MatchRecord.TimeOff - plr_stats->MatchRecord.TimeOn;

            switch (WhatAmIViewing) {
            case 0:
            default:
                if (PlayerViewing != 1) {
                    Var2[0] = 1415;
                    Var2[1] = 935;
                    Var2[2] = 1437;
                }
                Temp1 = plr_stats->MatchRecord.ChallengesMade;
                Temp2 = plr_stats->MatchRecord.Interceptions;
                Temp3 = plr_stats->MatchRecord.GeneralFouls + plr_stats->MatchRecord.MinorFouls + plr_stats->MatchRecord.DirtyFouls + plr_stats->MatchRecord.CynicalFouls;
                if (PlayerViewing != 1) {
                    Var2[3] = 1416;
                    Var2[4] = 936;
                    Var2[5] = 2663;
                }
                Temp4 = plr_stats->MatchRecord.TacklesWon;
                Temp5 = plr_stats->MatchRecord.Clearances;
                Temp6 = plr_stats->MatchRecord.DefensiveHeadersWon;
                break;
            case 1:
                if (PlayerViewing != 1) {
                    Var2[0] = 1417;
                    Var2[1] = 959;
                    Var2[2] = 958;
                }
                Temp1 = plr_stats->MatchRecord.GotTackled;
                Temp2 = plr_stats->MatchRecord.Involvement;
                Temp3 = plr_stats->MatchRecord.WorkRate;
                if (PlayerViewing != 1) {
                    Var2[3] = 1425;
                    Var2[4] = 1422;
                    Var2[5] = 956;
                }
                Temp4 = plr_stats->MatchRecord.LostPossession;
                Temp5 = plr_stats->MatchRecord.PassesReceived;
                Temp6 = plr_stats->MatchRecord.Assists;
                break;
            case 3:
                if (PlayerViewing != 1) {
                    Var2[0] = 1435;
                    Var2[1] = 612;
                    Var2[2] = 925;
                }
                Temp1 = plr_stats->MatchRecord.PensTaken;
                Temp2 = plr_stats->MatchRecord.FKTaken;
                Temp3 = plr_stats->MatchRecord.CornerTaken;
                if (PlayerViewing != 1) {
                    Var2[3] = 1438;
                    Var2[4] = 1406;
                    Var2[5] = 1407;
                }
                Temp4 = plr_stats->MatchRecord.PensScored;
                Temp5 = plr_stats->MatchRecord.FKScored;
                Temp6 = plr_stats->MatchRecord.CornerScored;
                break;
            case 2:
                if (PlayerViewing != 1) {
                    Var2[0] = 1592;
                    Var2[1] = 1413;
                    Var2[2] = 1430;
                }
                Temp1 = 0;
                for (i = 0; i < 16; i++) {
                    Temp1 += plr_stats->MatchRecord.PassesTo[i];
                }
                Temp2 = plr_stats->MatchRecord.PassesToSpace;
                Temp3 = plr_stats->MatchRecord.UsefulCrosses + plr_stats->MatchRecord.PoorCrosses;
                if (PlayerViewing != 1) {
                    Var2[3] = 1421;
                    Var2[4] = 1414;
                    Var2[5] = 954;
                }
                for (i = 0, Temp4 = 0; i < 16; i++) {
                    Temp4 += plr_stats->MatchRecord.PassesToComplete[i];
                }
                Temp5 = plr_stats->MatchRecord.PassesToSpaceComplete;
                Temp6 = plr_stats->MatchRecord.UsefulCrosses;
                break;
            case 4:
                if (PlayerViewing != 1) {
                    Var2[0] = 1432;
                    Var2[1] = 1434;
                    Var2[2] = 1428;
                }
                Temp1 = plr_stats->MatchRecord.ShotsOnTarget + plr_stats->MatchRecord.ShotsOffTarget;
                Temp2 = plr_stats->MatchRecord.Goals;
                Temp3 = plr_stats->MatchRecord.CrossesReceivedOpenPlay;
                if (PlayerViewing != 1) {
                    Var2[3] = 1433;
                    Var2[4] = 1642;
                    Var2[5] = 2664;
                }
                Temp4 = plr_stats->MatchRecord.ShotsOnTarget;
                Temp5 = plr_stats->MatchRecord.Offsides;
                Temp6 = plr_stats->MatchRecord.AttackingHeadersWon;
                break;
            case 6:
                if (PlayerViewing != 1) {
                    Var2[0] = -32768;
                    Var2[1] = -32768;
                    Var2[2] = -32768;
                }
                Temp1 = -32768;
                Temp2 = -32768;
                Temp3 = -32768;
                if (PlayerViewing != 1) {
                    Var2[3] = -32768;
                    Var2[4] = -32768;
                    Var2[5] = -32768;
                }
                Temp4 = -32768;
                Temp5 = -32768;
                Temp6 = -32768;
                break;
            case 5:
                if (PlayerViewing != 1) {
                    Var2[0] = 243;
                    Var2[1] = 64;
                    Var2[2] = 956;
                }
                Temp1 = plr_stats->MatchRecord.Performance;
                Temp2 = plr_stats->MatchRecord.Goals;
                Temp3 = plr_stats->MatchRecord.Assists;
                if (PlayerViewing != 1) {
                    Var2[3] = 963;
                    Var2[4] = 1411;
                    Var2[5] = 1410;
                }
                Temp4 = plr_stats->MatchRecord.TimeOff - plr_stats->MatchRecord.TimeOn;
                if (plr_stats->MatchRecord.Cards == 0) {
                    Temp5 = 0;
                    Temp6 = 0;
                } else if (plr_stats->MatchRecord.Cards == 1) {
                    Temp5 = 1;
                    Temp6 = 0;
                } else if (plr_stats->MatchRecord.Cards == 2) {
                    Temp5 = 2;
                    Temp6 = 1;
                } else {
                    Temp5 = 0;
                    Temp6 = 1;
                }
                break;
            case 7:
                if (PlayerViewing != 1) {
                    Var2[0] = 243;
                    Var2[1] = 64;
                    Var2[2] = 956;
                }
                Temp1 = plr_stats->MatchRecord.Performance;
                Temp2 = plr_stats->MatchRecord.Goals;
                Temp3 = plr_stats->MatchRecord.Assists;
                if (PlayerViewing != 1) {
                    Var2[3] = 963;
                    Var2[4] = 1411;
                    Var2[5] = 1410;
                }
                Temp4 = plr_stats->MatchRecord.TimeOff - plr_stats->MatchRecord.TimeOn;
                if (plr_stats->MatchRecord.Cards == 0) {
                    Temp5 = 0;
                    Temp6 = 0;
                } else if (plr_stats->MatchRecord.Cards == 1) {
                    Temp5 = 1;
                    Temp6 = 0;
                } else if (plr_stats->MatchRecord.Cards == 2) {
                    Temp5 = 2;
                    Temp6 = 1;
                } else {
                    Temp5 = 0;
                    Temp6 = 1;
                }
                break;
            }

            if (Index == 1 || PMW_GetPositionType(GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo) == PTYPE_KPR) {
                Temp5 = plr_stats->MatchRecord.Performance;
                Temp6 = plr_stats->MatchRecord.TimeOff - plr_stats->MatchRecord.TimeOn;
                Temp1 = plr_stats->MatchRecord.ShotsHeld + plr_stats->MatchRecord.ShotsParried + plr_stats->MatchRecord.ShotsTipped;
                Temp2 = plr_stats->MatchRecord.ShotsFumbled;
                Temp3 = plr_stats->MatchRecord.GoalsConceded;
                Temp4 = plr_stats->MatchRecord.Clearances;
                sprintf(String[Index - 1], "%d %d %d,%d,%d,%d", Temp5, Temp6, Temp1, Temp2, Temp3, Temp4);

                if (PlayerViewing == Index) {
                    Var3[0] = PMW_GetPlayerNameNo(GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo);
                    Var3[1] = overall;
                    Var1[10] = 1710;
                    Var5[0] = FCOL_Yellow;
                    PCVar3[0] = GetTextAddr(-1);
                    if (plr_stats->MatchRecord.Goals > 0) {
                        sprintf(TempString, "(%d)", plr_stats->MatchRecord.Goals);
                    } else {
                        TempString[0] = '\0';
                    }
                    PCVar1[1] = TempString;
                    if (plr_stats->MatchRecord.Cards == 0) {
                        Var3[2] = 0;
                        Var3[3] = 0;
                    } else if (plr_stats->MatchRecord.Cards == 1) {
                        Var3[2] = I_YellowCard;
                        Var3[3] = 0;
                    } else if (plr_stats->MatchRecord.Cards == 2) {
                        Var3[2] = I_YellowCard;
                        Var3[3] = I_RedCard;
                    } else {
                        Var3[2] = 0;
                        Var3[3] = I_RedCard;
                    }
                    if (plr_stats->MatchRecord.Injury > 0) {
                        Var3[4] = I_Injury;
                    } else {
                        Var3[4] = 0;
                    }
                    Var2[0] = 1409;
                    Var2[1] = 1412;
                    Var2[2] = -1;
                    Var2[3] = 1405;
                    Var2[4] = 936;
                    Var2[5] = -1;
                    Var4[0] = Temp1;
                    Var4[1] = Temp2;
                    Var4[2] = -32768;
                    Var4[3] = Temp3;
                    Var4[4] = Temp4;
                    Var4[5] = -32768;
                }
            } else {
                if (PlayerViewing == Index) {
                    Var3[0] = PMW_GetPlayerNameNo(GetPlayerWithShirtNo(Index));
                    Var3[0] = PMW_GetPlayerNameNo(GameInfo->TeamInfo[Team].PlayerInfo[PlayerViewing - 1].Stats.RealNo);
                    if (WhatAmIViewing == 5) {
                        Var5[0] = FCOL_Yellow;
                        Var3[1] = overall;
                        PCVar3[0] = GetTextAddr(-1);
                    } else {
                        Var5[0] = FCOL_White;
                        Var3[1] = GetDiscPerfColour(PlayerViewing - 1, Team, WhatAmIViewing) * 10;
                        sprintf(TempString2, "%s (%d)", GetTextAddr(1710), overall);
                        PCVar3[0] = TempString2;
                    }
                    if (plr_stats->MatchRecord.Goals > 0) {
                        sprintf(TempString, "(%d)", plr_stats->MatchRecord.Goals);
                    } else {
                        TempString[0] = '\0';
                    }
                    PCVar1[1] = TempString;
                    if (plr_stats->MatchRecord.Cards == 0) {
                        Var3[2] = 0;
                        Var3[3] = 0;
                    } else if (plr_stats->MatchRecord.Cards == 1) {
                        Var3[2] = I_YellowCard;
                        Var3[3] = 0;
                    } else if (plr_stats->MatchRecord.Cards == 2) {
                        Var3[2] = I_YellowCard;
                        Var3[3] = I_RedCard;
                    } else {
                        Var3[2] = 0;
                        Var3[3] = I_RedCard;
                    }
                    if (plr_stats->MatchRecord.Injury > 0) {
                        Var3[4] = I_Injury;
                    } else {
                        Var3[4] = 0;
                    }
                    Var4[0] = Temp1;
                    Var4[1] = Temp2;
                    Var4[2] = Temp3;
                    Var4[3] = Temp4;
                    Var4[4] = Temp5;
                    Var4[5] = Temp6;
                }
            }
        }

        if (Index > 11) {
            if (plr_stats->MatchRecord.TimeOn > 0) {
                short Colour;    // our name

                Bench[Subs] = Index;
                Var1[Subs] = GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo;
                Colour = GetDiscPerfColour(Index - 1, Team, WhatAmIViewing) / 10;    // nothing reads it
                Var1[Subs + 3] = 0;
                Var1[Subs + 6] = Index;
                Var9[Subs + 11] = GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo;
                if (Index == PlayerViewing) {
                    Var10[Subs + 11] = FCOL_Yellow;
                } else {
                    Var10[Subs + 11] = FCOL_White;
                }
                Var6[Subs + 11] = PMW_GetShirtNo(GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo);
                PCVar1[Subs + 13] = String[Index - 1];
                if (ManOfMatch == GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo) {
                    Var8[Subs + 11] = I_ManOfMatch_GoldStar;
                } else {
                    Var8[Subs + 11] = 0;
                }
                Var7[Subs + 11] = -1;

                if (Index != 1 || PMW_GetPositionType(GameInfo->TeamInfo[Team].PlayerInfo[0].Stats.RealNo) != PTYPE_KPR) {
                    switch (WhichDisplay) {
                    case 0:
                    default:
                        Var11[Subs + 11] = Temp1;
                        Var12[Subs + 11] = Temp4;
                        break;
                    case 1:
                        Var11[Subs + 11] = Temp2;
                        Var12[Subs + 11] = Temp5;
                        break;
                    case 2:
                        Var11[Subs + 11] = Temp3;
                        Var12[Subs + 11] = Temp6;
                        break;
                    }
                } else {
                    Var11[0] = overall;
                    Var12[0] = minutesplayed;
                }
                Subs++;
            }
        } else {
            if (Index != 1 || PMW_GetPositionType(GameInfo->TeamInfo[Team].PlayerInfo[0].Stats.RealNo) != PTYPE_KPR) {
                switch (WhichDisplay) {
                case 0:
                default:
                    Var11[Index - 1] = Temp1;
                    Var12[Index - 1] = Temp4;
                    Var5[2] = FCOL_Blue;
                    Var5[3] = FCOL_Yellow;
                    Var5[4] = FCOL_Yellow;
                    break;
                case 1:
                    Var11[Index - 1] = Temp2;
                    Var12[Index - 1] = Temp5;
                    Var5[2] = FCOL_Yellow;
                    Var5[3] = FCOL_Blue;
                    Var5[4] = FCOL_Yellow;
                    break;
                case 2:
                    Var11[Index - 1] = Temp3;
                    Var12[Index - 1] = Temp6;
                    Var5[2] = FCOL_Yellow;
                    Var5[3] = FCOL_Yellow;
                    Var5[4] = FCOL_Blue;
                    break;
                }
            } else {
                Var11[0] = overall;
                Var12[0] = minutesplayed;
            }

            Var9[Index - 1] = GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo;
            if (Index == PlayerViewing) {
                Var10[Index - 1] = FCOL_Yellow;
            } else {
                Var10[Index - 1] = FCOL_White;
            }
            Var6[Index - 1] = PMW_GetShirtNo(GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo);
            if (ManOfMatch == GameInfo->TeamInfo[Team].PlayerInfo[Index - 1].Stats.RealNo) {
                Var8[Index - 1] = I_ManOfMatch_GoldStar;
            } else {
                Var8[Index - 1] = 0;
            }
            PCVar1[Index + 1] = String[Index - 1];
            Var7[Index - 1] = -1;
        }
    }

    SetMenuTableRows(Subs + 11);
    switch (Subs) {
    case 0:
        TablePtr1 = ButtonsFor0Subs;
        break;
    case 1:
        TablePtr1 = ButtonsFor1Sub;
        break;
    case 2:
        TablePtr1 = ButtonsFor2Subs;
        break;
    case 3:
        TablePtr1 = ButtonsFor3Subs;
        break;
    }
    FillAllVarsToMax();
}

/*
================
PlacePlayers_Special

Draws the players of the team at their places on the pitch, each in the colour of his grade for what is shown, with his number. For the passes there are lines
from the chosen player, or from every one while the keeper is chosen, to those he passed to.
================
*/
static void PlacePlayers_Special(short x, short y, short w, short h, short tabrow)
{
    short Col;
    short Row;
    short i;

    for (Col = 0; Col < 18; Col++) {
        for (Row = 0; Row < 15; Row++) {
            if (PlayerPositions[Row][Col] != -1) {
                i = GetPlayerWithShirtNo(PlayerPositions[Row][Col] + 1);
                PMW_GetPlayerNameNo(i);
                x = Col * 19 + 253;
                y = Row * 15 + 109;
                if (WhatAmIViewing == 2) {
                    DoColour(2, 0xCCCC00);
                    if (PlayerViewing == PlayerPositions[Row][Col] + 1 || PlayerViewing == 1) {
                        if (PlayerViewing == 1) {
                            plr_stats = &team_info->PlayerRetInfo[PlayerPositions[Row][Col]];
                        } else {
                            plr_stats = &team_info->PlayerRetInfo[PlayerViewing - 1];
                        }
                        for (i = 1; i < 11; i++) {
                            if (plr_stats->MatchRecord.PassesTo[i] > 0) {
                                w = TacticCreation[i].HoldY * 19 + 253 - x;
                                h = TacticCreation[i].HoldX * 15 + 109 - y;
                                DoLine(x, y, w, h);
                            }
                        }
                    }
                }

                if (GetDiscPerfColour(PlayerPositions[Row][Col], Team, WhatAmIViewing) < 3) {
                    DoColour(1, FCOL_White);
                } else {
                    DoColour(1, FCOL_Black);
                }
                if (WhatAmIViewing == 7) {
                    DoGraphic(x, y, I_PerfDisc6, ALIGN_CENTRE);
                    DoColour(1, FCOL_Black);
                } else {
                    DoGraphic(x, y, GetDiscPerfColour(PlayerPositions[Row][Col], Team, WhatAmIViewing) + I_PerfDisc1, ALIGN_CENTRE);
                }
                DoNumber(x, y + 2, PlayerPositions[Row][Col] + 1, ALIGN_CENTRE);
                DoColour(1, FCOL_White);
            }
        }
    }
}

/*
================
OverlayPlayers_Special

Draws the players of the other team over the pitch, half transparent and with their numbers
================
*/
static void OverlayPlayers_Special(short x, short y, short w, short h, short tabrow)
{
    short Col;
    short Row;
    short Player;    // our name

    for (Col = 0; Col < 18; Col++) {
        for (Row = 0; Row < 15; Row++) {
            if (OverlayPlayerPositions[Row][Col] != -1) {
                Player = GetPlayerWithShirtNo(OverlayPlayerPositions[Row][Col] + 1);
                PMW_GetPlayerNameNo(Player);
                x = Col * 19 + 253;
                y = Row * 15 + 109;
                DoColour(1, FCOL_Black);
                PM_DrawSemiTransGraphic(x, y, ALIGN_CENTRE, I_IG_DISC_5);
                DoNumber(x, y + 2, PMW_GetShirtNo(GameInfo->TeamInfo[OverlayTeam].PlayerInfo[OverlayPlayerPositions[Row][Col]].Stats.RealNo), ALIGN_CENTRE);
                DoColour(1, FCOL_White);
            }
        }
    }
}

/*
================
Func_Defensive

Shows how the players defended
================
*/
static short Func_Defensive(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 0;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Possesion

Shows how they kept the ball
================
*/
static short Func_Possesion(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 1;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Deadball

Shows their corners, free kicks and penalties
================
*/
static short Func_Deadball(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 3;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Distribution

Shows their passes
================
*/
static short Func_Distribution(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 2;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Attacking

Shows how they attacked
================
*/
static short Func_Attacking(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 4;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Performance

Shows their marks
================
*/
static short Func_Performance(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 5;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Coverage

Was to show where on the pitch they had been
================
*/
static short Func_Coverage(HOTSPOT_ITEM *HS_Ptr)
{
    WhatAmIViewing = 7;
    WhichDisplay = 0;
    return MENU_REDRAW;
}

/*
================
Func_Timeline

On to Menu_M_MN2, which PlayDay() shows for the 2 in ShowGraphs
================
*/
static short Func_Timeline(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 2;
    return MENU_EXIT;
}

/*
================
Func_PitchAction

On to Menu_M_MN18, which PlayDay() shows for the 3 in ShowGraphs
================
*/
static short Func_PitchAction(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 3;
    return MENU_EXIT;
}

/*
================
Func_Perf

On to Menu_M_MN8, which PlayDay() shows for the 1 in ShowGraphs
================
*/
static short Func_Perf(HOTSPOT_ITEM *HS_Ptr)
{
    statflag.Exit = FALSE;
    statflag.ShowGraphs = 1;
    return MENU_EXIT;
}

/*
================
Func_Done

Back to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    statflag.Exit = TRUE;
    if (!statflag.CameStraightFromMatch) {
        MenuOption = MENU_A_MN1;
        statflag.DejaVu = FALSE;
    }
    return MENU_EXIT;
}

/*
================
Func_ChangeTeam

Shows the other team
================
*/
static short Func_ChangeTeam(HOTSPOT_ITEM *HS_Ptr)
{
    if (Team == 0) {
        Team = 1;
        OverlayTeam = 0;
    } else {
        Team = 0;
        OverlayTeam = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_Overlay

Lays the players of the other team over the pitch, or takes them away
================
*/
static short Func_Overlay(HOTSPOT_ITEM *HS_Ptr)
{
    if (OverlayingTactics == 0) {
        OverlayingTactics = 1;
    } else {
        OverlayingTactics = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_CheckForPressOnPitch

Chooses the player of a line: the eleven of the start, and below them the substitutes who came on
================
*/
static short Func_CheckForPressOnPitch(HOTSPOT_ITEM *HS_Ptr)
{
    if (HS_Ptr->HS_TabRowNum < 11) {
        PlayerViewing = HS_Ptr->HS_TabRowNum + 1;
    } else {
        PlayerViewing = Bench[HS_Ptr->HS_TabRowNum - 11];
    }
    return MENU_REDRAW;
}

/*
================
PopUp_PutTicksOn

Marks what the screen shows in the menu for it
================
*/
static short PopUp_PutTicksOn(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short i = 0;    // our name

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    switch (WhatAmIViewing) {
    case 0:
        MenuPtr[1].Status |= DDMI_TICKED;
        break;
    case 1:
        MenuPtr[2].Status |= DDMI_TICKED;
        break;
    case 3:
        break;
    case 2:
        MenuPtr[3].Status |= DDMI_TICKED;
        break;
    case 4:
        MenuPtr[4].Status |= DDMI_TICKED;
        break;
    case 5:
        MenuPtr[5].Status |= DDMI_TICKED;
        break;
    }
    return MENU_DDM_STAY;
}

/*
================
PopUp_WhichDisplayInit

Marks in the menu of the columns the one that is shown
================
*/
static short PopUp_WhichDisplayInit(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short i = 0;    // our name

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_LPTR) {
            MenuPtr[i].Status &= ~DDMI_TICKED;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    switch (WhichDisplay) {
    case 0:
        MenuPtr[1].Status |= DDMI_TICKED;
        break;
    case 1:
        MenuPtr[2].Status |= DDMI_TICKED;
        break;
    case 2:
        MenuPtr[3].Status |= DDMI_TICKED;
        break;
    case 3:
        MenuPtr[4].Status |= DDMI_TICKED;
        break;
    case 4:
        MenuPtr[5].Status |= DDMI_TICKED;
        break;
    case 5:
        MenuPtr[6].Status |= DDMI_TICKED;
        break;
    case 6:
        MenuPtr[7].Status |= DDMI_TICKED;
        break;
    }
    return MENU_DDM_STAY;
}

/*
================
Draw_ShadedBarSpecial

The two dark bars at the bottom, behind the chosen player and his numbers
================
*/
void Draw_ShadedBarSpecial(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(34, 364, 572, 26, 50);
    DoTransFill(34, 390, 572, 40, 25);
}

/*
================
DisplayVar1Ten

Writes the name of what is shown into the middle of the room between two other texts
================
*/
static void DisplayVar1Ten(short x, short y, short w, short h, short tabrow)
{
    short Width;    // our name

    x = RetTextSize(1624, NULL, NULL) + 274;
    Width = 546 - RetTextSize(1623, NULL, NULL) - x;
    DoText(x + Width / 2, y, Var1[10], ALIGN_TOP);
}

static DROP_MENU_ITEM DisplayPosition[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, PopUp_PutTicksOn },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 608, Func_Defensive, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 970, Func_Possesion, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1683, Func_Distribution, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 610, Func_Attacking, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 243, Func_Performance, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM DisplayListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &PCVar3[1], Func_ChangeTeam, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1835, Func_Timeline, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 243, Func_Perf, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 917, Func_PitchAction, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_SPECIAL, { { 0, 0, 208, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var10, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var9, NULL },
    { M_SPECIAL, { { 0, 0, 162, 20 } }, DrawPlayerPanel_Special, Func_CheckForPressOnPitch },
    { M_NUMBER_SPTR, { { 10, 12, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_TEXT_SPTR, { { 34, 10, ALIGN_LEFT, 2 } }, Var7, NULL },
    { M_ICON_SPTR, { { 160, 10, ALIGN_RIGHT, 2 } }, Var8, NULL },
    { M_NUMBER_SPTR, { { 174, 12, ALIGN_CENTRE, 2 } }, Var11, NULL },
    { M_NUMBER_SPTR, { { 194, 12, ALIGN_CENTRE, 2 } }, Var12, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN31[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN31, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_ICON_IMM, { { 240, 98, ALIGN_TOPLEFT, 0 } }, (void *) I_PostMatchIcon, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 34, 80, 0, 20 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Draw_TheCoverage, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, PlacePlayers_Special, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, OverlayPlayers_Special, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 244, 74, ALIGN_TOPLEFT, 0 } }, (void *) I_PerfDiscShow1, NULL },
    { M_TEXT_IMM, { { 274, 74, ALIGN_TOPLEFT, 0 } }, (void *) 1624, NULL },
    { M_SPECIAL, { { 412, 74, 20, 10 } }, DisplayVar1Ten, NULL },
    { M_TEXT_IMM, { { 546, 74, ALIGN_TOPRIGHT, 0 } }, (void *) 1623, NULL },
    { M_ICON_IMM, { { 580, 74, ALIGN_TOPRIGHT, 0 } }, (void *) I_PerfDiscShow2, NULL },
    { M_SPECIAL, { { 34, 364, 572, 66 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 34, 364, 572, 26 } }, Draw_OutlineSpecial, NULL },
    { M_SPECIAL, { { 34, 364, 572, 26 } }, Draw_ShadedBarSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 40, 378, ALIGN_LEFT, 0 } }, Var3, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var5, NULL },
    { M_TEXT_SPTR, { { 213, 378, ALIGN_LEFT, 0 } }, &Var1[10], NULL },
    { M_NUMBER_SPTR, { { 386, 378, ALIGN_RIGHT, 0 } }, &Var3[1], NULL },
    { M_TEXT_PTR_CPTR, { { 406, 378, ALIGN_LEFT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_SPTR, { { 213, 378, ALIGN_RIGHT, 0 } }, &Var3[2], NULL },
    { M_ICON_SPTR, { { 223, 378, ALIGN_RIGHT, 0 } }, &Var3[3], NULL },
    { M_ICON_SPTR, { { 201, 378, ALIGN_RIGHT, 0 } }, &Var3[4], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_PTR_CPTR, { { 602, 378, ALIGN_RIGHT, 0 } }, PCVar3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[2], NULL },
    { M_TEXT_SPTR, { { 40, 400, ALIGN_LEFT, 0 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 40, 420, ALIGN_LEFT, 0 } }, &Var2[3], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[3], NULL },
    { M_TEXT_SPTR, { { 233, 400, ALIGN_LEFT, 0 } }, &Var2[1], NULL },
    { M_TEXT_SPTR, { { 233, 420, ALIGN_LEFT, 0 } }, &Var2[4], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[4], NULL },
    { M_TEXT_SPTR, { { 426, 400, ALIGN_LEFT, 0 } }, &Var2[2], NULL },
    { M_TEXT_SPTR, { { 426, 420, ALIGN_LEFT, 0 } }, &Var2[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 213, 400, ALIGN_RIGHT, 0 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 406, 400, ALIGN_RIGHT, 0 } }, &Var4[1], NULL },
    { M_NUMBER_SPTR, { { 599, 400, ALIGN_RIGHT, 0 } }, &Var4[2], NULL },
    { M_NUMBER_SPTR, { { 213, 420, ALIGN_RIGHT, 0 } }, &Var4[3], NULL },
    { M_NUMBER_SPTR, { { 406, 420, ALIGN_RIGHT, 0 } }, &Var4[4], NULL },
    { M_NUMBER_SPTR, { { 599, 420, ALIGN_RIGHT, 0 } }, &Var4[5], NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 20 } }, (void *) 2644, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayPosition, NULL },
    { EXMTP_BUTTON_LPTR, { { 234, 457, 169, 20 } }, &Var5[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayOptions, NULL },
    { EXMTP_BUTTON_IMM, { { 403, 457, 169, 20 } }, (void *) 623, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, DisplayListBar, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
