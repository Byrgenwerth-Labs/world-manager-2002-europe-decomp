// j_mn2.c -- the tactics designer, where the player moves his men on the pitch and gives them instructions

#include "common.h"

unsigned short AddHotspot(short XPos, short YPos, short XSize, short YSize, short AnimNum, short AlignType, short TabNum, short TabColNum,
        short TabRowNum, void *DataPtr, short (*FnPtr)(), short HelpFlag, short Type);

static short GetCorrectStatForOptionInternal(short player, short Option);
static short GetCorrectStatForOption(short player, short Option);
static short CreateCustomTactic(short CopyIntoFlag);
static void SwapPlayers(short player1, short player2);
static void PositionPlayer(short player, short new_col, short new_row);
static short SwapShirts(short TabRowNum);
static short Func_SwapShirtsA(HOTSPOT_ITEM *HS_Ptr);
static short Func_SwapShirtsB(HOTSPOT_ITEM *HS_Ptr);
static void ExtraStatsSpecial(short X, short Y, short W, short H, short TabRow);
static short Func_Help(HOTSPOT_ITEM *HS_Ptr);
static short Func_Controls(HOTSPOT_ITEM *HS_Ptr);
static void Feeds(short RotatedMouseX, short RotatedMouseY, short player_instructed);
static void PitchSquare2ScreenCoords(short *X, short *Y);
static void InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(short X, short Y, short x2, short y2, short CurveDirection);
static short Func_PopUpStyle(DROP_MENU_HEADER *DMHPtr);
static short Func_PopUpCustomTactic(DROP_MENU_HEADER *DMHPtr);
static short Func_PopUpTactic(DROP_MENU_HEADER *DMHPtr);
static short Func_SetDuties(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Column_1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Column_2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Column_3(HOTSPOT_ITEM *HS_Ptr);
static void UpdateExtraStats(void);
static short Func_PlayerName(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static void LogicalInfusion(short Startx, short Starty, short Width, short Height, short FrameNum);
static void JMN2Special2(short x, short y, short w, short h, short tabrow);
static void JMN2Special(short x, short y, short w, short h, short tabrow);
static void GoodbyeFromTheTacticsDesigner(void);
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow);

static short ScrollBase;
static short PlayerPositions[15][18];
static short OldFormation;
static short CurrentStyle;
static long PreviousMouseButtons;
static short WhatsHerNameThen;
static short WhereDidYouPickHerUpX;
static short WhereDidYouPickHerUpY;
static short PickUpTechnique;
static struct {
    short HighlightedPlayer;                        // 0x0
    short HighlightedInstruction;                   // 0x2
    short HotspotPlayer;                            // 0x4
    short CoveragePlayer;                           // 0x6
} TacticFlag;
static PlayerTacticsT *TacticCreation;
static short CardiganEruption;

static DROP_MENU_ITEM StyleBar[];
static DROP_MENU_ITEM CustomNumberBar[];
static MENU_ITEM WithStylePopUp[];
static DROP_MENU_ITEM TacticsBar[];
static SPECIAL_ANIMATION DismemberMe;
static MENU_ITEM JMN2_PlayerTable[];
static MENU_ITEM JMN2_PlayerTableInstructions[];
static MENU_ITEM JMN2_InstructionsHeadings[];

/*
================
GetCorrectStatForOptionInternal

One of a player's stats, by its place in Option2Stat[], or 0 for an unknown one. For goalkeepers keeping takes the place of dribbling, and spirit is
halved.
================
*/
static short GetCorrectStatForOptionInternal(short player, short Option)
{
    static short Option2Stat[15] = {
        STAT_PASSING, STAT_SHOOTING, STAT_TACKLING, STAT_HEADING, STAT_DRIBBLING,
        STAT_PACE, STAT_STAMINA, STAT_CONTROL, STAT_POWER, STAT_AGILITY,
        STAT_COMPOSURE, STAT_INTELLIGENCE, 101, STAT_VISION, STAT_SPIRIT
    };
    short ret;

    switch (Option2Stat[Option]) {
    case STAT_HEADING:
        ret = PMW_GetAbilityStat(player, STAT_HEADING);
        break;
    case STAT_TACKLING:
        ret = PMW_GetAbilityStat(player, STAT_TACKLING);
        break;
    case STAT_PASSING:
        ret = PMW_GetAbilityStat(player, STAT_PASSING);
        break;
    case STAT_SHOOTING:
        ret = PMW_GetAbilityStat(player, STAT_SHOOTING);
        break;
    case STAT_DRIBBLING:
        if (PMW_GetPositionType(player) == PTYPE_KPR) {
            ret = PMW_GetAbilityStat(player, STAT_KEEPING);
        } else {
            ret = PMW_GetAbilityStat(player, STAT_DRIBBLING);
        }
        break;
    case STAT_CONTROL:
        ret = PMW_GetAbilityStat(player, STAT_CONTROL);
        break;
    case STAT_PACE:
        ret = PMW_GetPhysicalStat(player, STAT_PACE);
        break;
    case STAT_POWER:
        ret = PMW_GetPhysicalStat(player, STAT_POWER);
        break;
    case STAT_STAMINA:
        ret = PMW_GetPhysicalStat(player, STAT_STAMINA);
        break;
    case STAT_VISION:
        ret = PMW_GetPhysicalStat(player, STAT_VISION);
        break;
    case STAT_COMPOSURE:
        ret = PMW_GetPhysicalStat(player, STAT_COMPOSURE);
        break;
    case STAT_INTELLIGENCE:
        ret = PMW_GetPersonalityStat(player, STAT_INTELLIGENCE);
        break;
    case STAT_SPIRIT:
        ret = PMW_GetPersonalityStat(player, STAT_SPIRIT) / 2;
        break;
    case 101:
        ret = PMW_GetExperience(player);
        break;
    case STAT_LEADERSHIP:
        return PMW_GetPersonalityStat(player, STAT_LEADERSHIP);
    case STAT_AGILITY:
        return PMW_GetPhysicalStat(player, STAT_AGILITY);
    default:
        ret = 0;
        printf("BLAME IT ON WIGGY IF IT DONT WORK!");
        break;
    }

    return ret;
}

/*
================
GetCorrectStatForOption

One of a player's stats, by its place in Option2Stat[], capped at 100
================
*/
static short GetCorrectStatForOption(short player, short Option)
{
    short stat;    // our name

    stat = GetCorrectStatForOptionInternal(player, Option);
    if (stat > 100) {
        stat = 100;
    }
    return stat;
}

/*
================
Func_PopUpStyle

Switches the current formation to the chosen style
================
*/
static short Func_PopUpStyle(DROP_MENU_HEADER *DMHPtr)
{
    CurrentStyle = DMHPtr->ItemID;
    OldFormation = HumanTacticNumber;
    HumanTacticNumber = DMHPtr->ItemID + (HumanTacticNumber / 5) * 5;
    return MENU_REDRAW;
}

/*
================
Func_PopUpCustomTactic

Switches to one of the player's three custom tactics if it has been set up
================
*/
static short Func_PopUpCustomTactic(DROP_MENU_HEADER *DMHPtr)
{
    short Row;

    Row = DMHPtr->ItemID;
    if (HumanTactics[Row][1].HoldX == 0 && HumanTactics[Row][2].HoldX == 0) {
        return MENU_NOEXIT;
    }

    OldFormation = HumanTacticNumber;
    HumanTacticNumber = Row + 40;
    return MENU_REDRAW;
}

static DROP_MENU_ITEM StyleBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 702, Func_PopUpStyle, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 703, Func_PopUpStyle, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 704, Func_PopUpStyle, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 705, Func_PopUpStyle, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 706, Func_PopUpStyle, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static DROP_MENU_ITEM CustomNumberBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1302, Func_PopUpCustomTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1303, Func_PopUpCustomTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1304, Func_PopUpCustomTactic, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM WithStylePopUp[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, StyleBar, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM WithCustomNumberPopUp[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CustomNumberBar, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Func_PopUpTactic

Switches to one of the eight built-in formations in the current style, or to the first custom tactic if it has been set up
================
*/
static short Func_PopUpTactic(DROP_MENU_HEADER *DMHPtr)
{
    short Row;

    Row = DMHPtr->ItemID;
    if (Row < 8) {
        OldFormation = HumanTacticNumber;
        HumanTacticNumber = CurrentStyle + Row * 5;
    } else {
        Row -= 8;
        if (HumanTactics[Row][1].HoldX == 0 && HumanTactics[Row][2].HoldX == 0) {
            return MENU_NOEXIT;
        }
        CurrentStyle = 0;
        OldFormation = HumanTacticNumber;
        HumanTacticNumber = 40;
    }

    return MENU_REDRAW;
}

static DROP_MENU_ITEM TacticsBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 267, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 268, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 269, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 270, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 271, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 272, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 583, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 584, Func_PopUpTactic, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1328, Func_PopUpTactic, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

/*
================
Init_J_MN2

Sets up the tactics designer menu. On entry it fills any missing first-team shirt numbers, selects the background for the language and binds the
scroll and back buttons; each redraw updates the pitch positions, the eleven players' instructions and the formation pop-up menus.
================
*/
void Init_J_MN2(void)
{
    short i;
    short j;
    short injurytype;
    short pos;
    short NextPlayer;
    short MouseX;
    short MouseY;
    long MouseButtons;
    short team;    // our name

    if (IsItNewMenu()) {
        ViewSquad = PMW_FindHumanTeam();

        if (Language == 0) {
            Var19[0] = B_tacs;
        } else if (Language == 5) {
            Var19[0] = B_PorTacs;
        } else if (Language == 1) {
            Var19[0] = B_FreTacs;
        } else {
            Var19[0] = B_tacs;
        }

        PMW_GetSquad(ViewSquad);
        PMW_PickSpareShirts(ViewSquad, 5, 0);

        for (i = 0; i < 11; i++) {
            if (GetPlayerWithShirtNo(i + 1) == -1) {
                NextPlayer = FindBestPlayer(0, 0, ViewSquad, 0, 0, 0, 0);
                if (NextPlayer == -1) {
                    for (j = 11; j < 16; j++) {
                        if (GetPlayerWithShirtNo(j + 1) != -1) {
                            PMW_SetShirtNo(GetPlayerWithShirtNo(j + 1), i);
                            break;
                        }
                    }
                } else {
                    PMW_SetShirtNo(NextPlayer, i);
                }
            }
        }

        PMW_PickSpareShirts(ViewSquad, 5, 0);
        Auto_SetUp_Menus(1);

        team = PMW_FindHumanTeam();
        Var7[0] = PMW_GetTeamNameNo(PMW_GetTeamNo(team));
        PMW_GetSquad(team);

        OldFormation = -2;
        if (HumanTacticNumber < 40) {
            CurrentStyle = HumanTacticNumber % 5;
        } else {
            if (HumanTactics[HumanTacticNumber - 40][1].HoldX == 0 && HumanTactics[HumanTacticNumber - 40][2].HoldX == 0) {
                HumanTacticNumber = HumanTacticNumberBackup;
            }
            CurrentStyle = 1;
        }

        ScrollBase = 0;
        TacticFlag.HighlightedPlayer = -1;
        TacticFlag.HighlightedInstruction = -1;
        TacticFlag.CoveragePlayer = -1;
        PreviousMouseButtons = 0;
        WhatsHerNameThen = -1;
        WhereDidYouPickHerUpX = -1;
        TacticFlag.HotspotPlayer = -1;

        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Back);

        DoMouseCoords(&MouseX, &MouseY, &MouseButtons);
        CardiganEruption = MouseX >= 405 && MouseX < 609 && MouseY < 360 && MouseY >= 76;
        PreviousMouseButtons = 0;
    }

    if (HumanTacticNumber != OldFormation) {
        TacticCreation = GetHumanTacticData(HumanTacticNumber);

        for (j = 0; j < 18; j++) {
            for (i = 0; i < 15; i++) {
                PlayerPositions[i][j] = -1;
            }
        }

        for (pos = 0; pos < 10; pos++) {
            i = TacticCreation[pos + 1].HoldX;
            j = TacticCreation[pos + 1].HoldY;
            PlayerPositions[i][j] = GetPlayerWithShirtNo(pos + 2);
        }

        OldFormation = HumanTacticNumber;
        WhatsHerNameThen = -1;
        WhereDidYouPickHerUpX = -1;
    }

    for (i = 0; i < 11; i++) {
        j = GetPlayerWithShirtNo(i + 1);
        Var9[i] = j;

        if (PMW_GetOnLoan(j) && PMW_GetClub(j) != ViewSquad) {
            Var10[i] = -32768;
        } else {
            Var10[i] = GetTacticPosText(PMW_GetShirtNo(j) - 1, ViewSquad);
        }

        if (PMW_GetOnLoan(j)) {
            if (PMW_GetClub(j) == ViewSquad && PMW_GetShirtNo(j) > 0) {
                Var11[i] = PMW_GetShirtNo(j);
            } else {
                Var11[i] = -32768;
            }
        } else if (PMW_GetShirtNo(j) > 0) {
            Var11[i] = PMW_GetShirtNo(j);
        } else {
            Var11[i] = -32768;
        }

        if (Var11[i] == 0) {
            Var11[i] = -32768;
        }

        if (Captain_PlayerNo == j) {
            Var28[i] = I_Captain;
        } else {
            Var28[i] = I_BlankIcon;
        }

        Var12[i] = FCOL_White;
        if (PMW_GetInjuryFlag(j)) {
            injurytype = PMW_InjuryType(j);
            if (injurytype <= 0) {
                Var12[i] = FCOL_Green;
            } else if (injurytype < 8) {
                Var12[i] = FCOL_Green;
            } else {
                Var12[i] = FCOL_Green;
            }
        } else if (PMW_IsHeSuspended(j)) {
            Var12[i] = FCOL_Red;
        } else if (PMW_GetIntDuty(j)) {
            Var12[i] = FCOL_Green;
        } else if (PMW_GetOnLoan(j) == 1 && PMW_GetClub(j) != ViewSquad) {
            Var12[i] = FCOL_Cyan;
        }

        if (j >= ACTIVE_PLAYERS) {
            Var12[i] = FCOL_spare2;
        }
        if (j == TacticFlag.HighlightedPlayer) {
            Var12[i] = FCOL_Highlight;
        }

        if (i + ScrollBase < 11) {
            if (TacticCreation[i + ScrollBase].Cross == 2) {
                Var15[i] = I_EarlyCross;
            } else if (TacticCreation[i + ScrollBase].Cross == 1) {
                Var15[i] = I_BylineCross;
            } else {
                Var15[i] = I_BlankIcon;
            }

            if (TacticCreation[i + ScrollBase].ShootOnSight == 1) {
                Var16[i] = I_ShootOnSite;
            } else if (TacticCreation[i + ScrollBase].ShootOnSight == 2) {
                Var16[i] = I_HoldBall;
            } else {
                Var16[i] = I_BlankIcon;
            }

            if (TacticCreation[i + ScrollBase].LongBall) {
                Var17[i] = I_LongBall;
            } else {
                Var17[i] = I_BlankIcon;
            }

            if (TacticCreation[i + ScrollBase].RunToX == -2) {
                Var22[i] = I_HoldPosition;
            } else {
                Var22[i] = I_BlankIcon;
            }
        }

        Var13[i] = j;
    }

    if (HumanTacticNumber < 40) {
        Var7[1] = Tactic2FormationTextNo(HumanTacticNumber);
        Var7[2] = Tactic2StyleTextNo(HumanTacticNumber);
        Var7[3] = -32768;
    } else {
        Var7[1] = 1328;
        Var7[2] = -1;
        Var7[3] = HumanTacticNumber - 39;
    }

    if (HumanTacticNumber < 40) {
        TablePtr1 = WithStylePopUp;
    } else {
        TablePtr1 = WithCustomNumberPopUp;
    }

    if (HumanTactics[0][1].HoldX == 0 && HumanTactics[0][2].HoldX == 0) {
        TacticsBar[9].Status = DDMI_INACTIVE;
    } else {
        TacticsBar[9].Status = DDMI_ACTIVE;
    }

    for (i = 0; i < 3; i++) {
        if (HumanTactics[i][1].HoldX == 0 && HumanTactics[i][2].HoldX == 0) {
            CustomNumberBar[i + 1].Status = DDMI_INACTIVE;
        } else {
            CustomNumberBar[i + 1].Status = DDMI_ACTIVE;
        }
    }

    TablePtr2 = JMN2_PlayerTableInstructions;
    TablePtr3 = JMN2_InstructionsHeadings;
    Var7[4] = 167;
    MenuTableRows = 11 - ScrollBase;
    if (MenuTableRows < 0) {
        MenuTableRows = 0;
    }

    TacticFlag.CoveragePlayer = WhatsHerNameThen;
    if (TacticFlag.HotspotPlayer >= 0) {
        if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
            Var18[0] = 41;
        } else {
            Var18[0] = 46;
        }
    } else {
        Var18[0] = 46;
    }
}

/*
================
CreateCustomTactic

Moves from a built-in formation to an empty custom tactic slot, asking which slot to overwrite if all three are used. With a non-zero CopyIntoFlag
the current tactic is copied into that slot; 0 means the player cancelled.
================
*/
static short CreateCustomTactic(short CopyIntoFlag)
{
    short i;
    static MachineHotspotT MyHandsAreRoughDueToWorkingDownTheMinesSinceIWasALad[5] = {
        { 198, 296, 80, 30, 248, ALIGN_CENTRE, 0, 0 },
        { 280, 296, 80, 30, 190, ALIGN_CENTRE, 0, 0 },
        { 362, 296, 80, 30, 191, ALIGN_CENTRE, 0, 0 },
        { 444, 296, 80, 30, 192, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };

    if (HumanTacticNumber < 40) {
        ForceReturnValue(MENU_REDRAW);

        for (i = 0; i < 3; i++) {
            if (HumanTactics[i][1].HoldX == 0 && HumanTactics[i][2].HoldX == 0) {
                break;
            }
        }

        DoColour(2, 0x7F7F7F);
        if (i >= 3) {
            i = DoHotspotBox(GetTextAddr(1317), 0, MyHandsAreRoughDueToWorkingDownTheMinesSinceIWasALad);
            if (i == 0) {
                PreviousMouseButtons = DoAllMouseButtons() & (BUTTON_CIRCLE | BUTTON_CROSS | BUTTON_SQUARE);
                WhatsHerNameThen = -1;
                WhereDidYouPickHerUpX = -1;
                return FALSE;
            }
            i--;
        }

        OldFormation = -1;
        HumanTacticNumber = i + 40;
        if (CopyIntoFlag) {
            memcpy(HumanTactics[i], TacticCreation, 11 * sizeof(PlayerTacticsT));
        }
        TacticCreation = HumanTactics[i];
    }

    return TRUE;
}

/*
================
SwapPlayers

Swaps two players on the pitch diagram together with their tactical instructions, clearing any feed that would now point to the player himself
================
*/
static void SwapPlayers(short player1, short player2)
{
    short i;
    short j;
    short shirt;    // our name: the SwapPlayers() of the menus during a match have it
    short shirt2;
    short row_plr1;
    short col_plr1;
    short row_plr2;
    short col_plr2;
    PlayerTacticsT Temp;

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player1) {
                row_plr1 = j;
                col_plr1 = i;
                break;
            }
        }
    }

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player2) {
                row_plr2 = j;
                col_plr2 = i;
                break;
            }
        }
    }

    shirt = PMW_GetShirtNo(player1);
    shirt2 = PMW_GetShirtNo(player2);

    PlayerPositions[col_plr1][row_plr1] = player2;
    PlayerPositions[col_plr2][row_plr2] = player1;
    Temp = TacticCreation[shirt - 1];
    TacticCreation[shirt - 1] = TacticCreation[shirt2 - 1];
    TacticCreation[shirt2 - 1] = Temp;

    if (TacticCreation[shirt - 1].PlayerToFeed == shirt - 1) {
        TacticCreation[shirt - 1].PlayerToFeed = -1;
    }
    if (TacticCreation[shirt2 - 1].PlayerToFeed == shirt2 - 1) {
        TacticCreation[shirt2 - 1].PlayerToFeed = -1;
    }
}

/*
================
PositionPlayer

Moves a player to a new square on the pitch diagram and updates his tactical holding position
================
*/
static void PositionPlayer(short player, short new_col, short new_row)
{
    short i;
    short j;
    short old_row;
    short old_col;

    for (j = 0; j < 18; j++) {
        for (i = 0; i < 15; i++) {
            if (PlayerPositions[i][j] == player) {
                old_row = j;
                old_col = i;
                break;
            }
        }
    }

    PlayerPositions[new_col][new_row] = player;
    PlayerPositions[old_col][old_row] = -1;

    i = PMW_GetShirtNo(player);

    if (i < 1 || i > 11) {
        ExitPrintf("Dodgy shirt no %d in j_mn2:PositionPlayer()\n", i);
    }

    TacticCreation[i - 1].HoldX = new_col;
    TacticCreation[i - 1].HoldY = new_row;
}

/*
================
CalculatePlayerPositions

Places the ten outfield players on the pitch diagram at their current holding positions
================
*/
void CalculatePlayerPositions(void)
{
    short i;    // our name
    short j;    // our name
    short pos;    // our name

    for (pos = 1; pos < 11; pos++) {
        i = TacticCreation[pos].HoldX;
        j = TacticCreation[pos].HoldY;
        PlayerPositions[i][j] = GetPlayerWithShirtNo(pos + 1);
    }
}

/*
================
Func_SetDuties

Leaves the tactics designer for the duties menu
================
*/
static short Func_SetDuties(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN0;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp

Scrolls the player list up by one row
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollBase > 0) {
        ScrollBase--;
        return MENU_REDRAW;
    }

    return MENU_NOEXIT;
}

/*
================
Func_ScrollDown

Scrolls the player list down by one row
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollBase < SquadCount - 11) {
        ScrollBase++;
        return MENU_REDRAW;
    }

    return MENU_NOEXIT;
}

/*
================
SwapShirts

Selects the player on this row to swap shirts, or swaps his shirt with the already selected player and updates the pitch diagram
================
*/
static short SwapShirts(short TabRowNum)
{
    short temp;    // our name

    if (Var13[TabRowNum] == -1) {
        return MENU_NOEXIT;
    }

    if (TacticFlag.HighlightedPlayer == -1) {
        TacticFlag.HighlightedPlayer = Var13[TabRowNum];
        return MENU_REDRAW;
    }

    temp = PMW_GetShirtNo(TacticFlag.HighlightedPlayer);
    PMW_SetShirtNo(TacticFlag.HighlightedPlayer, PMW_GetShirtNo(Var13[TabRowNum]));
    PMW_SetShirtNo(Var13[TabRowNum], temp);
    CalculatePlayerPositions();
    TacticFlag.HighlightedPlayer = -1;
    return MENU_REDRAW;
}

/*
================
Func_SwapShirtsA

Selects or swaps the shirt of a player in the first eleven rows of the list
================
*/
static short Func_SwapShirtsA(HOTSPOT_ITEM *HS_Ptr)
{
    return SwapShirts(HS_Ptr->HS_TabRowNum);
}

/*
================
Func_SwapShirtsB

Selects or swaps the shirt of a player from row twelve onwards in the list
================
*/
static short Func_SwapShirtsB(HOTSPOT_ITEM *HS_Ptr)
{
    return SwapShirts(HS_Ptr->HS_TabRowNum + 11);
}

/*
================
Func_Column_1

Tracks the hovered player in the crossing instruction column and cycles his crossing instruction on a click
================
*/
static short Func_Column_1(HOTSPOT_ITEM *HS_Ptr)
{
    if (HS_Ptr->HS_Status == 1) {
        if (TacticFlag.HotspotPlayer != Var13[HS_Ptr->HS_TabRowNum]) {
            TacticFlag.HotspotPlayer = Var13[HS_Ptr->HS_TabRowNum];

            if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
                Var18[0] = 41;
            } else {
                Var18[0] = 46;
            }

            UpdateExtraStats();
            return MENU_NOEXIT;
        }
    } else if (HS_Ptr->HS_Status == 2) {
        TacticFlag.HotspotPlayer = -1;
        UpdateExtraStats();
        return MENU_NOEXIT;
    } else if (HS_Ptr->HS_Status == 0) {
        if (CreateCustomTactic(TRUE)) {
            if (TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].Cross == 0) {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].Cross = 1;
            } else if (TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].Cross == 1) {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].Cross = 2;
            } else {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].Cross = 0;
            }
        }
        return MENU_REDRAW;
    }

    return MENU_NOEXIT;
}

/*
================
Func_Column_2

Tracks the hovered player in the shooting instruction column and cycles his shooting or ball-holding instruction on a click
================
*/
static short Func_Column_2(HOTSPOT_ITEM *HS_Ptr)
{
    if (HS_Ptr->HS_Status == 1) {
        if (TacticFlag.HotspotPlayer != Var13[HS_Ptr->HS_TabRowNum]) {
            TacticFlag.HotspotPlayer = Var13[HS_Ptr->HS_TabRowNum];

            if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
                Var18[0] = 41;
            } else {
                Var18[0] = 46;
            }

            UpdateExtraStats();
            return MENU_NOEXIT;
        }
    } else if (HS_Ptr->HS_Status == 2) {
        TacticFlag.HotspotPlayer = -1;
        UpdateExtraStats();
        return MENU_NOEXIT;
    } else if (HS_Ptr->HS_Status == 0) {
        if (CreateCustomTactic(TRUE)) {
            if (TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].ShootOnSight == 0) {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].ShootOnSight = 1;
            } else if (TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].ShootOnSight == 1) {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].ShootOnSight = 2;
            } else {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].ShootOnSight = 0;
            }
        }
        return MENU_REDRAW;
    }

    return MENU_NOEXIT;
}

/*
================
Func_Column_3

Tracks the hovered player in the long-ball instruction column and toggles his long-ball instruction on a click
================
*/
static short Func_Column_3(HOTSPOT_ITEM *HS_Ptr)
{
    if (HS_Ptr->HS_Status == 1) {
        if (TacticFlag.HotspotPlayer != Var13[HS_Ptr->HS_TabRowNum]) {
            TacticFlag.HotspotPlayer = Var13[HS_Ptr->HS_TabRowNum];

            if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
                Var18[0] = 41;
            } else {
                Var18[0] = 46;
            }

            UpdateExtraStats();
            return MENU_NOEXIT;
        }
    } else if (HS_Ptr->HS_Status == 2) {
        TacticFlag.HotspotPlayer = -1;
        UpdateExtraStats();
        return MENU_NOEXIT;
    } else if (HS_Ptr->HS_Status == 0) {
        if (CreateCustomTactic(TRUE)) {
            if (!TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].LongBall) {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].LongBall = TRUE;
            } else {
                TacticCreation[ScrollBase + HS_Ptr->HS_TabRowNum].LongBall = FALSE;
            }
        }
        return MENU_REDRAW;
    }

    return MENU_NOEXIT;
}

/*
================
ExtraStatsSpecial

Does nothing
================
*/
static void ExtraStatsSpecial(short X, short Y, short W, short H, short TabRow)
{
}

/*
================
UpdateExtraStats

Updates the extra-stats heading for the hovered player, or waits for a vertical blank when no player is hovered
================
*/
static void UpdateExtraStats(void)
{
    if (TacticFlag.HotspotPlayer < 0) {
        M_VSync();
        return;
    }

    if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
        Var18[0] = 41;
    } else {
        Var18[0] = 46;
    }

    ExtraStatsSpecial(0, 0, 0, 100, 0);
}

/*
================
Func_PlayerName

Tracks the hovered player in the name column and swaps his shirt on a cross press
================
*/
static short Func_PlayerName(HOTSPOT_ITEM *HS_Ptr)
{
    if (HS_Ptr->HS_Status == 1) {
        if (TacticFlag.HotspotPlayer != Var13[HS_Ptr->HS_TabRowNum]) {
            TacticFlag.HotspotPlayer = Var13[HS_Ptr->HS_TabRowNum];

            if (PMW_GetPositionType(TacticFlag.HotspotPlayer) == PTYPE_KPR) {
                Var18[0] = 41;
            } else {
                Var18[0] = 46;
            }

            return MENU_NOEXIT;
        }
    } else if (HS_Ptr->HS_Status == 2) {
        TacticFlag.HotspotPlayer = -1;
        return MENU_NOEXIT;
    } else if (HS_Ptr->HS_Status == 0) {
        if (DoAllMouseButtons() & BUTTON_CROSS) {
            return Func_SwapShirtsA(HS_Ptr);
        }
    }

    return MENU_NOEXIT;
}

/*
================
Func_Back

Leaves the tactics designer for the main manager menu
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Help

Leaves the tactics designer for the tactics help menu
================
*/
static short Func_Help(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN7;
    return MENU_EXIT;
}

/*
================
Func_Controls

Leaves the tactics designer for the tactics controls help menu
================
*/
static short Func_Controls(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN6;
    return MENU_EXIT;
}

/*
================
Feeds

Sets a player's feed instruction on the pitch diagram to another player or an open square, or cancels it if pointed at the player himself
================
*/
static void Feeds(short RotatedMouseX, short RotatedMouseY, short player_instructed)
{
    short feed_to;

    if (player_instructed < 1 || player_instructed > 11) {
        ExitPrintf(
                "Dodgy shirt no %d in j_mn2:LogicalInfusion():Case 2\nWhereDidYouPickHerUpX = %d\nWhereDidYouPickHerUpY = %d\n",
                player_instructed, WhereDidYouPickHerUpX, WhereDidYouPickHerUpY);
    }

    if (PlayerPositions[RotatedMouseX][RotatedMouseY] == -1) {
        TacticCreation[player_instructed - 1].PlayerToFeed = -1;
        TacticCreation[player_instructed - 1].FeedAreaX = RotatedMouseX;
        TacticCreation[player_instructed - 1].FeedAreaY = RotatedMouseY;
    } else {
        feed_to = PMW_GetShirtNo(PlayerPositions[RotatedMouseX][RotatedMouseY]) - 1;
        if (player_instructed - 1 == feed_to) {
            printf("Feed cancelled\n");
            TacticCreation[player_instructed - 1].PlayerToFeed = -1;
        } else {
            printf("Feed OK\n");
            TacticCreation[player_instructed - 1].PlayerToFeed = feed_to;
        }
        TacticCreation[player_instructed - 1].FeedAreaX = -1;
        TacticCreation[player_instructed - 1].FeedAreaY = -1;
    }
}

/*
================
LogicalInfusion

Handles pointer input over the pitch diagram: selecting, moving and swapping players, assigning or cancelling attacking and defensive runs, and
setting pass targets. Switches the cursor between unconditional and conditional display as it enters and leaves the pitch.
================
*/
static void LogicalInfusion(short Startx, short Starty, short Width, short Height, short FrameNum)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short RotatedMouseX;
    short RotatedMouseY;
    static char Coords[20];    // unused in the original as well
    short player_instructed;
    short player_causing_obstruction;
    short RunCancelled;
    short clear;

    DoMouseCoords(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons() & (BUTTON_CIRCLE | BUTTON_CROSS | BUTTON_SQUARE);

    if (MouseX >= 405 && MouseX < 609 && MouseY < 360 && MouseY >= 76) {
        if (!CardiganEruption) {
            DisplayPointerUnconditionally();
        }
        CardiganEruption = TRUE;

        RotatedMouseX = (MouseX - 405) * 15 / 204;
        RotatedMouseY = (MouseY - 76) * 18 / 284;
        RotatedMouseY = 17 - RotatedMouseY;

        if (MouseButtons != PreviousMouseButtons) {
            if (MouseButtons & (BUTTON_CROSS | BUTTON_SQUARE)) {
                WhereDidYouPickHerUpX = RotatedMouseX;
                WhereDidYouPickHerUpY = RotatedMouseY;
            } else if (MouseButtons == 0) {
                if (PreviousMouseButtons & BUTTON_CROSS) {
                    if (WhereDidYouPickHerUpX == RotatedMouseX && WhereDidYouPickHerUpY == RotatedMouseY) {
                        if (WhatsHerNameThen == -1) {
                            if (PlayerPositions[RotatedMouseX][RotatedMouseY] != -1) {
                                WhatsHerNameThen = PlayerPositions[RotatedMouseX][RotatedMouseY];
                                PickUpTechnique = 1;
                                ForceReturnValue(MENU_REDRAW);
                            } else {
                                RunCancelled = FALSE;

                                for (player_instructed = 1; player_instructed < 11; player_instructed++) {
                                    if (TacticCreation[player_instructed].RunToX == RotatedMouseX &&
                                            TacticCreation[player_instructed].RunToY == RotatedMouseY) {
                                        TacticCreation[player_instructed].RunToX = -1;
                                        TacticCreation[player_instructed].RunToY = -1;
                                        RunCancelled = TRUE;
                                    } else if (TacticCreation[player_instructed].DefRunToX == RotatedMouseX &&
                                            TacticCreation[player_instructed].DefRunToY == RotatedMouseY) {
                                        TacticCreation[player_instructed].DefRunToX = -1;
                                        TacticCreation[player_instructed].DefRunToY = -1;
                                        RunCancelled = TRUE;
                                    }
                                }

                                if (RunCancelled) {
                                    WhatsHerNameThen = -1;
                                    WhereDidYouPickHerUpX = -1;
                                    ForceReturnValue(MENU_REDRAW);
                                }
                            }
                        } else {
                            if (PickUpTechnique == 1) {
                                player_instructed = PMW_GetShirtNo(WhatsHerNameThen) - 1;

                                for (player_causing_obstruction = 1; player_causing_obstruction < 11;
                                        player_causing_obstruction++) {
                                    if (TacticCreation[player_causing_obstruction].RunToX == RotatedMouseX &&
                                            TacticCreation[player_causing_obstruction].RunToY == RotatedMouseY &&
                                            player_causing_obstruction != player_instructed) {
                                        TacticCreation[player_causing_obstruction].RunToX = -1;
                                        TacticCreation[player_causing_obstruction].RunToY = -1;
                                    }
                                }

                                if (!CreateCustomTactic(TRUE)) {
                                    return;
                                }

                                if (PlayerPositions[RotatedMouseX][RotatedMouseY] == -1) {
                                    if (TacticCreation[player_instructed].RunToX == -1 &&
                                            TacticCreation[player_instructed].DefRunToX == -1) {
                                        clear = 3;
                                    } else if (TacticCreation[player_instructed].RunToX == -1) {
                                        clear = 2;
                                    } else if (TacticCreation[player_instructed].DefRunToX == -1) {
                                        clear = 1;
                                    } else {
                                        clear = 0;
                                    }

                                    PositionPlayer(WhatsHerNameThen, RotatedMouseX, RotatedMouseY);

                                    if (clear == 3) {
                                        TacticCreation[player_instructed].RunToX = -1;
                                        TacticCreation[player_instructed].RunToY = -1;
                                        TacticCreation[player_instructed].DefRunToX = -1;
                                        TacticCreation[player_instructed].DefRunToY = -1;
                                    } else if (clear == 2) {
                                        TacticCreation[player_instructed].RunToX = -1;
                                        TacticCreation[player_instructed].RunToY = -1;
                                    } else if (clear == 1) {
                                        // BUG: clears RunToX/RunToY instead of DefRunToX/DefRunToY
                                        TacticCreation[player_instructed].RunToX = -1;
                                        TacticCreation[player_instructed].RunToY = -1;
                                    }

                                    if (TacticCreation[player_instructed].DefRunToY >= RotatedMouseY) {
                                        TacticCreation[player_instructed].DefRunToX = -1;
                                        TacticCreation[player_instructed].DefRunToY = -1;
                                    }
                                    if (TacticCreation[player_instructed].RunToY < RotatedMouseY) {
                                        TacticCreation[player_instructed].RunToX = -1;
                                        TacticCreation[player_instructed].RunToY = -1;
                                    }
                                } else {
                                    SwapPlayers(WhatsHerNameThen, PlayerPositions[RotatedMouseX][RotatedMouseY]);
                                }
                            }

                            WhatsHerNameThen = -1;
                            WhereDidYouPickHerUpX = -1;
                            ForceReturnValue(MENU_REDRAW);
                        }
                    } else if (WhereDidYouPickHerUpX >= 0 &&
                            PlayerPositions[WhereDidYouPickHerUpX][WhereDidYouPickHerUpY] != -1) {
                        if (PlayerPositions[RotatedMouseX][RotatedMouseY] != -1) {
                            WhatsHerNameThen = -1;
                            WhereDidYouPickHerUpX = -1;
                            ForceReturnValue(MENU_REDRAW);
                            return;
                        }

                        if (!CreateCustomTactic(TRUE)) {
                            return;
                        }

                        player_instructed = PMW_GetShirtNo(PlayerPositions[WhereDidYouPickHerUpX][WhereDidYouPickHerUpY]);

                        if (player_instructed < 1 || player_instructed > 11) {
                            ExitPrintf("Dodgy shirt no %d in j_mn2:LogicalInfusion():Case 1\n", player_instructed);
                        }

                        if (RotatedMouseY < TacticCreation[player_instructed - 1].HoldY) {
                            TacticCreation[player_instructed - 1].DefRunToX = RotatedMouseX;
                            TacticCreation[player_instructed - 1].DefRunToY = RotatedMouseY;
                        } else {
                            TacticCreation[player_instructed - 1].RunToX = RotatedMouseX;
                            TacticCreation[player_instructed - 1].RunToY = RotatedMouseY;
                        }

                        WhatsHerNameThen = -1;
                        WhereDidYouPickHerUpX = -1;
                        ForceReturnValue(MENU_REDRAW);
                    }
                } else if (PreviousMouseButtons & BUTTON_SQUARE) {
                    if (WhereDidYouPickHerUpX == RotatedMouseX && WhereDidYouPickHerUpY == RotatedMouseY) {
                        if (WhatsHerNameThen == -1) {
                            if (PlayerPositions[RotatedMouseX][RotatedMouseY] != -1) {
                                WhatsHerNameThen = PlayerPositions[RotatedMouseX][RotatedMouseY];
                                PickUpTechnique = 2;
                                ForceReturnValue(MENU_REDRAW);
                            }
                        } else {
                            if (PickUpTechnique == 2) {
                                if (!CreateCustomTactic(TRUE)) {
                                    return;
                                }

                                player_instructed = PMW_GetShirtNo(WhatsHerNameThen);
                                Feeds(RotatedMouseX, RotatedMouseY, player_instructed);
                            }

                            WhatsHerNameThen = -1;
                            WhereDidYouPickHerUpX = -1;
                            ForceReturnValue(MENU_REDRAW);
                        }
                    } else if (WhereDidYouPickHerUpX != -1 &&
                            PlayerPositions[WhereDidYouPickHerUpX][WhereDidYouPickHerUpY] != -1) {
                        if (!CreateCustomTactic(TRUE)) {
                            return;
                        }

                        player_instructed = PMW_GetShirtNo(PlayerPositions[WhereDidYouPickHerUpX][WhereDidYouPickHerUpY]);
                        Feeds(RotatedMouseX, RotatedMouseY, player_instructed);

                        WhatsHerNameThen = -1;
                        WhereDidYouPickHerUpX = -1;
                        ForceReturnValue(MENU_REDRAW);
                    }
                }
            }
        }
    } else {
        if (CardiganEruption) {
            DisplayPointerConditionally();
        }
        CardiganEruption = FALSE;
    }

    PreviousMouseButtons = MouseButtons;
}

static SPECIAL_ANIMATION DismemberMe = { 1, 1, LogicalInfusion };

/*
================
PitchSquare2ScreenCoords

Converts a pitch-diagram grid square in place to its screen pixel coordinates
================
*/
static void PitchSquare2ScreenCoords(short *X, short *Y)
{
    *X = *X * 204 / 15 + 411;
    *Y = 353 - *Y * 284 / 18;
}

/*
================
JMN2Special2

Registers a hotspot for every square of the 15 by 18 pitch diagram
================
*/
static void JMN2Special2(short x, short y, short w, short h, short tabrow)
{
    short i;
    short j;
    short X;
    short Y;
    short RunToX;
    short RunToY;
    short xoff;
    short yoff;
    short xofft;
    short yofft;

    xofft = yofft = 0;
    xoff = yoff = 1;
    PitchSquare2ScreenCoords(&xoff, &yoff);
    PitchSquare2ScreenCoords(&xofft, &yofft);
    xoff = (xoff - xofft) / 2;
    yoff = (yofft - yoff) / 2;

    DoColour(2, 0);

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 18; j++) {
            X = i;
            Y = j;
            RunToX = X + 1;
            RunToY = Y + 1;
            PitchSquare2ScreenCoords(&RunToX, &RunToY);
            PitchSquare2ScreenCoords(&X, &Y);
            AddHotspot(X - xoff, Y - yoff, RunToX - X, Y - RunToY, -1, ALIGN_TOPLEFT, 0, 0, 0, NULL, NULL, 0,
                    HS_CHOOSE);
        }
    }
}

/*
================
InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction

Does nothing
================
*/
static void InflatableSphereOftenUsedInPopularSaturdayAfternoonPasstimeDrawingFunction(short X, short Y, short x2, short y2, short CurveDirection)
{
}

/*
================
JMN2Box

Draws a shaded dark-red box at the given rectangle
================
*/
void JMN2Box(short x, short y, short w, short h, short tabrows)
{
    DoShadedFill(x, y, w, h, 50, 10, 30, 50, 10, 30, 70, 30, 50, 70, 30, 50);
}

/*
================
GoodbyeFromTheTacticsDesigner

Restores conditional cursor display if the pointer was over the pitch diagram on exit
================
*/
static void GoodbyeFromTheTacticsDesigner(void)
{
    if (CardiganEruption) {
        DisplayPointerConditionally();
    }
}

/*
================
DrawBackground_Special

Draws the blue panel behind a row of the player list
================
*/
static void DrawBackground_Special(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x7F3333);
    DoButton(x, y, w, h);
}

static MENU_ITEM JMN2_PlayerTable[] = {
    { M_SPECIAL, { { -2, 0, 324, 20 } }, DrawBackground_Special, NULL },
    { M_SPECIAL, { { -2, 0, 324, 20 } }, TableShadedBarSpecial, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var12, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var9, NULL },
    { M_SPECIAL, { { -2, 0, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT_FOLLOWS, { { -2, 0, 162, 20 } }, (void *) -1, Func_PlayerName },
    { M_ICON_SPTR, { { 158, 3, ALIGN_TOPRIGHT, 2 } }, Var28, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_NUMBER_SPTR, { { 17, 12, ALIGN_RIGHT, 2 } }, Var11, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 160, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JMN2_PlayerTableInstructions[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 190, 0, 44, 20 } }, (void *) -1, NULL },
    { M_HOTSPOT_FOLLOWS, { { 190, 0, 44, 20 } }, (void *) -1, Func_Column_1 },
    { M_ICON_SPTR, { { 190, 0, ALIGN_TOPLEFT, 2 } }, Var15, NULL },
    { EXMTP_BUTTON_IMM, { { 234, 0, 44, 20 } }, (void *) -1, NULL },
    { M_HOTSPOT_FOLLOWS, { { 234, 0, 44, 20 } }, (void *) -1, Func_Column_2 },
    { M_ICON_SPTR, { { 234, 0, ALIGN_TOPLEFT, 2 } }, Var16, NULL },
    { EXMTP_BUTTON_IMM, { { 278, 0, 44, 20 } }, (void *) -1, NULL },
    { M_HOTSPOT_FOLLOWS, { { 278, 0, 44, 20 } }, (void *) -1, Func_Column_3 },
    { M_ICON_SPTR, { { 278, 0, ALIGN_TOPLEFT, 2 } }, Var17, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JMN2_InstructionsHeadings[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HOTSPOT, { { 190, 76, 42, 20 } }, (void *) 1719, Func_NoExit },
    { M_HOTSPOT, { { 234, 76, 42, 20 } }, (void *) 1720, Func_NoExit },
    { M_HOTSPOT, { { 278, 76, 42, 20 } }, (void *) 1721, Func_NoExit },
    { M_ICON_IMM, { { 190, 76, ALIGN_TOPLEFT, 0 } }, (void *) I_BylineCross, NULL },
    { M_ICON_IMM, { { 234, 76, ALIGN_TOPLEFT, 0 } }, (void *) I_ShootOnSite, NULL },
    { M_ICON_IMM, { { 278, 76, ALIGN_TOPLEFT, 0 } }, (void *) I_LongBall, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_J_MN2[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN2, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var19, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1314, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 204, 118, 430, 217 } }, JMN2Special2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 34, 96, 11, 20 } }, JMN2_PlayerTable, NULL },
    { M_TABLE_PTR, { { 34, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_TABLE_PTR, { { 34, 96, 0, 20 } }, &TablePtr2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 32, 376, 102, 28 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_IMM, { { 83, 390, ALIGN_CENTRE, 0 } }, (void *) 805, NULL },
    { EXMTP_BUTTON_LPTR, { { 32, 404, 102, 28 } }, &Var7[1], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, TacticsBar, NULL },
    { M_SPECIAL, { { 136, 376, 102, 28 } }, TableShadedBarSpecial, NULL },
    { M_TEXT_IMM, { { 187, 390, ALIGN_CENTRE, 0 } }, (void *) 261, NULL },
    { EXMTP_BUTTON_LPTR, { { 136, 404, 102, 28 } }, &Var7[2], Func_NoExit },
    { M_NUMBER_SPTR, { { 187, 418, ALIGN_CENTRE, 0 } }, &Var7[3], NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ANIMATION, { { 10, 20, 100, 25 } }, &DismemberMe, NULL },
    { M_SPECIAL, { { 204, 118, 430, 217 } }, JMN2Special2, NULL },
    { M_SPECIAL, { { 204, 118, 430, 217 } }, JMN2Special, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 634, Func_SetDuties },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromTheTacticsDesigner, Func_NoExit }
};
