// s_mn1.c -- the pause menu for players' abilities and set-piece takers

#include "common.h"

extern short Func_Perf(PM_HotspotInfoT *HSInfo);
extern short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
extern short Func_Done(PM_HotspotInfoT *HSInfo);
static void DrawShadedLines(void);
static void DrawStatGraphs(void);
static short Func_SelectPlayer(PM_HotspotInfoT *HSInfo);
static short Func_ChangeTeamViewing(PM_HotspotInfoT *HSInfo);
static short Func_DataToPlayerData(PM_HotspotInfoT *HSInfo);
static short Func_ChangeStatViewing(PM_HotspotInfoT *HSInfo);
static short Func_SelectCapt(PM_HotspotInfoT *HSInfo);
static short Func_SelectCorn(PM_HotspotInfoT *HSInfo);
static short Func_SelectPen(PM_HotspotInfoT *HSInfo);
static short Func_SelectFreeK(PM_HotspotInfoT *HSInfo);

short StatTable[] = { 41, 42, 43, 44, 45, 46, 48, 55, 54, 49 };
short RightPanelViewing;
static char String1[200];
static char String2[60];
static char String3[60];
static char String4[60];
static char String5[50];
static short TeamViewing;
static EnterGameInfoT *GameInfo;
static ExitGameInfoT *ExitInfo;    // nothing reads it
static Football_PlayerMatchRecordT Record;
static short StatViewing;
static short PlayerViewing;
static short PlayerSelected;
static short OldHS_ID;
static short YourTeam;

/*
================
GetShortStatText

The short label for an ability's full text number, or -1 if it has none
================
*/
short GetShortStatText(short LongText)
{
    short ShortText;

    ShortText = -1;
    switch (LongText) {
    case 41:
        ShortText = 475;
        break;
    case 42:
        ShortText = 476;
        break;
    case 43:
        ShortText = 477;
        break;
    case 44:
        ShortText = 478;
        break;
    case 45:
        ShortText = 479;
        break;
    case 46:
        ShortText = 480;
        break;
    case 48:
        ShortText = 482;
        break;
    case 55:
        ShortText = 489;
        break;
    case 54:
        ShortText = 488;
        break;
    case 49:
        ShortText = 483;
        break;
    }
    return ShortText;
}

/*
================
GetStatForPlayer

One ability of a player of the team that is being viewed, chosen by the ability's text number
================
*/
short GetStatForPlayer(short Player, short Stat)
{
    short Num;

    switch (Stat) {
    case 41:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Keeping;
        break;
    case 42:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Heading;
        break;
    case 43:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Tackling;
        break;
    case 44:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Passing;
        break;
    case 45:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Shooting;
        break;
    case 46:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Dribbling;
        break;
    case 48:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Deadball;
        break;
    case 55:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Composure;
        break;
    case 54:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Leadership;
        break;
    case 49:
        Num = GameInfo->TeamInfo[TeamViewing].PlayerInfo[Player].Stats.Real_Pace;
        break;
    }
    return Num;
}

/*
================
DrawShadedLines

Draws alternating rows behind the left, centre and right letters of the players
================
*/
static void DrawShadedLines(void)
{
    short i;
    short style;

    style = PM_BTN_BLACK50PANEL;
    GameInfo = GetEnterInfo();

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        PM_DrawButton(174, i * 18 + 102, 50, 18, style);

        if (style == PM_BTN_BLACK50PANEL) {
            style = PM_BTN_TRANSPARENT;
        } else {
            style = PM_BTN_BLACK50PANEL;
        }
    }
}

/*
================
DrawStatGraphs

Draws the bar of the chosen ability for each player in the squad list
================
*/
static void DrawStatGraphs(void)
{
    short i;
    short Width;    // our name

    for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
        PM_DoShadedFill(230, i * 18 + 103, 114, 16,
                73, 73, 73, 128, 128, 128, 73, 73, 73, 73, 73, 73);

        Width = GetStatForPlayer(Football_GetPlayerInPosition(TeamViewing, i), StatTable[StatViewing]) * 110 / 100;
        PM_DoShadedFill(232, i * 18 + 105, Width, 12,
                130, 62, 62, 145, 119, 43, 130, 62, 62, 145, 119, 43);
        PM_DoBox(232, i * 18 + 105, Width, 12, 2);
    }
}

/*
================
DrawPlayerStatGraphs

Draws the ten ability bars of the highlighted player on the right panel, with a green marker for the selected player if a different one is chosen
================
*/
void DrawPlayerStatGraphs(void)
{
    short i;
    short Width;    // our name
    short XPos;    // our name

    if (RightPanelViewing == 0) {
        for (i = 0; i < 10; i++) {
            PM_DoShadedFill(416, i * 18 + 103, 163, 16,
                    73, 73, 73, 128, 128, 128, 73, 73, 73, 73, 73, 73);

            Width = GetStatForPlayer(PlayerViewing, StatTable[i]) * 159 / 100;
            PM_DoShadedFill(418, i * 18 + 105, Width, 12,
                    130, 62, 62, 145, 119, 43, 130, 62, 62, 145, 119, 43);
            PM_DoBox(418, i * 18 + 105, Width, 12, 2);

            if (PlayerSelected != -1 && PlayerSelected != PlayerViewing) {
                XPos = GetStatForPlayer(PlayerSelected, StatTable[i]) * 159 / 100 + 418;
                PM_DoShadedFill(XPos, i * 18 + 105, 4, 12,
                        0, 128, 0, 0, 128, 0, 0, 128, 0, 0, 128, 0);
                PM_DoBox(XPos, i * 18 + 105, 4, 12, 2);
            }
        }
    }
}

/*
================
DrawPlayerCards

Draws the highlighted player's yellow and red cards on the right panel
================
*/
void DrawPlayerCards(void)
{
    if (Record.Cards == 1) {
        PM_DoShadedFill(382, 72, 15, 25,
                255, 255, 0, 255, 255, 0, 255, 255, 0, 136, 136, 0);
        PM_DoBox(382, 72, 15, 25, 2);
        return;
    }
    if (Record.Cards == 2) {
        PM_DoShadedFill(382, 72, 15, 25,
                255, 255, 0, 255, 255, 0, 255, 255, 0, 136, 136, 0);
        PM_DoBox(382, 72, 15, 25, 2);
        PM_DoShadedFill(387, 74, 15, 25,
                200, 0, 0, 200, 0, 0, 200, 0, 0, 136, 0, 0);
        PM_DoBox(387, 74, 15, 25, 2);
        return;
    }
    if (Record.Cards != 3) {
        return;
    }
    PM_DoShadedFill(387, 74, 15, 25,
            200, 0, 0, 200, 0, 0, 200, 0, 0, 136, 0, 0);
    PM_DoBox(387, 74, 15, 25, 2);
}

/*
================
Func_SelectPlayer

Highlights a player in the squad list to show his abilities, and selects or deselects him for comparison when chosen
================
*/
static short Func_SelectPlayer(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        if (HSInfo->ID != OldHS_ID) {
            PlayerViewing = Football_GetPlayerInPosition(TeamViewing, HSInfo->ID);
            OldHS_ID = HSInfo->ID;
            return PMR_REDRAW;
        }
        return PMR_NOEXIT;
    }

    if (PlayerSelected == Football_GetPlayerInPosition(TeamViewing, HSInfo->ID)) {
        PlayerSelected = -1;
    } else {
        PlayerSelected = Football_GetPlayerInPosition(TeamViewing, HSInfo->ID);
    }
    return PMR_REDRAW;
}

/*
================
Func_ChangeTeamViewing

Switches between the home and away squads
================
*/
static short Func_ChangeTeamViewing(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam == TRUE) {
        YourTeam = FALSE;
    } else {
        YourTeam = TRUE;
    }
    PlayerSelected = -1;
    TeamViewing ^= 1;
    return PMR_REDRAW;
}

/*
================
Func_DataToPlayerData

Switches the right panel between the player's abilities and the team's captain and set-piece takers when viewing the player's own team outside a
training match
================
*/
static short Func_DataToPlayerData(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (YourTeam && GameInfo->PlayOptions.WindCondition == 0) {
        if (RightPanelViewing == 0) {
            RightPanelViewing = 1;
        } else {
            RightPanelViewing = 0;
        }
    } else {
        RightPanelViewing = 0;
        return PMR_NOEXIT;
    }

    return PMR_EXIT;
}

/*
================
Func_ChangeStatViewing

Steps to the next ability for the squad bars, cycling through the first seven abilities, and shows player abilities on the right panel
================
*/
static short Func_ChangeStatViewing(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    StatViewing++;
    if (StatTable[StatViewing] >= 50) {
        StatViewing = 0;
    }

    RightPanelViewing = 0;
    return PMR_REDRAW;
}

/*
================
Func_SelectCapt

Makes one of the eleven players on the pitch the team's captain when viewing the player's own team
================
*/
static short Func_SelectCapt(PM_HotspotInfoT *HSInfo)
{
    short Player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (HSInfo->ID < 11) {
        Player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        Football_AssignCaptain(FootballTeam, Player);
    }
    return PMR_REDRAW;
}

/*
================
Func_SelectCorn

Makes one of the eleven players on the pitch the team's corner taker when viewing the player's own team
================
*/
static short Func_SelectCorn(PM_HotspotInfoT *HSInfo)
{
    short Player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (HSInfo->ID < 11) {
        Player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        Football_AssignCornerTaker(FootballTeam, Player);
    }
    return PMR_REDRAW;
}

/*
================
Func_SelectPen

Makes one of the eleven players on the pitch the team's penalty taker when viewing the player's own team
================
*/
static short Func_SelectPen(PM_HotspotInfoT *HSInfo)
{
    short Player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (HSInfo->ID < 11) {
        Player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        Football_AssignPenaltyTaker(FootballTeam, Player);
    }
    return PMR_REDRAW;
}

/*
================
Func_SelectFreeK

Makes one of the eleven players on the pitch the team's free-kick taker when viewing the player's own team
================
*/
static short Func_SelectFreeK(PM_HotspotInfoT *HSInfo)
{
    short Player;    // our name

    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (!YourTeam) {
        return PMR_NOEXIT;
    }

    if (HSInfo->ID < 11) {
        Player = Football_GetPlayerInPosition(FootballTeam, HSInfo->ID);
        Football_AssignDirectFreeKickTaker(FootballTeam, Player);
        Football_AssignFreeKickTaker(FootballTeam, Player);
    }
    return PMR_REDRAW;
}

PM_MenuItemT MenuS_MN1[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 18, 1, 1, PCVar1, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 22, 70, 200, 30, &PCVar1[1], NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawShadedLines, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 226, 102, 150, 288, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var7, NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 102, 150, 18, Var2, Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 111, 1, 1, Var6, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 111, 1, 1, PCVar2, NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 107, 1, 1, Var8, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 111, 1, 1, Var5, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[1], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 120, 150, 18, &Var2[1], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 129, 1, 1, &Var6[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 129, 1, 1, &PCVar2[1], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 125, 1, 1, &Var8[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 129, 1, 1, &Var5[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[2], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 138, 150, 18, &Var2[2], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 147, 1, 1, &Var6[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 147, 1, 1, &PCVar2[2], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 143, 1, 1, &Var8[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 147, 1, 1, &Var5[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[3], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 156, 150, 18, &Var2[3], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 165, 1, 1, &Var6[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 165, 1, 1, &PCVar2[3], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 161, 1, 1, &Var8[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 165, 1, 1, &Var5[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[4], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 174, 150, 18, &Var2[4], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 183, 1, 1, &Var6[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 183, 1, 1, &PCVar2[4], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 179, 1, 1, &Var8[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 183, 1, 1, &Var5[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[5], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 192, 150, 18, &Var2[5], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 201, 1, 1, &Var6[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 201, 1, 1, &PCVar2[5], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 197, 1, 1, &Var8[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 201, 1, 1, &Var5[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[6], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 210, 150, 18, &Var2[6], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 219, 1, 1, &Var6[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 219, 1, 1, &PCVar2[6], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 215, 1, 1, &Var8[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 219, 1, 1, &Var5[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[7], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 228, 150, 18, &Var2[7], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 237, 1, 1, &Var6[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 237, 1, 1, &PCVar2[7], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 233, 1, 1, &Var8[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 237, 1, 1, &Var5[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[8], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 246, 150, 18, &Var2[8], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 255, 1, 1, &Var6[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 255, 1, 1, &PCVar2[8], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 251, 1, 1, &Var8[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 255, 1, 1, &Var5[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[9], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 264, 150, 18, &Var2[9], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 273, 1, 1, &Var6[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 273, 1, 1, &PCVar2[9], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 269, 1, 1, &Var8[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 273, 1, 1, &Var5[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[10], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 282, 150, 18, &Var2[10], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 291, 1, 1, &Var6[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 291, 1, 1, &PCVar2[10], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 287, 1, 1, &Var8[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 291, 1, 1, &Var5[10], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[11], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 300, 150, 18, &Var2[11], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 309, 1, 1, &Var6[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 309, 1, 1, &PCVar2[11], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 305, 1, 1, &Var8[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 309, 1, 1, &Var5[11], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[12], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 318, 150, 18, &Var2[12], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 327, 1, 1, &Var6[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 327, 1, 1, &PCVar2[12], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 323, 1, 1, &Var8[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 327, 1, 1, &Var5[12], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[13], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 336, 150, 18, &Var2[13], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 345, 1, 1, &Var6[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 345, 1, 1, &PCVar2[13], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 341, 1, 1, &Var8[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 345, 1, 1, &Var5[13], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[14], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 354, 150, 18, &Var2[14], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 363, 1, 1, &Var6[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 363, 1, 1, &PCVar2[14], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 359, 1, 1, &Var8[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 363, 1, 1, &Var5[14], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var7[15], NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 22, 372, 150, 18, &Var2[15], Func_SelectPlayer },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 44, 381, 1, 1, &Var6[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 46, 381, 1, 1, &PCVar2[15], NULL },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 178, 377, 1, 1, &Var8[15], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 346, 381, 1, 1, &Var5[15], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 226, 70, 150, 30, Var1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawStatGraphs, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_TRANSPARENT, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 378, 70, 237, 320, (void *) -1, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 416, 85, 1, 1, &PCVar1[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 111, 1, 1, Var3, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 111, 1, 1, Var4, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 129, 1, 1, &Var3[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 129, 1, 1, &Var4[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 147, 1, 1, &Var3[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 147, 1, 1, &Var4[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 165, 1, 1, &Var3[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 165, 1, 1, &Var4[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 183, 1, 1, &Var3[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 183, 1, 1, &Var4[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 201, 1, 1, &Var3[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 201, 1, 1, &Var4[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 219, 1, 1, &Var3[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 219, 1, 1, &Var4[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 237, 1, 1, &Var3[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 237, 1, 1, &Var4[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 255, 1, 1, &Var3[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 255, 1, 1, &Var4[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 382, 273, 1, 1, &Var3[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 581, 273, 1, 1, &Var4[9], NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawPlayerStatGraphs, NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_FLAGS, PMD_SPTR, 15, 0, 0, 0, 0, Var9, NULL },
    { PMI_BUTTONSTYLE, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var9[1], NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 102, 42, 18, Var10, Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 102, 42, 18, Var11, Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 102, 42, 18, Var12, Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 102, 42, 18, Var13, Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 120, 42, 18, &Var10[1], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 120, 42, 18, &Var11[1], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 120, 42, 18, &Var12[1], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 120, 42, 18, &Var13[1], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 138, 42, 18, &Var10[2], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 138, 42, 18, &Var11[2], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 138, 42, 18, &Var12[2], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 138, 42, 18, &Var13[2], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 156, 42, 18, &Var10[3], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 156, 42, 18, &Var11[3], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 156, 42, 18, &Var12[3], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 156, 42, 18, &Var13[3], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 174, 42, 18, &Var10[4], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 174, 42, 18, &Var11[4], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 174, 42, 18, &Var12[4], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 174, 42, 18, &Var13[4], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 192, 42, 18, &Var10[5], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 192, 42, 18, &Var11[5], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 192, 42, 18, &Var12[5], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 192, 42, 18, &Var13[5], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 210, 42, 18, &Var10[6], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 210, 42, 18, &Var11[6], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 210, 42, 18, &Var12[6], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 210, 42, 18, &Var13[6], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 228, 42, 18, &Var10[7], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 228, 42, 18, &Var11[7], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 228, 42, 18, &Var12[7], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 228, 42, 18, &Var13[7], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 246, 42, 18, &Var10[8], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 246, 42, 18, &Var11[8], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 246, 42, 18, &Var12[8], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 246, 42, 18, &Var13[8], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 264, 42, 18, &Var10[9], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 264, 42, 18, &Var11[9], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 264, 42, 18, &Var12[9], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 264, 42, 18, &Var13[9], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 282, 42, 18, &Var10[10], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 282, 42, 18, &Var11[10], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 282, 42, 18, &Var12[10], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 282, 42, 18, &Var13[10], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 300, 42, 18, &Var10[11], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 300, 42, 18, &Var11[11], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 300, 42, 18, &Var12[11], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 300, 42, 18, &Var13[11], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 318, 42, 18, &Var10[12], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 318, 42, 18, &Var11[12], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 318, 42, 18, &Var12[12], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 318, 42, 18, &Var13[12], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 336, 42, 18, &Var10[13], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 336, 42, 18, &Var11[13], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 336, 42, 18, &Var12[13], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 336, 42, 18, &Var13[13], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 354, 42, 18, &Var10[14], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 354, 42, 18, &Var11[14], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 354, 42, 18, &Var12[14], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 354, 42, 18, &Var13[14], Func_SelectFreeK },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 406, 372, 42, 18, &Var10[15], Func_SelectCapt },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 450, 372, 42, 18, &Var11[15], Func_SelectCorn },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 494, 372, 42, 18, &Var12[15], Func_SelectPen },
    { PMI_GRAPHIC, PMD_SPTR, PMA_DRAW, 538, 372, 42, 18, &Var13[15], Func_SelectFreeK },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_NONE, NULL },
    { PMI_FLAGS, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 382, 309, 1, 1, &PCVar1[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 382, 345, 1, 1, &PCVar1[4], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 382, 381, 1, 1, &PCVar1[5], NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawPlayerCards, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 496, 85, 1, 1, Var14, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_SOLID, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 20, 399, 200, 20, &PCVar1[6], Func_ChangeTeamViewing },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 220, 399, 200, 20, Var1, Func_ChangeStatViewing },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var15, NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 420, 399, 200, 20, &Var1[1], Func_DataToPlayerData },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_BUTTONSTYLE, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) PM_BTN_SOLID, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[18], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 20, 420, 200, 20, &Var1[49], Func_HomeTactics },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[19], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 420, 200, 20, (void *) 1836, Func_GameAction },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[20], NULL },
    { PMI_TEXT, PMD_TEXT_SPTR, PMA_DRAW, 420, 420, 200, 20, &Var1[48], Func_AwayTactics },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 440, 200, 20, (void *) 1205, Func_PlayerStats },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[21], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 220, 440, 200, 20, (void *) 2509, Func_Overview },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[22], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 420, 440, 200, 20, (void *) 1490, Func_Perf },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[23], NULL },
    { PMI_TEXT, PMD_TEXT_IMM, PMA_DRAW, 20, 460, 600, 20, (void *) 75, Func_Done },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_END, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL }
};

/*
================
IGPlayerAbilityStatsMenu

Runs the in-game player abilities menu, showing the squad's chosen ability bars alongside either the highlighted player's ten abilities and match
stats or the captain and set-piece taker selectors
================
*/
void IGPlayerAbilityStatsMenu(void)
{
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    short PlayerNumber;
    short i;

    GameInfo = GetEnterInfo();
    ExitInfo = GetExitInfo();

    Var1[18] = 0;
    Var1[19] = 0;
    Var1[20] = 0;
    Var1[21] = 0;
    Var1[22] = 0;
    Var1[23] = 0;

    if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[49] = 1557;
        Var1[48] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[49] = 261;
        Var1[48] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[49] = 261;
        Var1[48] = 261;
    }

    for (i = 0; i < 16; i++) {
        PCVar2[i] = GetTextAddr(-1);
        Var2[i] = -1;
    }

    if (GameInfo->PlayOptions.WindCondition != 1) {
        Var15[0] = 0;
    } else {
        Var15[0] = 2;
    }

    Football_GetScore(&HomeScore, &AwayScore, &HomeAgg, &AwayAgg);
    if (HomeAgg != -1) {
        sprintf(String1, "%s %d (%d) - (%d) %d %s   %d %s", GameInfo->TeamInfo[0].Name, HomeScore, HomeAgg, AwayAgg, AwayScore,
                GameInfo->TeamInfo[1].Name, GetTimeSeconds() / 60, GetTextAddr(1448));
    } else {
        sprintf(String1, "%s %d - %d %s   %d %s", GameInfo->TeamInfo[0].Name, HomeScore, AwayScore, GameInfo->TeamInfo[1].Name,
                GetTimeSeconds() / 60, GetTextAddr(1448));
    }
    PCVar1[0] = String1;

    if (GameInfo->TeamInfo[0].HumanManaged != OFF) {
        TeamViewing = 0;
    } else {
        TeamViewing = 1;
    }
    YourTeam = TRUE;

    if (RightPanelViewing == 0) {
        Var9[0] = 1;
        Var9[1] = PM_BTN_NONE;
    } else {
        Var9[0] = 0;
        Var9[1] = PM_BTN_TRANSPARENT;
    }

    PlayerSelected = -1;
    StatViewing = 0;
    PlayerViewing = 0;
    OldHS_ID = 0;
    Football_GetPlayerMatchRecord(&Record, TeamViewing, 0);

    PM_MenuInit(MenuS_MN1);

    do {
        PCVar1[1] = GameInfo->TeamInfo[TeamViewing].Name;
        if (TeamViewing == 0) {
            sprintf(String5, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[1].Name);
        } else {
            sprintf(String5, "%s %s", GetTextAddr(1401), GameInfo->TeamInfo[0].Name);
        }
        PCVar1[6] = String5;

        Var1[0] = StatTable[StatViewing];
        if (RightPanelViewing == 0) {
            Var1[1] = 634;
        } else {
            Var1[1] = 574;
        }

        for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
            PlayerNumber = Football_GetPlayerInPosition(TeamViewing, i);
            Var2[i] = GameInfo->TeamInfo[TeamViewing].PlayerInfo[PlayerNumber].PlayerType;
            Var8[i] = PlayerNumber + TeamViewing * 16;
            PCVar2[i] = Football_PlayerSurname(TeamViewing, PlayerNumber);
            Var5[i] = GetStatForPlayer(PlayerNumber, StatTable[StatViewing]);
            Var6[i] = PlayerNumber + 1;
            if (PlayerNumber == PlayerSelected) {
                Var7[i] = 1;
            } else if (!Football_SubstitutionsAllowed && i >= 11) {
                Var7[i] = 9;
            } else {
                Var7[i] = 0;
            }
        }

        if (RightPanelViewing == 0) {
            PCVar1[2] = Football_PlayerSurname(TeamViewing, PlayerViewing);
            // BUG: StatTable has only 10 entries, so iterations 10 to 15 read past its end
            for (i = 0; i < 16; i++) {
                Var3[i] = GetShortStatText(StatTable[i]);
                Var4[i] = GetStatForPlayer(PlayerViewing, StatTable[i]);
                Var10[i] = 0;
                Var11[i] = 0;
                Var12[i] = 0;
                Var13[i] = 0;
            }

            Football_GetPlayerMatchRecord(&Record, TeamViewing, PlayerViewing);
            sprintf(String2, "%s : %d", GetTextAddr(243), Record.Performance);
            PCVar1[3] = String2;
            sprintf(String3, "%s : %d", GetTextAddr(413), Record.Goals);
            PCVar1[4] = String3;
            sprintf(String4, "%s : %d", GetTextAddr(72), Record.Condition + 100);
            PCVar1[5] = String4;
        } else {
            PCVar1[2] = GetTextAddr(-1);
            for (i = 0; i < 16; i++) {
                Var3[i] = -1;
                Var4[i] = -32768;
            }
            PCVar1[3] = GetTextAddr(-1);
            PCVar1[4] = GetTextAddr(-1);
            PCVar1[5] = GetTextAddr(-1);

            for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
                PlayerNumber = Football_GetPlayerInPosition(TeamViewing, i);
                if (Football_IsPlayerCaptain(FootballTeam, PlayerNumber)) {
                    Var10[i] = 10;
                } else {
                    Var10[i] = 0;
                }
                if (Football_IsPlayerCornerTaker(FootballTeam, PlayerNumber)) {
                    Var11[i] = 11;
                } else {
                    Var11[i] = 0;
                }
                if (Football_IsPlayerPenaltyTaker(FootballTeam, PlayerNumber)) {
                    Var12[i] = 16;
                } else {
                    Var12[i] = 0;
                }
                if (Football_IsPlayerDirectFreeKickTaker(FootballTeam, PlayerNumber)) {
                    Var13[i] = 15;
                } else {
                    Var13[i] = 0;
                }
            }
        }

        if (!Check.Captain) {
            Var14[0] = 979;
        } else if (!Check.PenTaker) {
            Var14[0] = 980;
        } else if (!Check.FrkTaker) {
            Var14[0] = 982;
        } else if (!Check.CornTaker) {
            Var14[0] = 983;
        } else if (!Check.FullTeam) {
            Var14[0] = 1816;
        } else {
            Var14[0] = -1;
        }

        Check.Captain = TRUE;
        Check.PenTaker = TRUE;
        Check.FrkTaker = TRUE;
        Check.CornTaker = TRUE;
        Check.FullTeam = TRUE;
        Check.Keeper = TRUE;

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
