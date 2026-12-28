// s_mn4.c -- the pause-menu page for swapping players in a practice match

#include "common.h"

extern short Func_Perf(PM_HotspotInfoT *HSInfo);
extern short Func_PlayerStats(PM_HotspotInfoT *HSInfo);
extern short Func_Done(PM_HotspotInfoT *HSInfo);
static short Func_SelectPlayer1(PM_HotspotInfoT *HSInfo);
static short Func_SelectPlayer2(PM_HotspotInfoT *HSInfo);
static void DrawShadedLines(void);

static EnterGameInfoT *GameInfo;
static ExitGameInfoT *GameInfo2;    // unused in the original as well
static short PlayerSelected;
static short PlayerSelectedTeam;

/*
================
SwapPlayersInGame

Exchanges two players between or within the teams during a practice match, updating their match state and on-pitch status. Player1 and Player2
are line-up slots (0 to 10 on the pitch, 11 to 15 on the bench) and Team1 and Team2 are 0 for home or 1 for away.
================
*/
void SwapPlayersInGame(short Player1, short Team1, short Player2, short Team2)
{
    PlayerInfoT TempName;
    spinfo TempStructure;
    long temp_long;
    short temp;    // our name

    GameInfo = GetEnterInfo();

    if (Team1 != Team2) {
        memcpy(&TempName, &GameInfo->TeamInfo[Team1].PlayerInfo[position_swap_table[Team1][Player1] - Team1 * 16], sizeof(PlayerInfoT));
        memcpy(&GameInfo->TeamInfo[Team1].PlayerInfo[position_swap_table[Team1][Player1] - Team1 * 16],
                &GameInfo->TeamInfo[Team2].PlayerInfo[position_swap_table[Team2][Player2] - Team2 * 16], sizeof(PlayerInfoT));
        memcpy(&GameInfo->TeamInfo[Team2].PlayerInfo[position_swap_table[Team2][Player2] - Team2 * 16], &TempName, sizeof(PlayerInfoT));

        memcpy(&TempStructure, &sprite[position_swap_table[Team1][Player1]], sizeof(spinfo));
        memcpy(&sprite[position_swap_table[Team1][Player1]], &sprite[position_swap_table[Team2][Player2]], sizeof(spinfo));
        memcpy(&sprite[position_swap_table[Team2][Player2]], &TempStructure, sizeof(spinfo));

        sprite[position_swap_table[Team1][Player1]].Performance = 0;
        sprite[position_swap_table[Team2][Player2]].Performance = 0;

        temp = sprite[position_swap_table[Team1][Player1]].action;
        sprite[position_swap_table[Team1][Player1]].action = sprite[position_swap_table[Team2][Player2]].action;
        sprite[position_swap_table[Team2][Player2]].action = temp;

        temp_long = sprite[position_swap_table[Team1][Player1]].xpos_long;
        sprite[position_swap_table[Team1][Player1]].xpos_long = sprite[position_swap_table[Team2][Player2]].xpos_long;
        sprite[position_swap_table[Team2][Player2]].xpos_long = temp_long;

        temp_long = sprite[position_swap_table[Team1][Player1]].ypos_long;
        sprite[position_swap_table[Team1][Player1]].ypos_long = sprite[position_swap_table[Team2][Player2]].ypos_long;
        sprite[position_swap_table[Team2][Player2]].ypos_long = temp_long;

        temp = sprite[position_swap_table[Team1][Player1]].xpos;
        sprite[position_swap_table[Team1][Player1]].xpos = sprite[position_swap_table[Team2][Player2]].xpos;
        sprite[position_swap_table[Team2][Player2]].xpos = temp;

        temp = sprite[position_swap_table[Team1][Player1]].ypos;
        sprite[position_swap_table[Team1][Player1]].ypos = sprite[position_swap_table[Team2][Player2]].ypos;
        sprite[position_swap_table[Team2][Player2]].ypos = temp;

        // BUG: swaps xpos a second time, leaving both players' xpos unchanged
        temp = sprite[position_swap_table[Team1][Player1]].xpos;
        sprite[position_swap_table[Team1][Player1]].xpos = sprite[position_swap_table[Team2][Player2]].xpos;
        sprite[position_swap_table[Team2][Player2]].xpos = temp;

        temp = sprite[position_swap_table[Team1][Player1]].targetx;
        sprite[position_swap_table[Team1][Player1]].targetx = sprite[position_swap_table[Team2][Player2]].targetx;
        sprite[position_swap_table[Team2][Player2]].targetx = temp;

        temp = sprite[position_swap_table[Team1][Player1]].targety;
        sprite[position_swap_table[Team1][Player1]].targety = sprite[position_swap_table[Team2][Player2]].targety;
        sprite[position_swap_table[Team2][Player2]].targety = temp;

        temp = sprite[position_swap_table[Team1][Player1]].tacticx;
        sprite[position_swap_table[Team1][Player1]].tacticx = sprite[position_swap_table[Team2][Player2]].tacticx;
        sprite[position_swap_table[Team2][Player2]].tacticx = temp;

        temp = sprite[position_swap_table[Team1][Player1]].tacticy;
        sprite[position_swap_table[Team1][Player1]].tacticy = sprite[position_swap_table[Team2][Player2]].tacticy;
        sprite[position_swap_table[Team2][Player2]].tacticy = temp;

        if (Player1 < 11 && Player2 >= 11) {
            sprite[position_swap_table[Team2][Player2]].disabled = 1;
            sprite[position_swap_table[Team2][Player2]].Performance = 0;
            sprite[position_swap_table[Team1][Player1]].disabled = 0;
            sprite[position_swap_table[Team1][Player1]].Performance = 50;
        } else if (Player2 < 11 && Player1 >= 11) {
            sprite[position_swap_table[Team1][Player1]].disabled = 1;
            sprite[position_swap_table[Team1][Player1]].Performance = 0;
            sprite[position_swap_table[Team2][Player2]].disabled = 0;
            sprite[position_swap_table[Team2][Player2]].Performance = 50;
        } else if (Player1 < 11 && Player2 < 11) {
            sprite[position_swap_table[Team1][Player1]].Performance = 50;
            sprite[position_swap_table[Team2][Player2]].Performance = 50;
        }
    } else if (Player1 != Player2) {
        sprite[position_swap_table[Team1][Player1]].Performance = 0;
        sprite[position_swap_table[Team1][Player2]].Performance = 0;

        if (Player1 < 11 && Player2 >= 11) {
            sprite[position_swap_table[Team1][Player1]].disabled = 1;
            sprite[position_swap_table[Team1][Player2]].disabled = 0;
            sprite[position_swap_table[Team1][Player2]].Performance = 50;

            sprite[position_swap_table[Team1][Player2]].action = sprite[position_swap_table[Team1][Player1]].action;
            sprite[position_swap_table[Team1][Player2]].xpos_long = sprite[position_swap_table[Team1][Player1]].xpos_long;
            sprite[position_swap_table[Team1][Player2]].ypos_long = sprite[position_swap_table[Team1][Player1]].ypos_long;
            sprite[position_swap_table[Team1][Player2]].xpos = sprite[position_swap_table[Team1][Player1]].xpos;
            sprite[position_swap_table[Team1][Player2]].ypos = sprite[position_swap_table[Team1][Player1]].ypos;
            sprite[position_swap_table[Team1][Player2]].targetx = sprite[position_swap_table[Team1][Player1]].targetx;
            sprite[position_swap_table[Team1][Player2]].targety = sprite[position_swap_table[Team1][Player1]].targety;
            sprite[position_swap_table[Team1][Player2]].tacticx = sprite[position_swap_table[Team1][Player1]].tacticx;
            sprite[position_swap_table[Team1][Player2]].tacticy = sprite[position_swap_table[Team1][Player1]].tacticy;
        } else if (Player2 < 11 && Player1 >= 11) {
            sprite[position_swap_table[Team2][Player2]].disabled = 1;
            sprite[position_swap_table[Team1][Player1]].disabled = 0;
            sprite[position_swap_table[Team1][Player1]].Performance = 50;

            sprite[position_swap_table[Team1][Player1]].action = sprite[position_swap_table[Team2][Player2]].action;
            sprite[position_swap_table[Team1][Player1]].xpos_long = sprite[position_swap_table[Team2][Player2]].xpos_long;
            sprite[position_swap_table[Team1][Player1]].ypos_long = sprite[position_swap_table[Team2][Player2]].ypos_long;
            sprite[position_swap_table[Team1][Player1]].xpos = sprite[position_swap_table[Team2][Player2]].xpos;
            sprite[position_swap_table[Team1][Player1]].ypos = sprite[position_swap_table[Team2][Player2]].ypos;
            sprite[position_swap_table[Team1][Player1]].targetx = sprite[position_swap_table[Team2][Player2]].targetx;
            sprite[position_swap_table[Team1][Player1]].targety = sprite[position_swap_table[Team2][Player2]].targety;
            sprite[position_swap_table[Team1][Player1]].tacticx = sprite[position_swap_table[Team2][Player2]].tacticx;
            sprite[position_swap_table[Team1][Player1]].tacticy = sprite[position_swap_table[Team2][Player2]].tacticy;
        } else if (Player1 < 11 && Player2 < 11) {
            sprite[position_swap_table[Team1][Player1]].Performance = 50;
            sprite[position_swap_table[Team2][Player2]].Performance = 50;
        }

        Football_SwapPlayerPositions(Team1, position_swap_table[Team1][Player1] - Team1 * 16, position_swap_table[Team1][Player2] - Team1 * 16);
    }
}

/*
================
Func_SelectPlayer1

Selects a player from the home squad, or swaps him with the previously selected player
================
*/
static short Func_SelectPlayer1(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (PlayerSelected == -1) {
        PlayerSelected = HSInfo->ID;
        PlayerSelectedTeam = 0;
    } else {
        SwapPlayersInGame(PlayerSelected, PlayerSelectedTeam, HSInfo->ID, 0);
        PlayerSelected = -1;
    }
    return PMR_REDRAW;
}

/*
================
Func_SelectPlayer2

Selects a player from the away squad, or swaps him with the previously selected player
================
*/
static short Func_SelectPlayer2(PM_HotspotInfoT *HSInfo)
{
    if (HSInfo->Status != PMHS_RELEASE) {
        return PMR_NOEXIT;
    }

    if (PlayerSelected == -1) {
        PlayerSelected = HSInfo->ID;
        PlayerSelectedTeam = 1;
    } else {
        SwapPlayersInGame(PlayerSelected, PlayerSelectedTeam, HSInfo->ID, 1);
        PlayerSelected = -1;
    }
    return PMR_REDRAW;
}

/*
================
DrawShadedLines

Draws alternating dark and light rows behind both teams' left/centre/right and performance columns, with a gap before the substitutes
================
*/
static void DrawShadedLines(void)
{
    short i;
    short z;
    short style;

    style = PM_BTN_BLACK50PANEL;
    GameInfo = GetEnterInfo();

    for (i = 0; i < 16; i++) {
        if (i >= 11) {
            z = 1;
        } else {
            z = 0;
        }

        PM_DrawButton(230, (i + z) * 18 + 102, 80, 18, style);
        PM_DrawButton(480, (i + z) * 18 + 102, 80, 18, style);

        if (style == PM_BTN_BLACK50PANEL) {
            style = PM_BTN_TRANSPARENT;
        } else {
            style = PM_BTN_BLACK50PANEL;
        }
    }
}

PM_MenuItemT MenuS_MN4[] = {
    { PMI_BACKGROUND, PMD_IMM, PMA_STATIC, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_HOTSPOT, PMD_NONE, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) 0x100, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_CENTRE | PM_MIDDLE), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 320, 18, 1, 1, PCVar1, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_TOP), NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 80, 70, 1, 1, PCVar4, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 330, 70, 1, 1, &PCVar4[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_SPECIAL, PMD_FUNCTION, PMA_DRAW, 0, 0, 0, 0, DrawShadedLines, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var1, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 102, 150, 18, Var2, Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 107, 1, 1, Var3, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 111, 1, 1, PCVar2, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 111, 1, 1, Var7, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 111, 1, 1, Var9, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 120, 150, 18, &Var2[1], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 125, 1, 1, &Var3[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 129, 1, 1, &PCVar2[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 129, 1, 1, &Var7[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 129, 1, 1, &Var9[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 138, 150, 18, &Var2[2], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 143, 1, 1, &Var3[2], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 147, 1, 1, &PCVar2[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 147, 1, 1, &Var7[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 147, 1, 1, &Var9[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 156, 150, 18, &Var2[3], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 161, 1, 1, &Var3[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 165, 1, 1, &PCVar2[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 165, 1, 1, &Var7[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 165, 1, 1, &Var9[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 174, 150, 18, &Var2[4], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 179, 1, 1, &Var3[4], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 183, 1, 1, &PCVar2[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 183, 1, 1, &Var7[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 183, 1, 1, &Var9[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 192, 150, 18, &Var2[5], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 197, 1, 1, &Var3[5], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 201, 1, 1, &PCVar2[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 201, 1, 1, &Var7[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 201, 1, 1, &Var9[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 210, 150, 18, &Var2[6], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 215, 1, 1, &Var3[6], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 219, 1, 1, &PCVar2[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 219, 1, 1, &Var7[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 219, 1, 1, &Var9[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 228, 150, 18, &Var2[7], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 233, 1, 1, &Var3[7], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 237, 1, 1, &PCVar2[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 237, 1, 1, &Var7[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 237, 1, 1, &Var9[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 246, 150, 18, &Var2[8], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 251, 1, 1, &Var3[8], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 255, 1, 1, &PCVar2[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 255, 1, 1, &Var7[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 255, 1, 1, &Var9[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 264, 150, 18, &Var2[9], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 269, 1, 1, &Var3[9], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 273, 1, 1, &PCVar2[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 273, 1, 1, &Var7[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 273, 1, 1, &Var9[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 282, 150, 18, &Var2[10], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 287, 1, 1, &Var3[10], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 291, 1, 1, &PCVar2[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 291, 1, 1, &Var7[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 291, 1, 1, &Var9[10], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 318, 150, 18, &Var2[11], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 323, 1, 1, &Var3[11], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 327, 1, 1, &PCVar2[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 327, 1, 1, &Var7[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 327, 1, 1, &Var9[11], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 336, 150, 18, &Var2[12], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 341, 1, 1, &Var3[12], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 345, 1, 1, &PCVar2[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 345, 1, 1, &Var7[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 345, 1, 1, &Var9[12], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 354, 150, 18, &Var2[13], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 359, 1, 1, &Var3[13], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 363, 1, 1, &PCVar2[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 363, 1, 1, &Var7[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 363, 1, 1, &Var9[13], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 372, 150, 18, &Var2[14], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 377, 1, 1, &Var3[14], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 381, 1, 1, &PCVar2[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 381, 1, 1, &Var7[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 381, 1, 1, &Var9[14], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var1[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 80, 390, 150, 18, &Var2[15], Func_SelectPlayer1 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 234, 395, 1, 1, &Var3[15], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 104, 399, 1, 1, &PCVar2[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 102, 399, 1, 1, &Var7[15], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 294, 399, 1, 1, &Var9[15], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, NULL, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, Var4, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 102, 150, 18, Var5, Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 107, 1, 1, Var6, NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 111, 1, 1, PCVar3, NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 111, 1, 1, Var8, NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 111, 1, 1, Var10, NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 1, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 120, 150, 18, &Var5[1], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 125, 1, 1, &Var6[1], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 129, 1, 1, &PCVar3[1], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 129, 1, 1, &Var8[1], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 129, 1, 1, &Var10[1], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 2, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 138, 150, 18, &Var5[2], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 143, 1, 1, &Var6[2], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 147, 1, 1, &PCVar3[2], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 147, 1, 1, &Var8[2], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 147, 1, 1, &Var10[2], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 3, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 156, 150, 18, &Var5[3], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 161, 1, 1, &Var6[3], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 165, 1, 1, &PCVar3[3], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 165, 1, 1, &Var8[3], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 165, 1, 1, &Var10[3], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 4, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 174, 150, 18, &Var5[4], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 179, 1, 1, &Var6[4], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 183, 1, 1, &PCVar3[4], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 183, 1, 1, &Var8[4], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 183, 1, 1, &Var10[4], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 5, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 192, 150, 18, &Var5[5], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 197, 1, 1, &Var6[5], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 201, 1, 1, &PCVar3[5], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 201, 1, 1, &Var8[5], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 201, 1, 1, &Var10[5], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 6, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 210, 150, 18, &Var5[6], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 215, 1, 1, &Var6[6], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 219, 1, 1, &PCVar3[6], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 219, 1, 1, &Var8[6], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 219, 1, 1, &Var10[6], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 7, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 228, 150, 18, &Var5[7], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 233, 1, 1, &Var6[7], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 237, 1, 1, &PCVar3[7], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 237, 1, 1, &Var8[7], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 237, 1, 1, &Var10[7], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 8, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 246, 150, 18, &Var5[8], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 251, 1, 1, &Var6[8], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 255, 1, 1, &PCVar3[8], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 255, 1, 1, &Var8[8], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 255, 1, 1, &Var10[8], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 9, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 264, 150, 18, &Var5[9], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 269, 1, 1, &Var6[9], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 273, 1, 1, &PCVar3[9], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 273, 1, 1, &Var8[9], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 273, 1, 1, &Var10[9], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 10, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 282, 150, 18, &Var5[10], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 287, 1, 1, &Var6[10], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 291, 1, 1, &PCVar3[10], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 291, 1, 1, &Var8[10], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 291, 1, 1, &Var10[10], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 11, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 318, 150, 18, &Var5[11], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 323, 1, 1, &Var6[11], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 327, 1, 1, &PCVar3[11], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 327, 1, 1, &Var8[11], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 327, 1, 1, &Var10[11], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 12, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 336, 150, 18, &Var5[12], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 341, 1, 1, &Var6[12], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 345, 1, 1, &PCVar3[12], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 345, 1, 1, &Var8[12], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 345, 1, 1, &Var10[12], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 13, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 354, 150, 18, &Var5[13], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 359, 1, 1, &Var6[13], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 363, 1, 1, &PCVar3[13], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 363, 1, 1, &Var8[13], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 363, 1, 1, &Var10[13], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 14, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 372, 150, 18, &Var5[14], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 377, 1, 1, &Var6[14], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 381, 1, 1, &PCVar3[14], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 381, 1, 1, &Var8[14], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 381, 1, 1, &Var10[14], NULL },
    { PMI_FONTCOLOUR, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, NULL, NULL },
    { PMI_HOTSPOTID, PMD_IMM, 15, 0, 0, 0, 0, (void *) 15, NULL },
    { PMI_FONTCOLOUR, PMD_SPTR, PMA_DRAW, 0, 0, 0, 0, &Var4[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_LEFT | PM_MIDDLE), NULL },
    { PMI_PLAYERPANEL, PMD_SPTR, PMA_DRAW, 330, 390, 150, 18, &Var5[15], Func_SelectPlayer2 },
    { PMI_LCR, PMD_SPTR, PMA_DRAW, 484, 395, 1, 1, &Var6[15], NULL },
    { PMI_TEXT, PMD_TEXT_PTR_CPTR, PMA_DRAW, 354, 399, 1, 1, &PCVar3[15], NULL },
    { PMI_ALIGN, PMD_IMM, PMA_DRAW, 0, 0, 0, 0, (void *) (PM_RIGHT | PM_MIDDLE), NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 352, 399, 1, 1, &Var8[15], NULL },
    { PMI_NUMBER, PMD_SPTR, PMA_DRAW, 544, 399, 1, 1, &Var10[15], NULL },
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
IGSwapMenu

Runs the practice-match pause menu that lists both squads side by side so players can be swapped within or between teams
================
*/
void IGSwapMenu(void)
{
    static char String1[100];
    short HomeScore;
    short AwayScore;
    short HomeAgg;
    short AwayAgg;
    short PlayerNumber;
    short i;
    Football_PlayerMatchRecordT Record;

    GameInfo = GetEnterInfo();
    Football_GetScore(&HomeScore, &AwayScore, &HomeAgg, &AwayAgg);
    sprintf(String1, "%s %d - %d %s", GameInfo->TeamInfo[0].Name, HomeScore, AwayScore, GameInfo->TeamInfo[1].Name);
    PCVar1[0] = String1;
    PlayerSelected = -1;

    Var1[21] = 0;
    if (GameInfo->PlayOptions.WindCondition == 1) {
        Var1[49] = 261;
        Var1[48] = 261;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged == OFF) {
        Var1[49] = 1557;
        Var1[48] = 261;
    } else if (GameInfo->TeamInfo[1].HumanManaged != OFF && GameInfo->TeamInfo[0].HumanManaged == OFF) {
        Var1[49] = 261;
        Var1[48] = 1557;
    } else if (GameInfo->TeamInfo[0].HumanManaged != OFF && GameInfo->TeamInfo[1].HumanManaged != OFF) {
        Var1[49] = 261;
        Var1[48] = 261;
    }

    PM_MenuInit(MenuS_MN4);

    PCVar4[0] = GameInfo->TeamInfo[0].Name;
    PCVar4[1] = GameInfo->TeamInfo[1].Name;

    Var1[18] = 0;
    Var1[19] = 0;
    Var1[20] = 0;
    Var1[21] = 0;
    Var1[22] = 0;
    Var1[23] = 0;

    do {
        for (i = 0; i < GameInfo->PlayOptions.NumAvailableSubs + 11; i++) {
            PlayerNumber = Football_GetPlayerInPosition(0, i);
            if (PlayerSelected == PlayerNumber) {
                Var1[i] = 1;
            } else {
                Var1[i] = 0;
            }
            PCVar2[i] = Football_PlayerSurname(0, PlayerNumber);
            Var7[i] = GameInfo->TeamInfo[0].PlayerInfo[PlayerNumber].Stats.Shirt;
            Var2[i] = GameInfo->TeamInfo[0].PlayerInfo[PlayerNumber].PlayerType;
            Var3[i] = PlayerNumber;
            Football_GetPlayerMatchRecord(&Record, 0, PlayerNumber);
            Var9[i] = Record.Performance;

            // BUG: tested before reading the away player's number, so both columns highlight from the home side
            if (PlayerSelected == PlayerNumber) {
                Var4[i] = 1;
            } else {
                Var4[i] = 0;
            }
            PlayerNumber = Football_GetPlayerInPosition(1, i);
            PCVar3[i] = Football_PlayerSurname(1, PlayerNumber);
            Var8[i] = GameInfo->TeamInfo[1].PlayerInfo[PlayerNumber].Stats.Shirt;
            Var5[i] = GameInfo->TeamInfo[1].PlayerInfo[PlayerNumber].PlayerType;
            Var6[i] = PlayerNumber + 16;
            Football_GetPlayerMatchRecord(&Record, 1, PlayerNumber);
            Var10[i] = Record.Performance;
        }

        PM_MenuDraw();
    } while (PM_MenuLoop() != 1);

    PM_MenuUninit();
}
