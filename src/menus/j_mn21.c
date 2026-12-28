// j_mn21.c -- the screen of one member of the staff

#define ColourValueT SharedColourValueT    // types.h has the other files' ColourValueT
#include "common.h"

void SetMenuTableRows(short Number);

#undef ColourValueT

typedef struct {
    short r;
    short g;
    short b;
} ColourValueT;

static short Func_NewContract(HOTSPOT_ITEM *HS_Ptr);
static short Func_SackCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_HireCoach(HOTSPOT_ITEM *HS_Ptr);
static short Func_OfferJob(HOTSPOT_ITEM *HS_Ptr);
static short Func_AgreeNewTerms(HOTSPOT_ITEM *HS_Ptr);
static short Func_GiveP45(HOTSPOT_ITEM *HS_Ptr);
static short Func_Cancel(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void Func_FuckOff(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void ShadedBox3(short x, short y, short w, short h, short tabrow);
static void SetTableRowForPlayerTable(short x, short y, short w, short h, short tabrow);
static void ElJefeEsUnHombreSucio(short x, short y, short w, short h, short tabrow);

static short ScrollStart = 0;
static struct {
    unsigned int Negotiating : 1;                   // 0x0
    unsigned int HireCoach : 1;                     // 0x0
    unsigned int SackCoach : 1;                     // 0x0
    unsigned int WageReview : 1;                    // 0x0
    unsigned int ContractExt : 1;                   // 0x0
    unsigned int ReturnToPreviousMenu : 1;          // 0x0
    unsigned int : 2;                               // 0x0
} MenuFlag = { 0 };
static MENU_ITEM ScrollButtons[] = {
    { M_ICON_SPTR, { { 30, 446, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM AvailableCoachButtons[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 507, 20 } }, (void *) 1052, Func_HireCoach },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM SkillsCoachButtons[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 20 } }, (void *) 63, Func_NewContract },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 234, 457, 169, 20 } }, (void *) 810, Func_SackCoach },
    { EXMTP_BUTTON_IMM, { { 403, 457, 169, 20 } }, (void *) 976, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &StaffPopUpTablePtr1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM PhysioAndDieticianButtons[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var6, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 169, 20 } }, (void *) 63, Func_NewContract },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 234, 457, 169, 20 } }, (void *) 810, Func_SackCoach },
    { EXMTP_BUTTON_IMM, { { 403, 457, 169, 20 } }, (void *) 976, Func_NoExit },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &StaffPopUpTablePtr1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM JobOfferButtons[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 198, 304, 120, 20 } }, (void *) 249, Func_OfferJob },
    { EXMTP_BUTTON_IMM, { { 322, 304, 120, 20 } }, (void *) 248, Func_Cancel },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM NewContractButtons[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 198, 304, 120, 20 } }, (void *) 96, Func_AgreeNewTerms },
    { EXMTP_BUTTON_IMM, { { 322, 304, 120, 20 } }, (void *) 1366, Func_Cancel },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM SackingButtons[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 198, 304, 120, 20 } }, (void *) 249, Func_GiveP45 },
    { EXMTP_BUTTON_IMM, { { 322, 304, 120, 20 } }, (void *) 248, Func_Cancel },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static PSize PlayersWithCoach[32];
static short NumPlayers;
static char PromptBuffer[81];
static short RowPlayers;
static char PString1[8][50];
static char PString2[2][50];
static char PString3[100];

static MENU_ITEM CoachLanguageTable[];
static MENU_ITEM PlayersTable[];

/*
================
Init_J_MN21

The screen of one member of the staff: who he is and what he wants, and below the players he works with, with their injuries, their fitness or their
training
================
*/
void Init_J_MN21(void)
{
    short i;
    short j;
    CoachInfoT *temp_coach;
    PSize player_id;
    short option;
    short assessment;
    PSize coach_id;
    short employment_status;
    short coach_skill[2];
    char wage_buffer[20];
    char contract_buffer[40];
    short trng_idx;
    short weeks;
    char *header;
    short injury_type;
    short injury_time;
    short lingo;    // our name
    short mood;     // our name
    PSize plr;      // our name
    short skill_text[11] = { 1353, 48, 41, 42, 44, 45, 43, 994, 416, 418, 1051 };
    short options_text[11] = { 855, 1353, 41, 42, 44, 45, 43, 994, 612, 613, 1922 };
    short plr_assessment_text[9] = { 1055, 1063, 1100, 1103, 1109, 1112, 1123, 1124, 1133 };
    short mood_text[7] = { 2471, 2472, 2473, 2474, 2475, 2476, 2477 };

    if (ViewCoach) {
        coach_id = GetCoachId(ViewCoach);
        employment_status = GetCoachStatus(ViewCoach);
        coach_skill[0] = GetCoachSpeciality(ViewCoach, 0);
        coach_skill[1] = GetCoachSpeciality(ViewCoach, 1);
    }

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_R2 | BUTTON_UP, Func_ScrollUp);
        EmployButton(BUTTON_R2 | BUTTON_DOWN, Func_ScrollDown);
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        MenuFlag.ReturnToPreviousMenu = FALSE;
        CurrentMenuOption = MenuOption;
        BecauseMenuNavigationIsPants(MenuOption, 2, 3);

        MenuFlag.HireCoach = FALSE;
        MenuFlag.SackCoach = FALSE;
        MenuFlag.ContractExt = FALSE;
        MenuFlag.WageReview = FALSE;
        NumPlayers = 0;

        for (i = 0; i < 32; i++) {
            PlayersWithCoach[i] = -1;
        }

        if (ViewCoach) {
            if (employment_status >= COACH_EMPLOYED) {
                if (coach_skill[0] == PHYSIOTHERAPY) {
                    for (i = 0; i < 32; i++) {
                        player_id = GetPlayerIdFromTrainingIndex(i);
                        if (player_id >= 0) {
                            if (PMW_GetInjuryFlag(player_id)) {
                                injury_type = PMW_InjuryType(player_id);
                            } else {
                                injury_type = 0;
                            }

                            if (injury_type > 0 || GetPhysioReportFlag(player_id) > 0) {
                                PlayersWithCoach[NumPlayers] = player_id;
                                NumPlayers++;
                            }
                        }
                    }
                } else if (coach_skill[0] == DIET_AND_FITNESS) {
                    for (i = 0; i < 32; i++) {
                        player_id = GetPlayerIdFromTrainingIndex(i);
                        if (player_id >= 0) {
                            if (FitnessProblem(player_id) || PMW_GetFitness(player_id) <= 80) {
                                PlayersWithCoach[NumPlayers] = player_id;
                                NumPlayers++;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < 32; i++) {
                        player_id = GetPlayerIdFromTrainingIndex(i);
                        if (player_id >= 0) {
                            temp_coach = GetCoachFromTrainingIndex(i);
                            if (temp_coach) {
                                if (coach_id == GetCoachId(temp_coach)) {
                                    PlayersWithCoach[NumPlayers] = player_id;
                                    NumPlayers++;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (ScrollStart >= NumPlayers - 8 || ScrollStart < 0) {
            ScrollStart = 0;
        }
    }

    for (i = 0; i < 32; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
        PCVar5[i] = GetTextAddr(-1);
        Var1[i] = -32768;
        Var2[i] = -1;
        Var3[i] = 0;
        Var4[i] = -1;
        Var5[i] = -1;
        Var6[i] = 0;
        Var7[i] = -32768;
        Var8[i] = -32768;
        Var9[i] = -1;
        Var10[i] = 0;
        Var11[i] = -1;
        Var12[i] = -1;
        Var13[i] = -32768;
        Var14[i] = -1;
    }

    for (i = 0; i < 8; i++) {
        PString1[i][0] = '\0';
    }
    for (i = 0; i < 2; i++) {
        PString2[i][0] = '\0';
    }
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 2; j++) {
            PlayerNameBuffer[j][i][0] = '\0';    // BUG: there are 16 names for each of the two teams
        }
    }

    MenuFlag.Negotiating = MenuFlag.HireCoach | MenuFlag.SackCoach | MenuFlag.ContractExt | MenuFlag.WageReview;

    if (MenuFlag.Negotiating) {
        if (MenuFlag.WageReview || MenuFlag.ContractExt) {
            TablePtr2 = NewContractButtons;
            Var5[1] = 1200;

            // BUG: the two texts are gone when this function is left, before the screen is drawn
            SetMessage(-1, -1, -1, -1, -1, GetCoachWageDemands(ViewCoach), -1, -1, -1, -1);
            strcpy(wage_buffer, BuildMessage(GetTextAddr(2312)));
            PCVar4[0] = wage_buffer;

            SetMessage(-1, -1, -1, -1, -1, GetCoachContractDemands(ViewCoach), -1, -1, -1, -1);
            strcpy(contract_buffer, BuildMessage(GetTextAddr(2313)));
            PCVar4[1] = contract_buffer;
        }
    } else {
        TablePtr2 = BlankTable;
    }

    if (employment_status == COACH_AVAILABLE) {
        TablePtr1 = AvailableCoachButtons;
    } else if (coach_skill[0] == PHYSIOTHERAPY || coach_skill[0] == DIET_AND_FITNESS) {
        TablePtr1 = PhysioAndDieticianButtons;
    } else {
        TablePtr1 = SkillsCoachButtons;
    }

    if (ViewCoach) {
        sprintf(CoachNameBuffer1[0], "%c.%s", GetCoachInitial(ViewCoach), GetCoachSurname(ViewCoach));
        PCVar1[0] = CoachNameBuffer1[0];
        Var1[1] = ViewCoach->Grade;

        header = PString3;
        sprintf(header, "%s", GetTextAddr(PMW_GetNationalityNo(ViewCoach->Nationality)));

        if (ViewCoach->Skill[0] == PHYSIOTHERAPY || ViewCoach->Skill[0] == DIET_AND_FITNESS) {
            sprintf(header, "%s   %s", header, GetTextAddr(skill_text[ViewCoach->Skill[0]]));
        } else if (ViewCoach->Skill[0] != COACH_NO_SKILL) {
            sprintf(header, "%s   %s: %s", header, GetTextAddr(411), GetTextAddr(skill_text[ViewCoach->Skill[0]]));
            if (ViewCoach->Skill[1] != COACH_NO_SKILL) {
                sprintf(header, "%s, %s", header, GetTextAddr(skill_text[ViewCoach->Skill[1]]));
            }
        }

        sprintf(header, "%s   %d", header, GetCoachAge(ViewCoach));
        if (GetCoachGender(ViewCoach) == 0) {
            sprintf(header, "%s   %s", header, GetTextAddr(1403));
        } else {
            sprintf(header, "%s   %s", header, GetTextAddr(1419));
        }
        PCVar1[1] = header;

        for (i = 0, j = 0; i < 5; i++) {
            lingo = GetCommonLanguageTextNo(ViewCoach->Languages[i]);
            if (lingo != -1) {
                Var2[j] = lingo;
                j++;
            }
        }

        if (ViewCoach->Status >= COACH_EMPLOYED) {
            if (employment_status == COACH_DUE_TO_RETIRE || employment_status == COACH_WANTS_BIGGER_CLUB || employment_status == COACH_WANTS_OUT) {
                Var6[0] = FCOL_spare1;
            }

            Var1[2] = GetCoachContractWks(ViewCoach);
            if (Var1[2] == 1) {
                Var1[3] = 2478;
            } else {
                Var1[3] = 2479;
            }

            LVar1[0] = GetCoachWages(ViewCoach);
            Var5[7] = 1439;
            Var5[8] = 2480;

            if (!MenuFlag.SackCoach) {
                for (i = 0; i < 8 && i < NumPlayers; i++) {
                    j = i + ScrollStart;

                    trng_idx = GetPlayersTrainingIndex(PlayersWithCoach[j]);
                    if (trng_idx != -1) {
                        sprintf(PlayerNameBuffer[0][i], "%s", PMW_GetPlayerNameStr(PlayersWithCoach[j]));
                        PCVar2[i] = PlayerNameBuffer[0][i];

                        Var7[i] = PlayersWithCoach[j];
                        if (!DoesCoachSpeakaDaSameLingo(ViewCoach, PMW_GetNationality(PlayersWithCoach[j]))) {
                            Var10[i] = 0;
                        }
                        Var7[i] = PlayersWithCoach[j];

                        if (coach_skill[0] == PHYSIOTHERAPY) {
                            plr = PlayersWithCoach[j];
                            injury_type = PMW_InjuryType(plr);
                            injury_time = PMW_GetInjuryTime(plr);
                            if (injury_type > 0) {
                                sprintf(PString1[i], "%s", GetTextAddr(injury_type + 200));
                            }
                            if (injury_time < 26) {
                                Var8[i] = injury_time;
                            } else {
                                Var8[i] = 26;
                                Var12[i] = 1198;
                            }
                            PCVar3[i] = PString1[i];

                            switch (GetInjuryStatus(PlayersWithCoach[j])) {
                            case 1:
                                Var4[i] = 2490;
                                break;
                            case 2:
                                Var4[i] = 2491;
                                break;
                            case 3:
                                Var4[i] = 2492;
                                break;
                            case 4:
                                Var4[i] = 2493;
                                break;
                            case 5:
                                Var4[i] = 2494;
                                break;
                            case 7:
                                Var4[i] = 2495;
                                break;
                            case 6:
                                Var4[i] = 2496;
                                break;
                            }
                        } else if (coach_skill[0] == DIET_AND_FITNESS) {
                            Var4[i] = GetDietReportText(PlayersWithCoach[j]);
                            Var13[i] = PMW_GetFitness(PlayersWithCoach[j]);
                            Var14[i] = 620;
                            if (FitnessProblem(PlayersWithCoach[j])) {
                                weeks = GetApproxDietWks(PlayersWithCoach[j]);
                                Var8[i] = weeks;
                            }
                        } else {
                            if (IsPlayerFlaggedForNewTraining(trng_idx, 0)) {
                                option = GetPlayersFlaggedTraining(PlayersWithCoach[j], 0);
                            } else {
                                option = GetPlayersCurrentTraining(PlayersWithCoach[j], 0);
                            }

                            if (option >= 0 && option < 10) {
                                sprintf(PString1[i], "%s", GetTextAddr(options_text[option]));
                                PCVar3[i] = PString1[i];

                                assessment = AssessProgressOnPlrTrng(PlayersWithCoach[j], option);
                                if (assessment == 1) {
                                    Var4[i] = plr_assessment_text[1];
                                    Var8[i] = 0;
                                } else {
                                    if (IsPlayerFlaggedForNewTraining(trng_idx, 0)) {
                                        option = GetPlayersFlaggedTraining(PlayersWithCoach[j], 0);
                                    } else {
                                        option = GetPlayersCurrentTraining(PlayersWithCoach[j], 0);
                                    }

                                    weeks = GetApproxWksOnPlrTrng(PlayersWithCoach[j], option);
                                    if (weeks >= 0) {
                                        Var4[i] = plr_assessment_text[assessment];
                                        Var8[i] = weeks;
                                    } else {
                                        Var4[i] = 2481;
                                        Var11[i] = 2482;
                                    }
                                }
                            }
                        }
                    }
                }

                if (NumPlayers > 8) {
                    Var3[0] = 32;
                    RowPlayers = 8;
                    TablePtr3 = ScrollButtons;
                } else {
                    Var3[0] = 0;
                    RowPlayers = NumPlayers;
                    TablePtr3 = BlankTable;
                }
            }
        } else {
            RowPlayers = 0;
            Var1[2] = GetCoachContractDemands(ViewCoach);
            if (Var1[2] == 1) {
                Var1[8] = 2497;
            } else {
                Var1[8] = 185;
            }
            LVar1[0] = GetCoachWageDemands(ViewCoach);
            Var5[7] = 2483;
            Var5[8] = 2484;
        }

        mood = GetCoachMood(ViewCoach) / 16;
        if (mood >= 7) {
            mood = 6;
        }
        Var5[9] = mood_text[mood];
        Var1[5] = GetCoachPopularity(ViewCoach);

        if (!MenuFlag.Negotiating) {
            if (NumPlayers == 0) {
                if (employment_status >= COACH_EMPLOYED) {
                    if (coach_skill[0] == PHYSIOTHERAPY) {
                        Var5[2] = 1449;
                    } else if (coach_skill[0] == DIET_AND_FITNESS) {
                        Var5[2] = 1450;
                    } else if (GetNumSessionsTrained(10) == 28) {
                        Var5[2] = 2485;
                    } else {
                        Var5[2] = 2486;
                    }
                }
            } else {
                Var5[3] = 2487;
                Var5[5] = 1059;
                Var5[6] = 1402;
                if (coach_skill[0] == PHYSIOTHERAPY) {
                    Var5[4] = 1486;
                } else if (coach_skill[0] == DIET_AND_FITNESS) {
                    Var5[4] = 245;
                } else {
                    Var5[4] = 445;
                }
            }
        }
    }

    SetupStaffNameListForPopUp(ViewCoach);
}

/*
================
Func_NewContract

Opens the talks about the wage and the contract of the coach, when he wants more and isn't about to leave
================
*/
static short Func_NewContract(HOTSPOT_ITEM *HS_Ptr)
{
    short status;    // our name

    // BUG: the two flags are set only below, so the message always comes and the talks never do
    if (!MenuFlag.WageReview && !MenuFlag.ContractExt) {
        DoMessageBox(GetTextAddr(1158), 0);
    }

    status = GetCoachStatus(ViewCoach);
    if (status == COACH_DUE_TO_RETIRE || status == COACH_WANTS_BIGGER_CLUB || status == COACH_WANTS_OUT ||
        (!MenuFlag.WageReview && !MenuFlag.ContractExt)) {
        return MENU_NOEXIT;
    }

    if (GetCoachWageDemands(ViewCoach) > GetCoachWages(ViewCoach)) {
        MenuFlag.WageReview = TRUE;
    }
    if (GetCoachContractDemands(ViewCoach) > 0) {
        MenuFlag.ContractExt = TRUE;
    }
    return MENU_REDRAW;
}

/*
================
Func_SackCoach

Dismisses the coach after a question, if the club can pay up his contract
================
*/
static short Func_SackCoach(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT hotspotchecktext[3] = {
        { 392, 296, 140, 30, 248, 10, 0, 0 },
        { 248, 296, 140, 30, 249, 10, 0, 0 },
        { 0, 0, 0, 0, -1, 10, 0, 0 }
    };

    if (MenuFlag.SackCoach) {
        return MENU_NOEXIT;
    }

    if (CanPayUpCoachContract(ViewCoach)) {
        if (DoHotspotBox(GetTextAddr(422), 0, hotspotchecktext) == 0) {
            return MENU_REDRAW;
        }
        TerminateEmployment(ViewCoach);
        MenuOption = MENU_J_MN4;
        MenuFlag.SackCoach = FALSE;
        MenuFlag.ReturnToPreviousMenu = TRUE;
        return MENU_EXIT;
    }

    DoMessageBox(GetTextAddr(2531), 0);
    MenuOption = MENU_J_MN4;
    return MENU_REDRAW;
}

/*
================
Func_HireCoach

Takes the coach on and goes back to the list of the staff
================
*/
static short Func_HireCoach(HOTSPOT_ITEM *HS_Ptr)
{
    EmployCoach(ViewCoach);
    MenuOption = MENU_J_MN4;
    MenuFlag.HireCoach = FALSE;
    return MENU_EXIT;
}

/*
================
Func_OfferJob

Takes the coach on, like Func_HireCoach(). Its button is in JobOfferButtons[], which nothing shows.
================
*/
static short Func_OfferJob(HOTSPOT_ITEM *HS_Ptr)
{
    EmployCoach(ViewCoach);
    MenuOption = MENU_J_MN4;
    MenuFlag.HireCoach = FALSE;
    return MENU_EXIT;
}

/*
================
Func_AgreeNewTerms

Gives the coach the wage and the years that he wants
================
*/
static short Func_AgreeNewTerms(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuFlag.WageReview) {
        SetCoachWages(ViewCoach, GetCoachWageDemands(ViewCoach));
        SetCoachWageDemands(ViewCoach, 0);
        MenuFlag.WageReview = FALSE;
    }
    if (MenuFlag.ContractExt) {
        SetCoachContractWks(ViewCoach, GetCoachContractDemands(ViewCoach) * 52);
        SetCoachContractDemands(ViewCoach, 0);
        MenuFlag.ContractExt = FALSE;
    }
    return MENU_REDRAW;
}

/*
================
Func_GiveP45

Dismisses the coach without a question. Its button is in SackingButtons[], which nothing shows.
================
*/
static short Func_GiveP45(HOTSPOT_ITEM *HS_Ptr)
{
    TerminateEmployment(ViewCoach);
    MenuFlag.SackCoach = FALSE;
    MenuFlag.ReturnToPreviousMenu = TRUE;
    return MENU_EXIT;
}

/*
================
Func_Cancel

Neither takes the coach on nor dismisses him
================
*/
static short Func_Cancel(HOTSPOT_ITEM *HS_Ptr)
{
    MenuFlag.HireCoach = FALSE;
    MenuFlag.SackCoach = FALSE;
    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

One player further down the list
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuFlag.SackCoach) {
        return MENU_NOEXIT;
    }
    if (ScrollStart < NumPlayers - 8) {
        ScrollStart++;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

One player back up the list
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuFlag.SackCoach) {
        return MENU_NOEXIT;
    }
    if (ScrollStart > 0) {
        ScrollStart--;
    }
    return MENU_REDRAW;
}

/*
================
Func_FuckOff

What happens when the screen is left: the player's own screen is to come back here, and Func_Done() goes back by the list of the screens before
================
*/
static void Func_FuckOff(void)
{
    if (MenuOption == MENU_M_MN4) {
        PlayerMenu_CameFrom = MENU_J_MN21;
    } else if (MenuFlag.ReturnToPreviousMenu) {
        BecauseMenuNavigationIsPants(CurrentMenuOption, 1, 3);
    }
}

/*
================
Func_Done

Back to the screen before
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (MenuFlag.HireCoach || MenuFlag.SackCoach) {
        return MENU_NOEXIT;
    }
    MenuFlag.ReturnToPreviousMenu = TRUE;
    return MENU_EXIT;
}

/*
================
ShadedBox3

A dark box without a frame
================
*/
static void ShadedBox3(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
}

/*
================
SetTableRowForPlayerTable

Gives the table of the players its number of rows
================
*/
static void SetTableRowForPlayerTable(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(RowPlayers);
}

/*
================
ElJefeEsUnHombreSucio

The text for a coach who has no players to work with, in a box of w by h
================
*/
static void ElJefeEsUnHombreSucio(short x, short y, short w, short h, short tabrow)
{
    XDoTextAddr(x, y, GetTextAddr(Var5[2]), ALIGN_CENTRE, w, h);
}

static MENU_ITEM CoachLanguageTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 0, 0, ALIGN_LEFT, 2 } }, Var2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM PlayersTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var7, NULL },
    { M_SPECIAL, { { -10, -10, 150, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_ICON_SPTR, { { 180, 0, ALIGN_LEFT, 2 } }, Var10, NULL },
    { M_TEXT_PTR_CPTR, { { 200, 0, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_TEXT_SPTR, { { 304, 0, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_TEXT_SPTR, { { 531, 0, ALIGN_CENTRE, 2 } }, Var11, NULL },
    { M_NUMBER_SPTR, { { 531, 0, ALIGN_CENTRE, 2 } }, Var8, NULL },
    { M_TEXT_SPTR, { { 543, 0, ALIGN_LEFT, 2 } }, Var12, NULL },
    { M_NUMBER_SPTR, { { 224, 0, ALIGN_RIGHT, 2 } }, Var13, NULL },
    { M_TEXT_SPTR, { { 228, 0, ALIGN_LEFT, 2 } }, Var14, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_J_MN21[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN21, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 26, 62, 588, 378 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 40, 70, 560, 160 } }, ShadedBox3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 21, ALIGN_CENTRE, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 88, ALIGN_CENTRE, 4 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 60, 113, ALIGN_LEFT, 2 } }, (void *) 757, NULL },
    { M_NUMBER_SPTR, { { 220, 113, ALIGN_LEFT, 2 } }, &Var1[1], NULL },
    { M_TEXT_IMM, { { 60, 133, ALIGN_LEFT, 2 } }, (void *) 63, NULL },
    { M_NUMBER_SPTR, { { 220, 133, ALIGN_LEFT, 2 } }, &Var1[2], NULL },
    { M_TEXT_SPTR, { { 250, 133, ALIGN_LEFT, 2 } }, &Var1[3], NULL },
    { M_TEXT_SPTR, { { 236, 133, ALIGN_LEFT, 2 } }, &Var1[8], NULL },
    { M_TEXT_IMM, { { 60, 153, ALIGN_LEFT, 2 } }, (void *) 59, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_NUMBER_LPTR, { { 220, 153, ALIGN_LEFT, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_IMM, { { 440, 113, ALIGN_LEFT, 2 } }, (void *) 986, NULL },
    { M_TABLE, { { 440, 133, 5, 20 } }, CoachLanguageTable, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { 50, 238, ALIGN_LEFT, 2 } }, &Var5[3], NULL },
    { M_TEXT_SPTR, { { 240, 238, ALIGN_LEFT, 2 } }, &Var5[4], NULL },
    { M_TEXT_SPTR, { { 344, 238, ALIGN_LEFT, 2 } }, &Var5[5], NULL },
    { M_TEXT_SPTR, { { 571, 238, ALIGN_CENTRE, 2 } }, &Var5[6], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowForPlayerTable, NULL },
    { M_TABLE, { { 40, 258, 0, 20 } }, PlayersTable, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 320, 238, ALIGN_TOP, 2 } }, &Var5[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 258, ALIGN_TOP, 4 } }, PCVar4, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 278, ALIGN_TOP, 4 } }, &PCVar4[1], NULL },
    { M_SPECIAL, { { 35, 350, 570, 20 } }, ElJefeEsUnHombreSucio, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_ICON_IMM, { { 572, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_DTICK, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_FuckOff, Func_NoExit }
};
