// j_mn7.c -- the menu where each player of the squad gets a skill to practise and a coach

#include "common.h"

void SetMenuTableRows(short Number);

static short Func_CoachDetails(HOTSPOT_ITEM *HS_Ptr);
static short Func_Training(HOTSPOT_ITEM *HS_Ptr);
static void DrawShadedBackground(short x, short y, short w, short h, short tabrow);
static void SortSquad(short squad_count);
static short Func_SetTeamTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_InitSkillsTrngOptionsPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_RestFromTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetPhysicalTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetPenaltyTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetFreekickTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetKeepingTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetHeadingTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetPassingTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetShootingTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetTacklingTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetBallSkillsTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectPlayer(HOTSPOT_ITEM *HS_Ptr);
static short Func_SetSkillsCoaching(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_InitFilterPopUp(DROP_MENU_HEADER *DMHPtr);
static short Func_FilterPopUpClick(DROP_MENU_HEADER *DMHPtr);
static short InitFilterPopUpTicks(DROP_MENU_ITEM *MenuPtr);
static void SetDefaultFilters(void);
static void ResetPlrTypeFilterSettings(void);
static short FilterPlayers(short mode);
static void ValidateSortedSquad(void);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr);
static void Func_FuckOff(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void NoSkillsSessionsPlannedMessage(short x, short y, short w, short h, short tabrow);
static void RedrawScreen(short x, short y, short w, short h, short tabrow);
static void SetTableRowForPlayers(short x, short y, short w, short h, short tabrow);
static void SetTableRowForCoach(short x, short y, short w, short h, short tabrow);

static short ScrollStart = 0;
static PSize RedHotPlayer = -1;
static struct {
    unsigned int SortNow : 1;                       // 0x0
    unsigned int Redraw : 1;                        // 0x0
    unsigned int DejaVu : 1;                        // 0x0
    unsigned int AnyFansForum : 1;                  // 0x0
    unsigned int AnyImproved : 1;                   // 0x0
    unsigned int ReturnToPreviousMenu : 1;          // 0x0
    unsigned int NoSkillsSessionsPlanned : 1;       // 0x0
    unsigned int MenuDrawn : 1;                     // 0x0
} MenuFlag = { 1, 1, 0, 0, 0, 0, 0, 0 };
static SPECIAL_ANIMATION AnimRedrawScreen = { 1, 1, RedrawScreen };
static SPECIAL_ANIMATION AnimNoSessionsMessage = { 2, 2, NoSkillsSessionsPlannedMessage };
static DROP_MENU_ITEM PopUp_SkillsTrngOptions[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitSkillsTrngOptionsPopUp },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 855, Func_RestFromTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1353, Func_SetPhysicalTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 41, Func_SetKeepingTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 42, Func_SetHeadingTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 44, Func_SetPassingTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 45, Func_SetShootingTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 43, Func_SetTacklingTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 994, Func_SetBallSkillsTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 612, Func_SetFreekickTraining, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 613, Func_SetPenaltyTraining, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static MENU_ITEM EnabledSkillsTrngOptions[] = {
    { M_HOTSPOT, { { 408, 88, 200, 49 } }, (void *) -1, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_SkillsTrngOptions, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static DROP_MENU_ITEM PopUp_FilterOptions[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitFilterPopUp },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 563, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1880, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1881, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1882, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1883, Func_FilterPopUpClick, NULL },
    { DDMI_DIVIDER, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 2526, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1053, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1054, Func_FilterPopUpClick, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1055, Func_FilterPopUpClick, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
static short TrainingType;
static int8 NumPlayers;
static short RowPlayer;
static short RowCoach;
static int8 TempPlayer;
static FilterDataT FilterData;
static char PString1[8][50];

static MENU_ITEM PlayerTable[];
static MENU_ITEM CoachTable[];

/*
================
Init_J_MN7

Sets up the menu where the players of the squad get a skill to practise and a coach. The lines of its tables get their contents from the Var arrays.
================
*/
void Init_J_MN7(void)
{
    short i;
    short j;
    short k;
    short coach_num;
    short num_staff;
    short trng_idx;
    short option;
    short temp_option;
    short status;
    short plr;
    PSize temp_coach_id;
    CoachInfoT *temp_coach;    // our name
    short coach_skill_text[8] = { 1353, 48, 41, 42, 44, 45, 43, 994 };
    short skills_trng_text[10] = { 855, 1353, 41, 42, 44, 45, 43, 994, 612, 613 };
    short colour_code[5] = { 203, 204, 205, 206, 207 };
    short skills_trng_icons[11] = {
        I_Rest, I_Training, I_Keeping, I_Heading, I_Passing, I_Shooting, I_Tackling, I_Control, I_FreeKick, I_Penalty, I_BlankIcon
    };
    short Icons[12] = {
        I_Rest, I_Training, I_Keeping, I_Heading, I_Passing, I_Shooting, I_Tackling, I_Control, I_FreeKick, I_Penalty, I_Corner, I_LightTraining
    };

    ViewSquad = PMW_FindHumanTeam();

    for (i = 0; i < 32; i++) {
        Var1[i] = 0;
        Var2[i] = -32768;
        Var3[i] = -32768;
        Var4[i] = 0;
        Var5[i] = -1;
        Var6[i] = 0;
        Var7[i] = 0;
        Var8[i] = -32768;
        Var9[i] = -32768;
        Var10[i] = -1;
        Var11[i] = -32768;
        Var12[i] = -1;
        Var13[i] = -32768;
        Var14[i] = 0;
        Var15[i] = -32768;
        Var16[i] = -1;
        Var17[i] = 0;
        Var18[i] = 0;
        Var20[i] = 0;
        Var21[i] = 0;
        Var22[i] = -1;
        Var28[i] = -32768;
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
    }
    for (i = 0; i < 8; i++) {
        PString1[i][0] = '\0';
    }

    Var3[3] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));

    for (i = 0; i < 7; i++) {
        CurrentCoach[i] = NULL;
        CoachNameBuffer1[i][0] = '\0';
        SkillText1[i][0] = '\0';
    }
    for (coach_num = 0, num_staff = 0; coach_num < 5; coach_num++) {
        if (ClubCoach[coach_num].Status >= COACH_EMPLOYED) {
            CurrentCoach[num_staff] = &ClubCoach[coach_num];
            num_staff++;
        }
    }

    if (num_staff == 0) {
        TrainingParams.SelectedCoach = 0;
        Var3[2] = 424;
        Var3[4] = 2468;
    } else if (TrainingParams.SelectedCoach == 0) {
        if (CurrentCoach[0]) {
            TrainingParams.SelectedCoach = GetCoachId(CurrentCoach[0]);
        }
    }

    if (IsItNewMenu()) {
        MenuFlag.ReturnToPreviousMenu = FALSE;
        CurrentMenuOption = MenuOption;
        BecauseMenuNavigationIsPants(-1, 0, 3);
        BecauseMenuNavigationIsPants(MenuOption, 2, 3);
        MenuFlag.MenuDrawn = FALSE;

        if (!MenuFlag.DejaVu) {
            MenuFlag.DejaVu = TRUE;
            MenuFlag.AnyImproved = FALSE;
            SetDefaultFilters();
            FilterPlayers(1);
            RedHotPlayer = -1;
            if (GetNumSessionsPlanned(TEAM_SKILLS_TRAINING) > 0) {
                MenuFlag.NoSkillsSessionsPlanned = FALSE;
            } else {
                MenuFlag.NoSkillsSessionsPlanned = TRUE;
            }
        }
        if (MenuFlag.AnyImproved) {
            if (!TrainingParams.SeenImprovedPlrs) {
                ValidateSortedSquad();
            }
            MenuFlag.SortNow = FALSE;
        } else {
            if (GetNumImprovedPlayers() > 0) {
                MenuFlag.AnyImproved = TRUE;
                TrainingParams.SeenImprovedPlrs = FALSE;
            }
            MenuFlag.SortNow = TRUE;
        }
        if (MenuFlag.AnyImproved && !TrainingParams.SeenImprovedPlrs) {
            FilterData.Improved = TRUE;
            FilterData.Coach = FALSE;
            FilterData.InTraining = FALSE;
            FilterData.NotTraining = FALSE;
        }
        if (TrainingParams.SelectedCoach == 0) {
            FilterData.Coach = FALSE;
        }
        TrainingType = 0;

        if ((NumPlayers = FilterPlayers(0)) == 0) {
            SetDefaultFilters();
            MenuFlag.SortNow = TRUE;
        }
        if (NumPlayers < ScrollStart + 8) {
            ValidateSortedSquad();
            ScrollStart = 0;
        }

        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    if (MenuFlag.SortNow) {
        NumPlayers = FilterPlayers(1);
        SortSquad(NumPlayers);
        MenuFlag.SortNow = FALSE;
    }

    RowCoach = 0;
    for (i = 0; i < 5; i++) {
        if (CurrentCoach[i]) {
            if (CurrentCoach[i]->CoachId == TrainingParams.SelectedCoach) {
                Var1[i] = FCOL_Highlight;
            }
            sprintf(CoachNameBuffer1[i], "%c.%s", GetCoachInitial(CurrentCoach[i]), GetCoachSurname(CurrentCoach[i]));
            PCVar1[i] = CoachNameBuffer1[i];
            Var15[i] = (short) (int) CoachNameBuffer1[i];    // any number would do: the item of the table only switches the panel off
            Var2[i] = CurrentCoach[i]->Grade;
            sprintf(SkillText1[i], "%s", GetTextAddr(coach_skill_text[CurrentCoach[i]->Skill[0]]));
            if (CurrentCoach[i]->Skill[1] != COACH_NO_SKILL) {
                sprintf(SkillText1[i], "%s, %s", SkillText1[i], GetTextAddr(coach_skill_text[CurrentCoach[i]->Skill[1]]));
            }
            PCVar2[i] = SkillText1[i];
            Var6[i] = colour_code[i];
            RowCoach++;
        }
    }

    SetupStaffNameListForPopUp(NULL);

    for (i = 0; i < 32; i++) {
        PlayerNameBuffer[0][i][0] = '\0';    // both halves of the table, one behind the other
    }

    RowPlayer = 0;
    for (plr = 0, i = 0; plr < 8; plr++) {
        k = i + ScrollStart;
        if (k >= 0 && k < 32) {
            trng_idx = GetPlayersTrainingIndex(SortedSquad[k]);
            if (trng_idx != -1) {
                sprintf(PlayerNameBuffer[0][i], "%s", PMW_GetPlayerNameStr(SortedSquad[k]));
                PCVar3[i] = PlayerNameBuffer[0][i];
                RowPlayer++;
                Var16[i] = SortedSquad[k];
                Var5[i] = 855;

                option = GetPlayersFlaggedTraining(SortedSquad[k], 0);
                temp_coach = GetCoachAssignedToPlayer(SortedSquad[k]);
                temp_coach_id = GetCoachId(temp_coach);
                if (option >= PLR_NO_TRAINING && option <= PLR_PENALTY_TRAINING) {
                    sprintf(PString1[i], "%s", GetTextAddr(skills_trng_text[option]));
                    Var20[i] = skills_trng_icons[option];
                    PCVar4[i] = PString1[i];

                    if (option > 0 && temp_coach_id > 0) {
                        for (j = 0; j < 5; j++) {
                            if (temp_coach_id == GetCoachId(CurrentCoach[j])) {
                                Var14[i] = colour_code[j];
                                break;
                            }
                        }
                    } else if (temp_coach_id == 0) {
                        Var7[i] = 9;
                    }

                    if (AssessProgressOnPlrTrng(SortedSquad[k], option) == CANNOT_IMPROVE_ANY_MORE) {
                        Var8[i] = 0;
                    } else {
                        if (IsPlayerFlaggedForNewTraining(trng_idx, 0)) {
                            temp_option = GetPlayersFlaggedTraining(SortedSquad[k], 0);
                        } else {
                            temp_option = GetPlayersCurrentTraining(SortedSquad[k], 0);
                        }
                        status = GetApproxWksOnPlrTrng(SortedSquad[k], temp_option);
                        if (status >= 0) {
                            Var8[i] = status;
                        } else if (temp_option != PLR_NO_TRAINING) {
                            Var22[i] = 2482;
                        }
                    }
                }

                status = GetStatusForTeamTrng(trng_idx, 0);
                if (status & 2) {
                    Var18[i] = I_TeamTrngInj;
                } else if (status & 1) {
                    Var18[i] = I_NoTeamTrng;
                } else {
                    Var18[i] = I_DoTeamTrng;
                }
                i++;
            }
        }
    }

    if (num_staff > 0) {
        TablePtr1 = BlankTable;
        if (TrainingType == 0) {
            Var4[0] = FCOL_Highlight;
            Var4[1] = 0;
        } else {
            Var4[0] = 0;
            Var4[1] = FCOL_Highlight;
        }
    }

    if (TrainingParams.CurrentSkillsOption >= PLR_NO_TRAINING && TrainingParams.CurrentSkillsOption <= PLR_PENALTY_TRAINING) {
        Var3[0] = skills_trng_text[TrainingParams.CurrentSkillsOption];
        Var21[TrainingParams.CurrentSkillsOption] = FCOL_Highlight;
    } else {
        Var3[0] = 855;
    }

    TablePtr2 = BlankTable;

    if (FilterData.Improved) {
        Var3[9] = 2526;
    } else if (FilterData.Coach) {
        Var3[9] = 1053;
    } else if (FilterData.InTraining) {
        Var3[9] = 1054;
    } else if (FilterData.NotTraining) {
        Var3[9] = 1055;
    }
}

/*
================
DrawShadedBackground

The dark areas behind the tables and headings
================
*/
static void DrawShadedBackground(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(250, 186, 162, 20, 75);
    DoTransFill(200, 186, 46, 20, 75);
    DoTransFill(420, 185, 194, 254, 50);
    DoTransFill(32, 406, 340, 20, 50);
    DoTransFill(32, 67, 580, 20, 75);
}

/*
================
SortSquad

Sorts the first squad_count players of SortedSquad[] by position, then by their shirts' numbers
================
*/
static void SortSquad(short squad_count)
{
    SetAllSortListPSX(SORT_POSITION, SORT_SHIRT, SORT_NONE, SORT_NONE);
    qsort(SortedSquad, squad_count, sizeof(PSize), SortProcedure);
}

/*
================
Func_SetTeamTraining

The sign beside a player: he takes part in the team's training, or he doesn't. An injured player stays as he is.
================
*/
static short Func_SetTeamTraining(HOTSPOT_ITEM *HS_Ptr)
{
    PSize player_id;    // our name
    short trng_index;    // our name
    short status;    // our name

    player_id = SortedSquad[HS_Ptr->HS_TabRowNum + ScrollStart];
    trng_index = GetPlayersTrainingIndex(player_id);
    if (trng_index != -1) {
        status = GetStatusForTeamTrng(trng_index, 0);
        if ((status & 2) == 0) {
            SetStatusForTeamTrng(trng_index, 0, status ^ 1);
        }
        return MENU_REDRAW;
    } else {
        return MENU_NOEXIT;
    }
}

/*
================
Func_InitSkillsTrngOptionsPopUp

Gets the list of skills ready: every one can be chosen
================
*/
static short Func_InitSkillsTrngOptionsPopUp(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short i;

    TrainingType = 0;
    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    for (i = 1; i < 9; i++) {
        MenuPtr[i].Status = DDMI_ACTIVE;
    }
    return MENU_DDM_STAY;
}

/*
================
Func_RestFromTraining
================
*/
static short Func_RestFromTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_NO_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetPhysicalTraining
================
*/
static short Func_SetPhysicalTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_PHYSICAL_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetPenaltyTraining
================
*/
static short Func_SetPenaltyTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_PENALTY_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetFreekickTraining
================
*/
static short Func_SetFreekickTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_FREEKICK_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetKeepingTraining
================
*/
static short Func_SetKeepingTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_KEEPING_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetHeadingTraining
================
*/
static short Func_SetHeadingTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_HEADING_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetPassingTraining
================
*/
static short Func_SetPassingTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_PASSING_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetShootingTraining
================
*/
static short Func_SetShootingTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_SHOOTING_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetTacklingTraining
================
*/
static short Func_SetTacklingTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_TACKLING_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SetBallSkillsTraining
================
*/
static short Func_SetBallSkillsTraining(HOTSPOT_ITEM *HS_Ptr)
{
    TrainingParams.CurrentSkillsOption = PLR_BALL_SKILLS_TRAINING;
    return MENU_REDRAW;
}

/*
================
Func_SelectPlayer

Goes to the page of the player
================
*/
static short Func_SelectPlayer(HOTSPOT_ITEM *HS_Ptr)
{
    PSize player_id;

    player_id = SortedSquad[HS_Ptr->HS_TabRowNum + ScrollStart];
    if (player_id != -1) {
        ViewPlayer = player_id;
        PlayerMenu_CameFrom = MENU_J_MN7_2;
        MenuOption = MENU_M_MN4;
        return MENU_EXIT;
    } else {
        return MENU_NOEXIT;
    }
}

/*
================
Func_SetSkillsCoaching

Gives a player the skill and the coach that are chosen at the top. Without a coach only the rest from training can be given.
================
*/
static short Func_SetSkillsCoaching(HOTSPOT_ITEM *HS_Ptr)
{
    short coach_id;
    short player_id;

    player_id = SortedSquad[HS_Ptr->HS_TabRowNum + ScrollStart];
    if (player_id >= 0 && player_id < ACTIVE_PLAYERS) {
        if (TrainingParams.SelectedCoach > 0 || TrainingParams.CurrentSkillsOption == PLR_NO_TRAINING) {
            FlagPlayerForNewTraining(player_id, 0, TrainingParams.CurrentSkillsOption);
            if (TrainingParams.CurrentSkillsOption == PLR_NO_TRAINING) {
                coach_id = 0;
            } else {
                coach_id = TrainingParams.SelectedCoach;
            }
            AssignCoachToPlayer(player_id, coach_id);
            if (GetNumImprovedPlayers() > 0) {
                MenuFlag.AnyImproved = TRUE;
                TrainingParams.SeenImprovedPlrs = FALSE;
            }
        }
    } else {
        return MENU_NOEXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_SelectCoach

Chooses the coach who trains the players from now on
================
*/
static short Func_SelectCoach(HOTSPOT_ITEM *HS_Ptr)
{
    if (CurrentCoach[HS_Ptr->HS_TabRowNum]) {
        TrainingParams.SelectedCoach = CurrentCoach[HS_Ptr->HS_TabRowNum]->CoachId;
        if (FilterData.Coach) {
            MenuFlag.SortNow = TRUE;
        }
        return MENU_REDRAW;
    } else {
        return MENU_NOEXIT;
    }
}

/*
================
Func_InitFilterPopUp
================
*/
static short Func_InitFilterPopUp(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;    // our name

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    InitFilterPopUpTicks(MenuPtr);
    return MENU_DDM_STAY;
}

/*
================
Func_FilterPopUpClick

Changes which players are shown. The kinds of players can be combined, though one of them always stays on. Of the four choices below them only one can
be on, and it brings back all kinds. A choice that leaves nobody in the list isn't taken.
================
*/
static short Func_FilterPopUpClick(DROP_MENU_HEADER *DMHPtr)
{
    short any_change;
    FilterDataT temp_filter_data;
    short menu_line;    // our name: the line of PopUp_FilterOptions[]

    any_change = TRUE;
    menu_line = DMHPtr->ItemID + 1;
    temp_filter_data = FilterData;

    switch (menu_line) {
    case 1:
        FilterData.Kpr = TRUE;
        FilterData.Def = TRUE;
        FilterData.Mid = TRUE;
        FilterData.Fwd = TRUE;
        break;

    case 2:
        FilterData.Kpr = !FilterData.Kpr;
        if (FilterData.Kpr + FilterData.Def + FilterData.Mid + FilterData.Fwd == 0) {
            FilterData.Kpr = TRUE;
        }
        break;

    case 3:
        FilterData.Def = !FilterData.Def;
        if (FilterData.Kpr + FilterData.Def + FilterData.Mid + FilterData.Fwd == 0) {
            FilterData.Def = TRUE;
        }
        break;

    case 4:
        FilterData.Mid = !FilterData.Mid;
        if (FilterData.Kpr + FilterData.Def + FilterData.Mid + FilterData.Fwd == 0) {
            FilterData.Mid = TRUE;
        }
        break;

    case 5:
        FilterData.Fwd = !FilterData.Fwd;
        if (FilterData.Kpr + FilterData.Def + FilterData.Mid + FilterData.Fwd == 0) {
            FilterData.Fwd = TRUE;
        }
        break;

    case 7:
        if (MenuFlag.AnyImproved) {
            FilterData.Improved = !FilterData.Improved;
            if (FilterData.Improved) {
                FilterData.Coach = FALSE;
                FilterData.InTraining = FALSE;
                FilterData.NotTraining = FALSE;
            }
            ResetPlrTypeFilterSettings();
        } else {
            any_change = FALSE;
        }
        break;

    case 8:
        FilterData.Coach = !FilterData.Coach;
        if (FilterData.Coach) {
            FilterData.Improved = FALSE;
            FilterData.InTraining = FALSE;
            FilterData.NotTraining = FALSE;
            ResetPlrTypeFilterSettings();
        }
        break;

    case 9:
        FilterData.InTraining = !FilterData.InTraining;
        if (FilterData.InTraining) {
            FilterData.Improved = FALSE;
            FilterData.Coach = FALSE;
            FilterData.NotTraining = FALSE;
            ResetPlrTypeFilterSettings();
        }
        break;

    case 10:
        FilterData.NotTraining = !FilterData.NotTraining;
        if (FilterData.NotTraining) {
            FilterData.Improved = FALSE;
            FilterData.Coach = FALSE;
            FilterData.InTraining = FALSE;
            ResetPlrTypeFilterSettings();
        }
        break;

    default:
        any_change = FALSE;
        break;
    }

    if (FilterPlayers(0) == 0) {
        any_change = FALSE;
        FilterData = temp_filter_data;
    }
    if (any_change) {
        MenuFlag.SortNow = TRUE;
        TrainingParams.SeenImprovedPlrs = TRUE;
        ScrollStart = 0;
    }
    MenuFlag.Redraw = TRUE;
    InitFilterPopUpTicks(DMHPtr->VoidPtr);
    return MENU_DDM_STAY;
}

/*
================
InitFilterPopUpTicks

Gets the list of filters ready: a tick for those that are on, and none of those can be chosen that would leave nobody
================
*/
static short InitFilterPopUpTicks(DROP_MENU_ITEM *MenuPtr)
{
    FilterDataT temp_filter_data;
    short i;    // our name

    i = 0;
    do {
        if (MenuPtr[i].Type == DDMI_ITEM_IMM) {
            MenuPtr[i].Status = DDMI_ACTIVE;
        }
        i++;
    } while (MenuPtr[i].Type != DDMI_END);

    temp_filter_data = FilterData;

    FilterData.Kpr = TRUE;
    FilterData.Def = FALSE;
    FilterData.Mid = FALSE;
    FilterData.Fwd = FALSE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[2].Status = DDMI_INACTIVE;
        temp_filter_data.Kpr = FALSE;
    }

    FilterData.Kpr = FALSE;
    FilterData.Def = TRUE;
    FilterData.Mid = FALSE;
    FilterData.Fwd = FALSE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[3].Status = DDMI_INACTIVE;
        temp_filter_data.Def = FALSE;
    }

    FilterData.Kpr = FALSE;
    FilterData.Def = FALSE;
    FilterData.Mid = TRUE;
    FilterData.Fwd = FALSE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[4].Status = DDMI_INACTIVE;
        temp_filter_data.Mid = FALSE;
    }

    FilterData.Kpr = FALSE;
    FilterData.Def = FALSE;
    FilterData.Mid = FALSE;
    FilterData.Fwd = TRUE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[5].Status = DDMI_INACTIVE;
        temp_filter_data.Fwd = FALSE;
    }

    FilterData = temp_filter_data;

    if (GetNumImprovedPlayers() == 0 && !MenuFlag.AnyImproved) {
        MenuPtr[7].Status = DDMI_INACTIVE;
    }

    FilterData.Kpr = TRUE;
    FilterData.Def = TRUE;
    FilterData.Mid = TRUE;
    FilterData.Fwd = TRUE;
    FilterData.Coach = TRUE;
    FilterData.Improved = FALSE;
    FilterData.InTraining = FALSE;
    FilterData.NotTraining = FALSE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[8].Status = DDMI_INACTIVE;
    }

    FilterData.Coach = FALSE;
    FilterData.Improved = FALSE;
    FilterData.InTraining = TRUE;
    FilterData.NotTraining = FALSE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[9].Status = DDMI_INACTIVE;
    }

    FilterData.Coach = FALSE;
    FilterData.Improved = FALSE;
    FilterData.InTraining = FALSE;
    FilterData.NotTraining = TRUE;
    if (FilterPlayers(0) == 0) {
        MenuPtr[10].Status = DDMI_INACTIVE;
    }

    FilterData = temp_filter_data;

    if (FilterData.Kpr) {
        MenuPtr[2].Status |= DDMI_TICKED;
    }
    if (FilterData.Def) {
        MenuPtr[3].Status |= DDMI_TICKED;
    }
    if (FilterData.Mid) {
        MenuPtr[4].Status |= DDMI_TICKED;
    }
    if (FilterData.Fwd) {
        MenuPtr[5].Status |= DDMI_TICKED;
    }

    if (FilterData.Improved) {
        MenuPtr[7].Status |= DDMI_TICKED;
    }
    if (FilterData.Coach) {
        MenuPtr[8].Status |= DDMI_TICKED;
    } else if (FilterData.InTraining) {
        MenuPtr[9].Status |= DDMI_TICKED;
    } else if (FilterData.NotTraining) {
        MenuPtr[10].Status |= DDMI_TICKED;
    }
    return MENU_DDM_STAY;
}

/*
================
SetDefaultFilters

Shows everybody
================
*/
static void SetDefaultFilters(void)
{
    FilterData.Kpr = TRUE;
    FilterData.Def = TRUE;
    FilterData.Mid = TRUE;
    FilterData.Fwd = TRUE;
    FilterData.Improved = FALSE;
    FilterData.Coach = FALSE;
    FilterData.InTraining = FALSE;
    FilterData.NotTraining = FALSE;
    FilterData.SortOrder = SORT_POSITION;
}

/*
================
ResetPlrTypeFilterSettings

Shows players of every kind
================
*/
static void ResetPlrTypeFilterSettings(void)
{
    FilterData.Kpr = TRUE;
    FilterData.Def = TRUE;
    FilterData.Mid = TRUE;
    FilterData.Fwd = TRUE;
}

/*
================
FilterPlayers

How many players of the squad pass the filters. With 1 as mode they are put into SortedSquad[], if there are any.
================
*/
static short FilterPlayers(short mode)
{
    short i;
    PSize temp_squad[32];
    PSize filtered_squad[32];
    short count;
    CoachInfoT *temp_coach;
    short plr_type;
    short trng_index;
    short option;    // our name
    short j;    // our name

    PMW_GetSquad(ViewSquad);

    for (i = 0; i < 32; i++) {
        if (GetPlayersTrainingIndex(Squad[i]) != -1) {
            temp_squad[i] = Squad[i];
        } else {
            temp_squad[i] = -1;
        }
        filtered_squad[i] = -1;
    }

    for (i = 0; i < 32; i++) {
        if (temp_squad[i] > -1 && temp_squad[i] < ACTIVE_PLAYERS) {
            plr_type = PMW_GetPositionType(temp_squad[i]);
            if ((plr_type == PTYPE_KPR && FilterData.Kpr) || (plr_type == PTYPE_DEF && FilterData.Def) ||
                    (plr_type == PTYPE_MID && FilterData.Mid) || (plr_type == PTYPE_FWD && FilterData.Fwd)) {
                filtered_squad[i] = temp_squad[i];
            }
        }
    }

    if (FilterData.Improved) {
        for (i = 0; i < 32; i++) {
            if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
                option = GetPlayersCurrentTraining(filtered_squad[i], 0);
                if (AssessProgressOnPlrTrng(filtered_squad[i], option) != CANNOT_IMPROVE_ANY_MORE) {
                    filtered_squad[i] = -1;
                }
            }
        }
    } else if (FilterData.Coach) {
        if (TrainingParams.SelectedCoach == 0) {
            DoMessageBox(GetTextAddr(1103), 0);
        } else {
            for (i = 0; i < 32; i++) {
                if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
                    if (GetPlayersFlaggedTraining(filtered_squad[i], 0) != PLR_NO_TRAINING) {
                        temp_coach = GetCoachAssignedToPlayer(filtered_squad[i]);
                        if (!temp_coach) {
                            filtered_squad[i] = -1;
                        } else if (temp_coach->CoachId != TrainingParams.SelectedCoach) {
                            filtered_squad[i] = -1;
                        }
                    } else {
                        filtered_squad[i] = -1;
                    }
                }
            }
        }
    } else if (FilterData.InTraining) {
        for (i = 0; i < 32; i++) {
            if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
                trng_index = GetPlayersTrainingIndex(filtered_squad[i]);
                if (trng_index != -1) {
                    if (GetPlayersFlaggedTraining(filtered_squad[i], 0) == PLR_NO_TRAINING || GetStatusForTeamTrng(trng_index, 0) != 0 ||
                            GetStatusForPlrTrng(trng_index, 0) != 0 || !GetCoachAssignedToPlayer(filtered_squad[i])) {
                        filtered_squad[i] = -1;
                    }
                }
            }
        }
    } else if (FilterData.NotTraining) {
        for (i = 0; i < 32; i++) {
            if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
                trng_index = GetPlayersTrainingIndex(filtered_squad[i]);
                if (trng_index != -1) {
                    if (GetPlayersFlaggedTraining(filtered_squad[i], 0) != PLR_NO_TRAINING && GetStatusForTeamTrng(trng_index, 0) == 0 &&
                            GetStatusForPlrTrng(trng_index, 0) == 0 && GetCoachAssignedToPlayer(filtered_squad[i])) {
                        filtered_squad[i] = -1;
                    }
                }
            }
        }
    }

    for (i = 0, count = 0; i < 32; i++) {
        if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
            count++;
        }
    }

    if (count > 0 && mode == 1) {
        for (i = 0, j = 0; i < 32; i++) {
            SortedSquad[i] = -1;
            if (filtered_squad[i] >= 0 && filtered_squad[i] < ACTIVE_PLAYERS) {
                SortedSquad[j++] = filtered_squad[i];
            }
        }
    }
    return count;
}

/*
================
ValidateSortedSquad

Takes the players without training data out of SortedSquad[] and moves the others together
================
*/
static void ValidateSortedSquad(void)
{
    short i;
    short j;
    PSize temp_squad[32];

    for (i = 0; i < 32; i++) {
        temp_squad[i] = -1;
    }
    for (i = 0, j = 0; i < 32; i++) {
        if (GetPlayersTrainingIndex(SortedSquad[i]) != -1) {
            temp_squad[j++] = SortedSquad[i];
        }
    }
    for (i = 0; i < 32; i++) {
        SortedSquad[i] = temp_squad[i];
    }
}

/*
================
Func_ScrollUp

Eight players further down
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (NumPlayers < ScrollStart + 8) {
        return MENU_NOEXIT;
    }

    ScrollStart += 8;
    if (NumPlayers < ScrollStart + 8) {
        ScrollStart = NumPlayers - 8;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Eight players further up
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollStart <= 0) {
        return MENU_NOEXIT;
    }

    ScrollStart -= 8;
    if (ScrollStart < 0) {
        ScrollStart = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_GoToTeamTraining
================
*/
static short Func_GoToTeamTraining(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN6;
    return MENU_EXIT;
}

/*
================
Func_GoToStaffAppointments
================
*/
static short Func_GoToStaffAppointments(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_J_MN4;
    return MENU_EXIT;
}

/*
================
Func_CoachDetails

Goes to the page of a coach
================
*/
static short Func_CoachDetails(HOTSPOT_ITEM *HS_Ptr)
{
    if (!CurrentCoach[HS_Ptr->HS_TabRowNum]) {
        return MENU_NOEXIT;
    }
    ViewCoach = CurrentCoach[HS_Ptr->HS_TabRowNum];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_FuckOff

Called when the menu is left
================
*/
static void Func_FuckOff(void)
{
    if (MenuOption != MENU_J_MN21) {
        TrainingParams.SeenImprovedPlrs = FALSE;
        MenuFlag.AnyImproved = FALSE;
        FilterData.Improved = FALSE;
    }
    if (MenuOption == MENU_M_MN4) {
        PlayerMenu_CameFrom = MENU_J_MN7_2;
    } else if (MenuFlag.ReturnToPreviousMenu) {
        BecauseMenuNavigationIsPants(CurrentMenuOption, 1, 3);
    }
}

/*
================
Func_Done

Goes back to the menu that the player came from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuFlag.ReturnToPreviousMenu = TRUE;
    return MENU_EXIT;
}

/*
================
NoSkillsSessionsPlannedMessage

Says once that the week has no hours for this training, but only when the menu has been drawn
================
*/
static void NoSkillsSessionsPlannedMessage(short x, short y, short w, short h, short tabrow)
{
    if (!MenuFlag.MenuDrawn) {
        MenuFlag.MenuDrawn = TRUE;
    } else if (MenuFlag.NoSkillsSessionsPlanned) {
        DoMessageBox(GetTextAddr(2551), 0);
        MenuFlag.NoSkillsSessionsPlanned = FALSE;
    }
}

/*
================
RedrawScreen

Has the menu built anew when the filters have changed, for their list stays open
================
*/
static void RedrawScreen(short x, short y, short w, short h, short tabrow)
{
    if (MenuFlag.Redraw) {
        ForceReturnValue(MENU_REDRAW);
        MenuFlag.Redraw = FALSE;
    }
}

/*
================
SetTableRowForPlayers
================
*/
static void SetTableRowForPlayers(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowPlayer);
}

/*
================
SetTableRowForCoach
================
*/
static void SetTableRowForCoach(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowCoach);
}

/*
================
Func_Training

guess: once another button of this menu, for its table doesn't have it any more
================
*/
static short Func_Training(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

static MENU_ITEM PlayerTable[] = {
    { M_SPECIAL, { { 218, -10, 162, 24 } }, DrawBlankPanel_Special, NULL },
    { M_SPECIAL, { { 168, -10, 46, 24 } }, DrawBlankPanel_Special, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var16, NULL },
    { M_SPECIAL, { { 0, -10, 162, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 0, -10, 162, 20 } }, (void *) -1, Func_SelectPlayer },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_SPTR, { { 262, 0, ALIGN_LEFT, 2 } }, Var14, NULL },
    { M_ICON_SPTR, { { 218, 0, ALIGN_LEFT, 2 } }, Var20, NULL },
    { M_ICON_SPTR, { { 191, -10, ALIGN_TOP, 2 } }, Var18, NULL },
    { M_HOTSPOT, { { 181, -10, 20, 20 } }, (void *) -1, Func_SetTeamTraining },
    { M_NUMBER_SPTR, { { 348, 0, ALIGN_CENTRE, 2 } }, Var8, NULL },
    { M_TEXT_SPTR, { { 348, 0, ALIGN_CENTRE, 2 } }, Var22, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HOTSPOT, { { 218, -10, 162, 20 } }, (void *) -1, Func_SetSkillsCoaching },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM CoachTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, -8, 580, 20 } }, TableShadedBarSpecial, NULL },
    { M_NOPANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var15, NULL },
    { M_SPECIAL, { { 0, -8, 162, 20 } }, DrawBlankPanel_Special, Func_SelectCoach },
    { M_ICON_SPTR, { { 217, 0, ALIGN_LEFT, 2 } }, Var6, NULL },
    { M_TEXT_PTR_CPTR, { { 30, 0, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_NUMBER_SPTR, { { 185, 0, ALIGN_CENTRE, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 267, 0, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_J_MN7[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN7, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DrawShadedBackground, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &AnimRedrawScreen, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 36, ALIGN_LEFT, 2 } }, &Var3[3], NULL },
    { M_TEXT_IMM, { { 320, 34, ALIGN_CENTRE, 0 } }, (void *) 600, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 48, 202, ALIGN_LEFT, 2 } }, &Var3[9], NULL },
    { M_TEXT_IMM, { { 223, 202, ALIGN_CENTRE, 0 } }, (void *) 2527, NULL },
    { M_TEXT_IMM, { { 250, 202, ALIGN_LEFT, 0 } }, (void *) 796, NULL },
    { M_TEXT_IMM, { { 380, 202, ALIGN_CENTRE, 0 } }, (void *) 1402, NULL },
    { M_TEXT_IMM, { { 217, 76, ALIGN_CENTRE, 0 } }, (void *) 757, NULL },
    { M_TEXT_IMM, { { 299, 76, ALIGN_LEFT, 0 } }, (void *) 1285, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForPlayers, NULL },
    { M_TABLE, { { 32, 224, 0, 24 } }, PlayerTable, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForCoach, NULL },
    { M_TABLE, { { 32, 98, 0, 20 } }, CoachTable, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 322, 118, ALIGN_CENTRE, 2 } }, &Var3[2], NULL },
    { M_TEXT_SPTR, { { 322, 158, ALIGN_CENTRE, 2 } }, &Var3[4], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_ScrollUpDown, NULL },
    { EXMTP_BUTTON_IMM, { { 440, 191, 52, 28 } }, (void *) -1, Func_RestFromTraining },
    { EXMTP_BUTTON_IMM, { { 440, 241, 52, 28 } }, (void *) -1, Func_SetPhysicalTraining },
    { EXMTP_BUTTON_IMM, { { 440, 291, 52, 28 } }, (void *) -1, Func_SetKeepingTraining },
    { EXMTP_BUTTON_IMM, { { 440, 341, 52, 28 } }, (void *) -1, Func_SetHeadingTraining },
    { EXMTP_BUTTON_IMM, { { 440, 391, 52, 28 } }, (void *) -1, Func_SetPassingTraining },
    { EXMTP_BUTTON_IMM, { { 532, 191, 52, 28 } }, (void *) -1, Func_SetTacklingTraining },
    { EXMTP_BUTTON_IMM, { { 532, 241, 52, 28 } }, (void *) -1, Func_SetBallSkillsTraining },
    { EXMTP_BUTTON_IMM, { { 532, 291, 52, 28 } }, (void *) -1, Func_SetFreekickTraining },
    { EXMTP_BUTTON_IMM, { { 532, 341, 52, 28 } }, (void *) -1, Func_SetPenaltyTraining },
    { EXMTP_BUTTON_IMM, { { 532, 391, 52, 28 } }, (void *) -1, Func_SetShootingTraining },
    { M_ICON_IMM, { { 444, 195, ALIGN_TOPLEFT, 0 } }, (void *) I_Rest, NULL },
    { M_ICON_IMM, { { 444, 245, ALIGN_TOPLEFT, 0 } }, (void *) I_Training, NULL },
    { M_ICON_IMM, { { 444, 295, ALIGN_TOPLEFT, 0 } }, (void *) I_Keeping, NULL },
    { M_ICON_IMM, { { 444, 345, ALIGN_TOPLEFT, 0 } }, (void *) I_Heading, NULL },
    { M_ICON_IMM, { { 444, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Passing, NULL },
    { M_ICON_IMM, { { 536, 195, ALIGN_TOPLEFT, 0 } }, (void *) I_Tackling, NULL },
    { M_ICON_IMM, { { 536, 245, ALIGN_TOPLEFT, 0 } }, (void *) I_Control, NULL },
    { M_ICON_IMM, { { 536, 295, ALIGN_TOPLEFT, 0 } }, (void *) I_FreeKick, NULL },
    { M_ICON_IMM, { { 536, 345, ALIGN_TOPLEFT, 0 } }, (void *) I_Penalty, NULL },
    { M_ICON_IMM, { { 536, 395, ALIGN_TOPLEFT, 0 } }, (void *) I_Shooting, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var21, NULL },
    { M_TEXT_IMM, { { 466, 221, ALIGN_TOP, 0 } }, (void *) 855, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[1], NULL },
    { M_TEXT_IMM, { { 466, 271, ALIGN_TOP, 0 } }, (void *) 1353, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[2], NULL },
    { M_TEXT_IMM, { { 466, 321, ALIGN_TOP, 0 } }, (void *) 41, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[3], NULL },
    { M_TEXT_IMM, { { 466, 371, ALIGN_TOP, 0 } }, (void *) 42, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[4], NULL },
    { M_TEXT_IMM, { { 466, 421, ALIGN_TOP, 0 } }, (void *) 44, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[6], NULL },
    { M_TEXT_IMM, { { 558, 221, ALIGN_TOP, 0 } }, (void *) 43, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[7], NULL },
    { M_TEXT_IMM, { { 558, 271, ALIGN_TOP, 0 } }, (void *) 994, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[8], NULL },
    { M_TEXT_IMM, { { 558, 321, ALIGN_TOP, 0 } }, (void *) 612, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[9], NULL },
    { M_TEXT_IMM, { { 558, 371, ALIGN_TOP, 0 } }, (void *) 613, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var21[5], NULL },
    { M_TEXT_IMM, { { 558, 421, ALIGN_TOP, 0 } }, (void *) 45, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 60, 445, 128, 32 } }, (void *) 977, Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUp_FilterOptions, NULL },
    { EXMTP_BUTTON_IMM, { { 188, 445, 128, 32 } }, (void *) 461, Func_GoToTeamTraining },
    { EXMTP_BUTTON_IMM, { { 316, 445, 128, 32 } }, (void *) 975, Func_GoToStaffAppointments },
    { EXMTP_BUTTON_IMM, { { 444, 445, 128, 32 } }, (void *) 976, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &StaffPopUpTablePtr1, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_Triangle, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &AnimNoSessionsMessage, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_FuckOff, Func_NoExit }
};
