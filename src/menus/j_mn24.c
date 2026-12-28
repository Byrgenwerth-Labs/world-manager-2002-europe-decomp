// j_mn24.c -- the main menu between the matches

#include "common.h"

void SetMenuTableRows(short Number);

static void FillVarsForDiv(short Division);
static void FillVarsForTopScorers(short Division);
static void FillVarsForTopFixtures(short Division);
static short Func_SelectDivision(DROP_MENU_HEADER *DMHPtr);
static void SetTableRowForBids(short x, short y, short w, short h, short tabrow);
static short Func_ViewBidsMadePlayer(HOTSPOT_ITEM *HS_Ptr);
static short Func_ViewSalesAgreedPlayer(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_Squad(HOTSPOT_ITEM *HS_Ptr);
static short Func_KickOff(HOTSPOT_ITEM *HS_Ptr);
static short Func_MatchDay(HOTSPOT_ITEM *HS_Ptr);
static short Func_GoGame(HOTSPOT_ITEM *HS_Ptr);
static void Func_SideBarTimer(short Startx, short Starty, short Width, short Height, short FrameNum);
static short Func_DEBUG(HOTSPOT_ITEM *HS_Ptr);
static short Func_InitDoneOptions(DROP_MENU_HEADER *DMHPtr);
static void FillDivisionPopUps(short Nation);
static short Func_ToggleBids(HOTSPOT_ITEM *HS_Ptr);
static short Func_Fixtures(HOTSPOT_ITEM *HS_Ptr);
static short Func_MatchStats(HOTSPOT_ITEM *HS_Ptr);

static short OldViewSquad = -1;
static int8 BidsScrollStart = 0;
static struct {
    unsigned int NewSeason : 1;                     // 0x0
    unsigned int RevertToHumanTeam : 1;             // 0x0
    unsigned int PlayGame : 1;                      // 0x0
    unsigned int NeverHereBefore : 1;               // 0x0
    unsigned int SquadHighlight : 1;                // 0x0
    unsigned int DisplayInfoPanel : 1;              // 0x0
    unsigned int DisplayBids : 1;                   // 0x0
    unsigned int DisplaySquadInfo : 1;              // 0x0
} Flag = { 0, 0, 0, 1, 0, 0, 0, 0 };
static MENU_ITEM BlankTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
static struct {
    short player_no;                                // 0x0
    short bids;                                     // 0x2
    short bidder;                                   // 0x4
    long top_bid;                                   // 0x8
} BidsAgreed[32];
static short BidsMade[4];
static short NumBidsAgreed;
static short RowBidsAgreed;
static short RowBidsMade;
static short games_played;
static DROP_MENU_ITEM PopUpDivisionList[9];
static DROP_MENU_ITEM PopUpNationList[9];
static short TheList[4][10];
static short TheList2[4][10];
static short FixtureSlotList[4][12];
static short Scroll;
static short TeamList[24];
static short div_size;
static long Timer;
static short FadeLevel;
static short ShowNow;
static short WantShow;
static short NeedToRedraw;
static short WhatFadingList[11];
static short PromoY;
static short PlayOffY;
static short RelegationY;
static short ShowPromotionLine;
static short ShowPlayOffLine;
static short ShowRelegationLine;
static short DivisionRedraw;
static short TeamRedraw;
static short NationRedraw;
static char String1[13][100];
static char String2[4][100];
static char String3[26][400];

static SPECIAL_ANIMATION SideBarTimer;
static DROP_MENU_ITEM GameListBar[];
static MENU_ITEM TeamListTable[];
static MENU_ITEM BidsMadeTable[];
static MENU_ITEM BidsAgreedTable[];

/*
================
Init_J_MN24

The main menu between the matches: the teams of a division on the left, the team that is picked with its next matches in the middle, and the player's own
bids or those for his players below. The tables on the right change by themselves, see Func_SideBarTimer().
================
*/
void Init_J_MN24(void)
{
    short human_team;
    short TempPlayer;
    short i;
    short j;
    short k;
    short Slot[3];
    short Counter;
    short Oppos;
    short Venue;
    short Comp;
    short FixWkDay;
    short FixDay;
    short FixMonth;
    short FixYear;
    short player;
    long bid_price;
    short pos;    // our name

    if (IsItNewMenu()) {
        if (PMW_SwapHumanFixture() == 1) {
            Flag.PlayGame = TRUE;
        } else {
            Flag.PlayGame = FALSE;
        }

        MenuCameFrom = MENU_A_MN1;
        SquadMenu_CameFrom = MENU_A_MN1;

        RowBidsMade = 0;
        RowBidsAgreed = 0;
        Timer = 0;
        FadeLevel = 100;
        human_team = PMW_FindHumanTeam();
        NeedToRedraw = TRUE;
        Scroll = 0;

        if (OldViewSquad != -1) {
            ViewSquad = OldViewSquad;
            OldViewSquad = -1;
        } else {
            ViewSquad = human_team;
        }

        CurrentDivision = GetRealLeagueDiv(ViewSquad);
        DivisionRedraw = TRUE;
        TeamRedraw = TRUE;
        NationRedraw = TRUE;

        if (PMW_GetDayNo() == 364) {
            Var2[5] = 765;
            Var2[6] = 765;
        } else {
            Var2[5] = 1;
            Var2[6] = 547;
        }
        Var2[7] = 552;
        Flag.DisplayBids = TRUE;
    }

    games_played = PMW_GetNumGamesPlayed(ViewSquad);
    if (games_played > 0) {
        Var12[0] = FCOL_White;
    } else {
        Var12[0] = FCOL_spare1;
    }

    if (DivisionRedraw) {
        DivisionRedraw = FALSE;
        for (i = 0; i < 24; i++) {
            TeamList[i] = TEAM_NONE;
        }
        div_size = PMW_GetDivisionSize(CurrentDivision);
        for (i = 0; i < div_size; i++) {
            TeamList[i] = DivisionTable[CurrentDivision][i];
        }
        AlphaSortTeams(TeamList, div_size, 1);
    }

    if (NationRedraw) {
        NationRedraw = FALSE;
        GetTakersAndMakers();

        for (i = 0; i < 11; i++) {
            WhatFadingList[i] = -1;
        }

        Counter = 0;
        for (i = 0; i < PMW_GetNumberOfDivisions(); i++) {
            WhatFadingList[Counter] = i;
            Counter++;
        }
        if (PMW_GetLastFixtureSlot(ViewSquad) > 0) {
            for (i = 0; i < PMW_GetNumberOfDivisions(); i++) {
                WhatFadingList[Counter] = i + 4;
                Counter++;
            }
        }

        ShowNow = WhatFadingList[0];
        ViewSquad = TeamList[0];    // BUG: with that the team of OldViewSquad is lost again
        for (i = Counter; i < 11; i++) {
            WhatFadingList[i] = -1;
        }
        FillDivisionPopUps(Base);
    }

    Var2[8] = PMW_GetLeagueName(CurrentDivision);

    for (i = 0; i < 18; i++) {
        Var1[i] = TeamList[Scroll + i];
        if (TeamList[Scroll + i] == ViewSquad) {
            Var8[i] = FCOL_Yellow;
        } else {
            Var8[i] = FCOL_White;
        }
    }

    Var12[1] = 1895;
    Var12[3] = -32768;
    Var12[5] = -32768;

    for (i = 0; i < 4; i++) {
        Var12[i + 2] = -32768;
        Var13[i] = -1;
        Var14[i] = -1;
        LVar1[i] = 0x80000000;
        LVar2[i] = 0x80000000;
    }

    for (i = 0; i < 4; i++) {
        BidsMade[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        BidsAgreed[i].player_no = -1;
        BidsAgreed[i].bids = 0;
        BidsAgreed[i].bidder = -1;
        BidsAgreed[i].top_bid = 0;
    }

    Var12[2] = 1897;
    RowBidsMade = 0;
    for (i = 0, j = 0; i < 4; i++) {
        player = PMW_GetBidPlayer(ViewSquad, i);
        if (player > 0) {
            BidsMade[j] = player;
            Var13[j] = player;
            if (PMW_GetClub(player) != 0) {
                Var14[j] = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetClub(player)));
            } else {
                Var14[j] = 789;
            }
            LVar1[j] = PMW_GetBidPrice(ViewSquad, i) * 100;
            j++;
            RowBidsMade++;
        }
    }
    if (j == 0) {
        Var12[3] = 402;
    }

    Var12[4] = 1898;
    NumBidsAgreed = 0;
    for (j = 0; j < 250; j++) {
        // GetClubReputation() is always 0, so BidsAgreed[] stays empty
        if (GetClubReputation(j)) {
            for (i = 0; i < 4; i++) {
                player = PMW_GetBidPlayer(j, i);
                if (player > 0) {
                    if (PMW_GetOnLoan(player)) {
                        if (PMW_GetLoanFromTeam(player) == ViewSquad) {
                            for (k = 0; k < 32; k++) {
                                if (BidsAgreed[k].player_no == player || BidsAgreed[k].player_no < 0) {
                                    break;
                                }
                            }
                            if (k < 32) {
                                BidsAgreed[k].bids++;
                                bid_price = PMW_GetBidPrice(j, i);
                                if (BidsAgreed[k].bids > 1) {
                                    BidsAgreed[k].bidder = -1;
                                    if (BidsAgreed[k].top_bid < bid_price) {
                                        BidsAgreed[k].top_bid = bid_price;
                                    }
                                } else {
                                    BidsAgreed[k].player_no = player;
                                    BidsAgreed[k].bidder = j;
                                    BidsAgreed[k].top_bid = bid_price;
                                    NumBidsAgreed++;
                                }
                            }
                        }
                    } else if (PMW_GetClub(player) == ViewSquad) {
                        for (k = 0; k < 32; k++) {
                            if (BidsAgreed[k].player_no == player || BidsAgreed[k].player_no < 0) {
                                break;
                            }
                        }
                        if (k < 32) {
                            BidsAgreed[k].bids++;
                            bid_price = PMW_GetBidPrice(j, i);
                            if (BidsAgreed[k].bids > 1) {
                                BidsAgreed[k].bidder = -1;
                                if (BidsAgreed[k].top_bid < bid_price) {
                                    BidsAgreed[k].top_bid = bid_price;
                                }
                            } else {
                                BidsAgreed[k].player_no = player;
                                BidsAgreed[k].bidder = j;
                                BidsAgreed[k].top_bid = bid_price;
                                NumBidsAgreed++;
                            }
                        }
                    }
                }
            }
        }
    }

    RowBidsAgreed = 0;
    for (i = 0, j = 0; i < 4; i++) {
        if (BidsAgreed[i].player_no >= 0) {
            Var14[j] = BidsAgreed[i].player_no;
            if (PMW_GetLoanList(BidsAgreed[i].player_no)) {
                LVar2[i] = 0x80000000;    // BUG: the row is j
            } else {
                LVar2[j] = BidsAgreed[i].top_bid * 100;
            }
            j++;
            RowBidsAgreed++;
        }
    }
    if (RowBidsAgreed > 4) {
        RowBidsAgreed = 4;
    }
    if (NumBidsAgreed == 0) {
        Var12[5] = 402;
    }

    for (i = 0; i < 7; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar1[i + 7] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        Var15[i] = -32768;
    }

    if (Flag.DisplayBids == TRUE) {
        TablePtr1 = BidsMadeTable;
        Var12[4] = -32768;
        Var12[5] = -32768;
    } else {
        TablePtr1 = BidsAgreedTable;
        Var12[2] = -32768;
        Var12[3] = -32768;
    }

    Var15[0] = 2604;
    Var15[1] = 157;

    if (TeamRedraw) {
        TeamRedraw = FALSE;
        Var2[9] = PMW_GetTeamNameNo(PMW_GetTeamNo(ViewSquad));

        for (i = 0; i < 3; i++) {
            Slot[i] = -1;
        }
        if (PMW_GetNextFixtureOppents(ViewSquad) != -1) {
            for (i = PMW_GetNextFixtureSlot(ViewSquad), Counter = 0; i < MAX_FIXTURES; i++) {
                if (PMW_GetHomeTeam(i) == ViewSquad || PMW_GetAwayTeam(i) == ViewSquad) {
                    Slot[Counter] = i;
                    Counter++;
                    if (Counter > 2) {
                        break;
                    }
                }
            }
        }

        for (i = 0; i < 3; i++) {
            if (Slot[i] != -1) {
                k = Slot[i];
                if (PMW_GetHomeTeam(k) == ViewSquad) {
                    Oppos = PMW_GetTeamNo(PMW_GetAwayTeam(k));
                } else if (PMW_GetAwayTeam(k) == ViewSquad) {
                    Oppos = PMW_GetTeamNo(PMW_GetHomeTeam(k));
                }
                Oppos = PMW_GetTeamNameNo(PMW_GetTeamNo(Oppos));

                if (PMW_GetVenue(k) == 0) {
                    if (PMW_GetHomeTeam(k) == ViewSquad) {
                        Venue = 102;
                    } else {
                        Venue = 103;
                    }
                } else {
                    Venue = 1498;
                }

                if (PMW_GetCompetition(k) == 0) {
                    Comp = 111;
                } else if (PMW_GetCompetition(k) == FIXTURE_TRAINING) {
                    Comp = 169;
                } else if (PMW_GetCompetition(k) == 1) {
                    Comp = 112;
                } else if (PMW_GetCompetition(k) == 2) {
                    Comp = 113;
                } else if (PMW_GetCompetition(k) == 3) {
                    Comp = 114;
                } else {
                    Comp = 1031;
                }

                JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetFixtureDate(k), &FixWkDay, &FixDay, &FixMonth, &FixYear);
                sprintf(String2[i], "%d/%d %s(%s)%s", FixDay, FixMonth + 1, GetTextAddr(Oppos), GetTextAddr(Venue), GetTextAddr(Comp));
                PCVar2[i] = String2[i];
            } else {
                PCVar2[i] = GetTextAddr(-1);
            }
        }

        sprintf(String1[0], "%s:", GetTextAddr(30));
        PCVar1[0] = String1[0];
        sprintf(String1[11], "%s", PMW_GetPlayerNameStr(PMW_FindManager(ViewSquad)));
        PCVar1[7] = String1[11];

        pos = GetRealLeaguePos(ViewSquad);
        DoColour(3, 3);
        sprintf(String1[1], "%s:", GetTextAddr(256));
        PCVar1[1] = String1[1];
        sprintf(String1[7], "%s", Number2Str(pos + 1));
        PCVar1[8] = String1[7];
        DoColour(3, 0);

        sprintf(String1[2], "%s:", GetTextAddr(255));
        PCVar1[2] = String1[2];
        PCVar1[9] = PMW_GetFormTextForTeam(ViewSquad);

        sprintf(String1[3], "%s:", GetTextAddr(1349));
        PCVar1[3] = String1[3];
        sprintf(String1[9], "%s:", PMW_GetOhweeshandsNumberStringWithCommas(PMW_GetStadCapacity(ViewSquad) * 1000));
        PCVar1[10] = String1[9];

        sprintf(String1[4], "%s:", GetTextAddr(257));
        PCVar1[4] = String1[4];
        sprintf(String1[10], "%s:", PMW_GetOhweeshandsNumberStringWithCommas(PMW_GetAvgAttendance(ViewSquad)));
        PCVar1[11] = String1[10];

        if (PMW_GetClubControl(ViewSquad) == 0) {
            TempPlayer = PMW_GetKeyPlayer(ViewSquad);
            if (TempPlayer > 0) {
                sprintf(String1[12], "%s", PMW_GetPlayerNameStr(TempPlayer));
                PCVar1[12] = String1[12];
            } else {
                PCVar1[12] = GetTextAddr(-1);
            }
            sprintf(String1[5], "%s:", GetTextAddr(754));
            PCVar1[5] = String1[5];

            TempPlayer = PMW_GetTopGoalScorer(ViewSquad);
            if (TempPlayer > 0) {
                sprintf(String1[8], "%s(%d)", PMW_GetPlayerNameStr(TempPlayer), PMW_GetGoals(TempPlayer));
            } else {
                sprintf(String1[8], "");
            }
            sprintf(String1[6], "%s:", GetTextAddr(880));
            PCVar1[6] = String1[6];
            PCVar1[13] = String1[8];
        } else {
            DoColour(3, 1);
            sprintf(String1[5], "%s:", GetTextAddr(1372));
            PCVar1[5] = String1[5];
            if (PMW_GetBalance(ViewSquad) != 0) {
                sprintf(String1[12], "%s", Number2Str(PMW_GetBalance(ViewSquad)));
            } else {
                sprintf(String1[12], "%s", GetTextAddr(125));
            }
            PCVar1[12] = String1[12];

            sprintf(String1[6], "%s:", GetTextAddr(260));
            PCVar1[6] = String1[6];
            if (PMW_FindClubBudget(ViewSquad) != 0) {
                sprintf(String1[8], "%s", Number2Str(PMW_FindClubBudget(ViewSquad)));
            } else {
                sprintf(String1[8], "%s", GetTextAddr(125));
            }
            PCVar1[13] = String1[8];
            DoColour(3, 0);
        }
    }

    NeedToRedraw = TRUE;
}

/*
================
Func_ViewBidsMadePlayer

The player for whom the club has made a bid
================
*/
static short Func_ViewBidsMadePlayer(HOTSPOT_ITEM *HS_Ptr)
{
    if (BidsMade[HS_Ptr->HS_TabRowNum] < 0) {
        return MENU_NOEXIT;
    }

    ViewPlayer = BidsMade[HS_Ptr->HS_TabRowNum];
    OldViewSquad = ViewSquad;
    if (PMW_GetOnLoan(ViewPlayer)) {
        ViewSquad = PMW_GetLoanFromTeam(ViewPlayer);
    } else {
        ViewSquad = PMW_GetClub(ViewPlayer);
    }
    MenuOption = MENU_M_MN4;
    PlayerMenu_CameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_ViewSalesAgreedPlayer

The player of the club for whom others have made bids
================
*/
static short Func_ViewSalesAgreedPlayer(HOTSPOT_ITEM *HS_Ptr)
{
    if (BidsAgreed[HS_Ptr->HS_TabRowNum].player_no < 0) {
        return MENU_NOEXIT;
    }

    ViewPlayer = BidsAgreed[HS_Ptr->HS_TabRowNum].player_no;
    OldViewSquad = ViewSquad;
    if (PMW_GetOnLoan(ViewPlayer)) {
        ViewSquad = PMW_GetLoanFromTeam(ViewPlayer);
    } else {
        ViewSquad = PMW_GetClub(ViewPlayer);
    }
    MenuOption = MENU_M_MN4;
    PlayerMenu_CameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
GetTakersAndMakers

Fills for each division TheList[] with the ten players with the most goals, and TheList2[] with the ten who play best. Goalkeepers are left out.
================
*/
void GetTakersAndMakers(void)
{
    short i;
    short j;
    short k;
    short Temp;
    short TempDiv;
    short flag;

    for (TempDiv = 0; TempDiv < 4; TempDiv++) {
        for (i = 0; i < 10; i++) {
            TheList[TempDiv][i] = -1;
            TheList2[TempDiv][i] = -1;
        }
    }

    for (i = 1; i < ACTIVE_PLAYERS; i++) {
        if (PMW_GetPositionType(i) != PTYPE_KPR) {
            if (PMW_GetClub(i) != TEAM_NONE) {
                if (PMW_GetNation(PMW_GetClub(i)) == Base) {
                    TempDiv = PMW_GetDivision(PMW_GetClub(i));
                    if (TempDiv < 4) {
                        if (PMW_GetGoals(i) > 0) {
                            for (j = 9; j >= 0; j--) {
                                flag = FALSE;
                                if (TheList[TempDiv][j] == -1) {
                                    flag = TRUE;
                                }
                                if (!flag) {
                                    if (PMW_GetGoals(TheList[TempDiv][j]) < PMW_GetGoals(i)) {
                                        flag = TRUE;
                                    }
                                }
                                if (flag) {
                                    if (j == 9) {
                                        TheList[TempDiv][j] = i;
                                    } else {
                                        Temp = TheList[TempDiv][j];
                                        TheList[TempDiv][j] = i;
                                        for (k = j + 1; k < 10; k++) {
                                            TheList[TempDiv][k] = Temp;
                                            if (k + 1 < 10) {
                                                Temp = TheList[TempDiv][k + 1];
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        if (PMW_GetPerformance(i) > 0) {
                            for (j = 9; j >= 0; j--) {
                                flag = FALSE;
                                if (TheList2[TempDiv][j] == -1) {
                                    flag = TRUE;
                                }
                                if (!flag) {
                                    if (PMW_GetPerformance(TheList2[TempDiv][j]) < PMW_GetPerformance(i)) {
                                        flag = TRUE;
                                    }
                                }
                                if (flag) {
                                    if (j == 9) {
                                        TheList2[TempDiv][j] = i;
                                    } else {
                                        Temp = TheList2[TempDiv][j];
                                        TheList2[TempDiv][j] = i;
                                        for (k = j + 1; k < 10; k++) {
                                            TheList2[TempDiv][k] = Temp;
                                            if (k + 1 < 10) {
                                                Temp = TheList2[TempDiv][k + 1];
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/*
================
GetNextToShow

The table that follows Current in WhatFadingList[], and behind the last the first again
================
*/
short GetNextToShow(short Current)
{
    short i;

    for (i = 0; i < 11; i++) {
        if (WhatFadingList[i] == Current) {
            if (WhatFadingList[i + 1] == -1 || i + 1 >= 11) {
                return WhatFadingList[0];
            }
            return WhatFadingList[i + 1];
        }
    }
    return 0;
}

/*
================
FillVarsForDiv

The table of a division, with matches played and points
================
*/
static void FillVarsForDiv(short Division)
{
    short TempShit;
    short i;
    short team;    // our name

    Var2[2] = PMW_GetLeagueName(Division);
    Var2[0] = 137;
    Var2[1] = 143;
    Var2[3] = -1;
    Var2[4] = -1;

    for (i = 0; i < 24; i++) {
        if (i < PMW_GetDivisionSize(Division)) {
            team = PMW_GetTeamFromLeaguePos(Division, i);
            sprintf(String3[i + 1], "%s", PMW_GetTeamNameStr(team));
            PCVar3[i + 1] = String3[i + 1];
            PMW_GetLeaguePointsPlayedPlaceInfo(team, &Var3[i], &Var4[i], &TempShit, 0);
            Var5[i] = -1;
            Var6[i] = -1;
            Var7[i] = -1;
        } else {
            PCVar3[i + 1] = GetTextAddr(-1);
            Var3[i] = -32768;
            Var4[i] = -32768;
            Var5[i] = -1;
            Var6[i] = -1;
            Var7[i] = -1;
        }
    }

    ShowPromotionLine = FALSE;
    ShowPlayOffLine = FALSE;
    ShowRelegationLine = FALSE;
}

/*
================
FillVarsForTopScorers

The ten players of a division with the most goals, and below them the ten who play best
================
*/
static void FillVarsForTopScorers(short Division)
{
    short i;
    short club;    // our name

    ShowPromotionLine = FALSE;
    ShowPlayOffLine = FALSE;
    ShowRelegationLine = FALSE;

    Var2[2] = PMW_GetLeagueName(Division);
    Var2[0] = -1;
    Var2[1] = -1;
    Var2[3] = 1210;
    Var2[4] = 67;

    for (i = 0; i < 12; i++) {
        if (i < 10) {
            if (TheList[Division][i] != -1) {
                if (PMW_GetClub(TheList[Division][i]) != TEAM_NONE) {
                    club = PMW_GetClub(TheList[Division][i]);
                    club = PMW_GetTeamNameNo(PMW_GetTeamNo(club));    // nothing reads the name
                } else {
                    club = -1;    // guess
                }
                sprintf(String3[i + 1], "%s", PMW_GetPlayerNameStr(TheList[Division][i]));
                PCVar3[i + 1] = String3[i + 1];
                Var3[i] = -32768;
                Var4[i] = PMW_GetGoals(TheList[Division][i]);
            } else {
                PCVar3[i + 1] = GetTextAddr(-1);
                Var3[i] = -32768;
                Var4[i] = -32768;
                Var5[i] = -1;
                Var6[i] = -1;
                Var7[i] = -1;
            }

            if (TheList2[Division][i] != -1) {
                sprintf(String3[i + 13], "%s", PMW_GetPlayerNameStr(TheList2[Division][i]));
                PCVar3[i + 13] = String3[i + 13];
                Var3[i + 12] = -32768;
                Var4[i + 12] = -32768;
                Var4[i + 12] = PMW_GetPerformance(TheList2[Division][i]);
            } else {
                PCVar3[i + 13] = GetTextAddr(-1);
                Var3[i + 12] = -32768;
                Var4[i + 12] = -32768;
                Var5[i + 12] = -1;
                Var6[i + 12] = -1;
                Var7[i + 12] = -1;
            }

            Var5[i] = -1;
            Var6[i] = -1;
            Var7[i] = -1;
        } else {
            PCVar3[i + 1] = GetTextAddr(-1);
            Var3[i] = -32768;
            Var4[i] = -32768;
            Var5[i] = -1;
            Var6[i] = -1;
            Var7[i] = -1;

            PCVar3[i + 13] = GetTextAddr(-1);
            Var3[i + 12] = -32768;
            Var4[i + 12] = -32768;
            Var5[i + 12] = -1;
            Var6[i + 12] = -1;
            Var7[i + 12] = -1;
        }
    }
}

/*
================
FillVarsForTopFixtures

The matches of a division in FixtureSlotList[]. Nothing calls it, and nothing fills that list.
================
*/
static void FillVarsForTopFixtures(short Division)
{
    short i;
    short home;    // our name
    short away;    // our name

    ShowPromotionLine = FALSE;
    ShowPlayOffLine = FALSE;
    ShowRelegationLine = FALSE;

    Var2[2] = PMW_GetLeagueName(Division);
    Var2[0] = -1;
    Var2[1] = -1;
    Var2[3] = 100;
    Var2[4] = -1;

    for (i = 0; i < 24; i++) {
        if (FixtureSlotList[Division][i] != -1 && i < 12) {
            home = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetHomeTeam(FixtureSlotList[Division][i])));
            away = PMW_GetTeamNameNo(PMW_GetTeamNo(PMW_GetAwayTeam(FixtureSlotList[Division][i])));
            Var5[i] = home;
            Var6[i] = away;
            Var7[i] = 2595;
            PCVar3[i + 1] = GetTextAddr(-1);
            Var3[i] = -32768;
            Var4[i] = -32768;
        } else {
            PCVar3[i + 1] = GetTextAddr(-1);
            Var3[i] = -32768;
            Var4[i] = -32768;
            Var5[i] = -1;
            Var6[i] = -1;
            Var7[i] = -1;
        }
    }
}

/*
================
Func_SelectDivision

Shows the teams of the division that is picked in the menu
================
*/
static short Func_SelectDivision(DROP_MENU_HEADER *DMHPtr)
{
    CurrentDivision = DMHPtr->ItemID;
    DivisionRedraw = TRUE;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

Moves the list of the teams up by one
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll--;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

Moves the list of the teams down by one
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll++;
    if (div_size < Scroll + 18) {
        Scroll = div_size - 18;
    }
    return MENU_REDRAW;
}

/*
================
Func_Squad

Shows the team that is picked in the list, with the circle button its squad
================
*/
static short Func_Squad(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();
    ViewSquad = TeamList[HS_Ptr->HS_TabRowNum + Scroll];
    if (MouseButtons & BUTTON_CROSS) {
        TeamRedraw = TRUE;
        return MENU_REDRAW;
    }
    if (MouseButtons & BUTTON_CIRCLE) {
        MenuOption = MENU_M_MN7;
        MenuCameFrom = MENU_A_MN1;
        return MENU_EXIT;
    }
    TeamRedraw = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_KickOff

On to the next day. Not when the player's own match is due, see Func_GoGame().
================
*/
static short Func_KickOff(HOTSPOT_ITEM *HS_Ptr)
{
    ClearNewsItems();
    if (!Flag.PlayGame) {
        MenuOption = 39;    // DoMainMenu() goes on with the day
        if (PMW_GetDayNo() == 364) {
            DecideWhatToPlay = 1;
        } else {
            DecideWhatToPlay = 0;
        }
        Flag.NewSeason = FALSE;
        Flag.RevertToHumanTeam = TRUE;
        Flag.DisplayBids = TRUE;
        Flag.DisplaySquadInfo = FALSE;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_MatchDay

On to the next day with a match
================
*/
static short Func_MatchDay(HOTSPOT_ITEM *HS_Ptr)
{
    ClearNewsItems();
    if (!Flag.PlayGame) {
        MenuOption = 39;    // DoMainMenu() goes on with the day
        DecideWhatToPlay = 1;
        Flag.NewSeason = FALSE;
        Flag.RevertToHumanTeam = TRUE;
        Flag.DisplayBids = TRUE;
        Flag.DisplaySquadInfo = FALSE;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_GoGame

On to the player's own match, when the team and the duties are complete. Otherwise it says what is missing and goes to the screen for it.
================
*/
static short Func_GoGame(HOTSPOT_ITEM *HS_Ptr)
{
    short human_team;
    short temp;

    human_team = PMW_FindHumanTeam();
    if (!Flag.PlayGame) {
        return MENU_REDRAW;
    }

    temp = PMW_CheckForFullSquad(human_team);
    if (temp == 0) {
        if (!SetTheDuties(human_team)) {
            DoMessageBox(GetTextAddr(WhichDutieIsEmpty + 979), 0);
            MenuOption = MENU_G_MN0;
            ViewSquad = human_team;
        } else {
            MenuOption = 39;    // DoMainMenu() goes on with the day
            DecideWhatToPlay = 2;
            Flag.NewSeason = FALSE;
            Flag.RevertToHumanTeam = TRUE;
        }
    } else if (temp == 2) {
        DoMessageBox(GetTextAddr(2629), 0);
        MenuOption = MENU_M_MN7;
        ViewSquad = PMW_FindHumanTeam();
    } else {
        DoMessageBox(GetTextAddr(585), 0);
        MenuOption = MENU_M_MN7;
        ViewSquad = PMW_FindHumanTeam();
    }
    Flag.DisplayBids = TRUE;
    Flag.DisplaySquadInfo = FALSE;
    ClearNewsItems();
    return MENU_EXIT;
}

/*
================
Func_SideBarTimer

Draws the tables on the right side, and brings up the next one after 500 calls
================
*/
static void Func_SideBarTimer(short Startx, short Starty, short Width, short Height, short FrameNum)
{
    static short GoingDown = TRUE;
    short i;

    Timer++;
    if (Timer > 500) {
        if (GoingDown == TRUE) {
            NeedToRedraw = TRUE;
            FadeLevel -= 100;
            if (FadeLevel <= 0) {
                GoingDown = FALSE;
                ShowNow = WantShow;
            }
        }

        if (FadeLevel < 100 && !GoingDown) {
            NeedToRedraw = TRUE;
            FadeLevel += 100;
            if (FadeLevel >= 100) {
                FadeLevel = 100;
                GoingDown = TRUE;
                Timer = 0;
            }
        } else {
            Timer = 0;
        }
    }

    if (NeedToRedraw == TRUE) {
        NeedToRedraw = FALSE;
        DoBGRestore(416, 62, 202, 392, ALIGN_TOPLEFT);

        switch (ShowNow) {
        case 0:
            WantShow = GetNextToShow(0);
            FillVarsForDiv(0);
            break;
        case 1:
            WantShow = GetNextToShow(1);
            FillVarsForDiv(1);
            break;
        case 2:
            WantShow = GetNextToShow(2);
            FillVarsForDiv(2);
            break;
        case 3:
            WantShow = GetNextToShow(3);
            FillVarsForDiv(3);
            break;
        case 4:
            WantShow = GetNextToShow(4);
            FillVarsForTopScorers(0);
            break;
        case 5:
            WantShow = GetNextToShow(5);
            FillVarsForTopScorers(1);
            break;
        case 6:
            WantShow = GetNextToShow(6);
            FillVarsForTopScorers(2);
            break;
        case 7:
            WantShow = GetNextToShow(7);
            FillVarsForTopScorers(3);
            break;
        case 8:
            WantShow = GetNextToShow(8);
            FillVarsForTopScorers(4);    // there are four divisions, so ShowNow is 7 at most
            break;
        default:
            WantShow = 1;
            FillVarsForDiv(3);
            break;
        }

        DoColour(1, FCOL_Yellow);
        DoFont(2);
        DoText(517, 62, Var2[2], ALIGN_TOP);
        DoText(517, 77, Var2[3], ALIGN_TOP);
        DoText(517, 257, Var2[4], ALIGN_TOP);
        DoColour(1, FCOL_White);
        DoText(572, 77, Var2[0], ALIGN_TOP);
        DoText(602, 77, Var2[1], ALIGN_TOP);

        for (i = 0; i < 24; i++) {
            DoColour(1, FCOL_White);
            DoTextAddr(424, i * 15 + 92, PCVar3[i + 1], ALIGN_TOPLEFT);
            DoColour(1, FCOL_Yellow);
            if (Var3[i] != -32768) {
                DoNumber(572, i * 15 + 92, Var3[i], ALIGN_TOP);
            }
            if (Var4[i] != -32768) {
                DoNumber(602, i * 15 + 92, Var4[i], ALIGN_TOP);
            }
            DoColour(1, FCOL_White);
            DoText(497, i * 15 + 92, Var5[i], ALIGN_TOPRIGHT);
            DoText(517, i * 15 + 92, Var7[i], ALIGN_TOP);
            DoText(537, i * 15 + 92, Var6[i], ALIGN_TOPLEFT);
        }
    }
}

/*
================
Func_DEBUG

Goes to a screen for the developers. The button is in the corner on the upper left, and nothing shows it.
================
*/
static short Func_DEBUG(HOTSPOT_ITEM *HS_Ptr)
{
    DebugScreenAccessMode = TRUE;
    MenuCameFrom = MenuOption;
    MenuOption = MENU_DEBUGMENU5;
    return MENU_EXIT;
}

static SPECIAL_ANIMATION SideBarTimer = { 0, 1, Func_SideBarTimer };

/*
================
Func_InitDoneOptions

Lets the player choose in the menu either the next day and the next match, or his own match when it is due
================
*/
static short Func_InitDoneOptions(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;

    if (Flag.PlayGame == TRUE) {
        MenuPtr[1].Status = DDMI_INACTIVE;
        MenuPtr[2].Status = DDMI_INACTIVE;
        MenuPtr[3].Status = DDMI_ACTIVE;
    } else {
        MenuPtr[1].Status = DDMI_ACTIVE;
        MenuPtr[2].Status = DDMI_ACTIVE;
        MenuPtr[3].Status = DDMI_INACTIVE;
    }
    return MENU_DDM_STAY;
}

/*
================
FillDivisionPopUps

Makes the menu with the names of the divisions
================
*/
static void FillDivisionPopUps(short Nation)
{
    DROP_MENU_ITEM headerline = { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, NULL };
    DROP_MENU_ITEM DivLine = { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) Var10, Func_SelectDivision, NULL };
    DROP_MENU_ITEM endline = { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL };
    short num_divs;
    short i;

    num_divs = GetNumberOfDivs();
    PopUpDivisionList[0] = headerline;
    for (i = 0; i < num_divs; i++) {
        Var10[i] = PMW_GetLeagueName(i);
        PopUpDivisionList[i + 1] = DivLine;
        PopUpDivisionList[i + 1].TextString = (char *) &Var10[i];
    }
    PopUpDivisionList[i + 1] = endline;
}

/*
================
Func_ToggleBids

Changes between the bids of the club and the bids for its players
================
*/
static short Func_ToggleBids(HOTSPOT_ITEM *HS_Ptr)
{
    Flag.DisplayBids = !Flag.DisplayBids;
    TeamRedraw = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_Fixtures

Goes to the fixtures
================
*/
static short Func_Fixtures(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN10;
    MenuCameFrom = MENU_M_MN10;
    return MENU_EXIT;
}

/*
================
Func_MatchStats

Goes to the numbers of the last match, if the team has played
================
*/
static short Func_MatchStats(HOTSPOT_ITEM *HS_Ptr)
{
    if (games_played > 0) {
        MenuOption = MENU_M_MN17;
        MenuCameFrom = MENU_M_MN17;
        return MENU_EXIT;
    }
    return MENU_NOEXIT;
}

static DROP_MENU_ITEM GameListBar[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitDoneOptions },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var2[5], Func_KickOff, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var2[6], Func_MatchDay, NULL },
    { DDMI_ITEM_LPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &Var2[7], Func_GoGame, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

static MENU_ITEM TeamListTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var8, NULL },
    { M_TEAMPANEL_SPTR, { { 0, 0, 0, 2 } }, Var1, NULL },
    { M_SPECIAL, { { 0, 0, 170, 22 } }, DrawTeamPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 170, 22 } }, (void *) -1, Func_Squad },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 400, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

/*
================
SetTableRowForBids

Gives the table of the bids its number of rows
================
*/
static void SetTableRowForBids(short x, short y, short w, short h, short tabrow)
{
    if (Flag.DisplayBids == TRUE) {
        SetMenuTableRows(RowBidsMade);
    } else {
        SetMenuTableRows(RowBidsAgreed);
    }
}

static MENU_ITEM BidsMadeTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 218, 20 } }, TableShadedBarSpecial, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var13, NULL },
    { M_SPECIAL, { { 0, 0, 150, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 150, 20 } }, (void *) -1, Func_ViewBidsMadePlayer },
    { M_SPECIAL, { { 150, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 213, 2, ALIGN_TOPRIGHT, 8 } }, LVar1, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM BidsAgreedTable[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 218, 20 } }, TableShadedBarSpecial, NULL },
    { M_PANELTYPE_SPTR, { { 0, 0, 0, 2 } }, Var14, NULL },
    { M_SPECIAL, { { 0, 0, 150, 20 } }, DrawPlayerPanel_Special, NULL },
    { M_HOTSPOT, { { 0, 0, 150, 20 } }, (void *) -1, Func_ViewSalesAgreedPlayer },
    { M_SPECIAL, { { 150, 2, 0, 0 } }, DrawLCR_Special, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x2, NULL },
    { M_NUMBER_LPTR, { { 213, 2, ALIGN_TOPRIGHT, 8 } }, LVar2, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_J_MN24[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_J_MN24, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 192, 60, 220, 215 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 192, 281, 220, 175 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_SPECIAL, { { 414, 60, 206, 396 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 0, 1, 0 } }, Auto_SetUp_Menu, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_SPTR, { { 80, 21, ALIGN_LEFT, 0 } }, &Var2[9], NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 700, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 20, 60, 18, 22 } }, TeamListTable, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 302, 62, ALIGN_TOP, 0 } }, Var15, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 197, 80, ALIGN_TOPLEFT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 197, 98, ALIGN_TOPLEFT, 0 } }, &PCVar1[1], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 116, ALIGN_TOPLEFT, 0 } }, &PCVar1[2], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 134, ALIGN_TOPLEFT, 0 } }, &PCVar1[3], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 152, ALIGN_TOPLEFT, 0 } }, &PCVar1[4], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 170, ALIGN_TOPLEFT, 0 } }, &PCVar1[5], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 188, ALIGN_TOPLEFT, 0 } }, &PCVar1[6], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 80, ALIGN_TOPRIGHT, 0 } }, &PCVar1[7], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 98, ALIGN_TOPRIGHT, 0 } }, &PCVar1[8], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 116, ALIGN_TOPRIGHT, 0 } }, &PCVar1[9], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 134, ALIGN_TOPRIGHT, 0 } }, &PCVar1[10], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 152, ALIGN_TOPRIGHT, 0 } }, &PCVar1[11], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 170, ALIGN_TOPRIGHT, 0 } }, &PCVar1[12], NULL },
    { M_TEXT_PTR_CPTR, { { 407, 188, ALIGN_TOPRIGHT, 0 } }, &PCVar1[13], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_SPTR, { { 302, 206, ALIGN_TOP, 0 } }, &Var15[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 197, 224, ALIGN_TOPLEFT, 0 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 197, 242, ALIGN_TOPLEFT, 0 } }, &PCVar2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 197, 260, ALIGN_TOPLEFT, 0 } }, &PCVar2[2], NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &SideBarTimer, NULL },
    { EXMTP_BUTTON_LPTR, { { 65, 457, 101, 20 } }, &Var2[8], Func_NoExit },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, PopUpDivisionList, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var12, NULL },
    { EXMTP_BUTTON_IMM, { { 166, 457, 101, 20 } }, (void *) 573, Func_MatchStats },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 368, 457, 101, 20 } }, (void *) 100, Func_Fixtures },
    { EXMTP_BUTTON_LPTR, { { 267, 457, 101, 20 } }, &Var12[1], Func_ToggleBids },
    { EXMTP_BUTTON_IMM, { { 469, 457, 101, 20 } }, (void *) 75, Func_KickOff },
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, GameListBar, NULL },
    { M_HOTSPOT, { { 38, 452, 20, 12 } }, (void *) -1, Func_ScrollUp },
    { M_HOTSPOT, { { 38, 468, 20, 12 } }, (void *) -1, Func_ScrollDown },
    { M_ICON_IMM, { { 30, 446, ALIGN_TOPLEFT, 0 } }, (void *) I_SCROLL, NULL },
    { M_HOTSPOT, { { 0, 0, 20, 20 } }, (void *) -1, Func_DEBUG },
    { M_END, { { 400, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
