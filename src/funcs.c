// funcs.c -- what the menus ask and change in the data of the manager game (PMW_...). Wages, transfers, coaches and money belong to club football: in
// this game they are always 0

#include "common.h"

extern short Division;
extern short DayNo;
static char *PMW_GetOhweeshandsNumberStringWithCommasInternal(long paddock, char *its_in_no_no_it_isnt);
static void PMW_TheTeamsGoalKeeper(int TempPlayer, int TempValue);
static void PMW_TheTeamsDefenders(int TempPlayer, int TempValue);
static void PMW_TheTeamsMidfield(int TempPlayer, int TempValue);
static void PMW_TheTeamsAttack(int TempPlayer, int TempValue);
static void ClearTeam(void);
short GoneToPlayerInfoFromSellingScreen = 0;

// numbers of texts, one for each nation from NATION_ENGLAND: of its first competition, its first league and the shorter names of that
short CompetitionTableText[9] = { 104, 1000, 1730, 1756, 1782, 1919, 1945, 1971, 1350 };
short LeagueNameText[9] = { 145, 145, 1738, 1764, 1790, 1927, 1953, 1979, 1358 };
short ShortendLeagueNameText[9] = { 175, 175, 1744, 1770, 1907, 1933, 1959, 1985, 1360 };
short ShortLeagueNameText[9] = { 189, 189, 1750, 1776, 1913, 1939, 1965, 1991, 1367 };
short GroupTextList[8] = { 1550, 1551, 1552, 1553, 1691, 1692, 1693, 1694 };

short GoneFromAppointments;
short SvenScore;
short Squad[32];                    // the players that the last PMW_GetSquad() has found, -1 behind them
short SquadCount;
short BidPlayerList[1][4];
short NegotiateHumanContract[1][4];
short NegotiateHumanSales[1][128];
short NegotiateHumanSalesTeam[1][128];
short MoneyArray1[8];
short MoneyArray2[8];
uint8 WentToGame;
short PredictType;
uint8 LastMatchToday;
uint8 Predict_HourGlassOn;
int8 PlayedAnyGames;
char TeamNameBuffer[2][41];
char PlayerNameBuffer[2][16][21];
char CompNameBuffer[2][30];
short MatchDayBackground;
short QualifiedForEuros[10];
short TeamOfTheWeek[11][2];         // player and performance, the goalkeeper first
short SortedSquad[32];
int8 DisableClubStats;
int8 NewJobFlag;
short ProcessingTeamNameYPos;       // where ProcessingTeamName() writes
short TrainingTeamA[16];            // players: eleven and five substitutes
short TrainingTeamB[16];
static PlayerTacticsT *TacticCreation;
static PlayerTacticsT *Tactics;
static short IStoleLardLadsDoughnut;    // the step of the cross that turns into a tick, 0 to 19

/*
================
SetNation

Chooses the national team that the player manages
================
*/
void SetNation(short Nation)
{
    Base = Nation;
}

/*
================
PMW_GetDate
================
*/
short PMW_GetDate(void)
{
    return Date;
}

/*
================
PMW_GetDay
================
*/
short PMW_GetDay(void)
{
    return Day;
}

/*
================
PMW_GetMonth

The month, 0 for January
================
*/
short PMW_GetMonth(void)
{
    return Month;
}

/*
================
PMW_GetYear
================
*/
short PMW_GetYear(void)
{
    return Year;
}

/*
================
PMW_GetFullDate

Today's date as a text, such as "Monday 1 July 2002" in the chosen language
================
*/
char *PMW_GetFullDate(void)
{
    static char text[50];

    text[0] = '\0';
    sprintf(text, "%s %d %s %d", GetTextAddr(Day + 2), Date, GetTextAddr(Month + 9), Year);
    return text;
}

/*
================
DoDay

Does nothing
================
*/
void DoDay(void)
{
}

/*
================
PMW_HaveIBidPlayer

Always 0
================
*/
short PMW_HaveIBidPlayer(short ManagerNo, short PlayerNo)
{
    return 0;
}

/*
================
PMW_Roll_Bids

Always 0
================
*/
short PMW_Roll_Bids(short ManagerNo, short PlayerNo)
{
    return 0;
}

/*
================
InitManagerGame

Starts a new career
================
*/
void InitManagerGame(void)
{
    StartFixtures();
}

/*
================
ClearManager

Does nothing
================
*/
void ClearManager(short manager)
{
}

/*
================
PMW_GetSquad

Fills Squad[] with the players of a team and SquadCount with their number. The entries behind the last player are -1.
================
*/
void PMW_GetSquad(short team)
{
    short i;

    GetSquad(team);

    for (i = 0; i < 32; i++) {
        if (Squad[i] == -1) {
            break;
        }
    }
    SquadCount = i;

    for (; i < 32; i++) {
        Squad[i] = -1;
    }
}

/*
================
PMW_FindManager
================
*/
short PMW_FindManager(short team)
{
    return FindManager(team);
}

/*
================
PMW_GetPlayerNameStr

The player's surname, with his initial in front of it when the surname has no more than 12 letters. The next call overwrites the text.
================
*/
char *PMW_GetPlayerNameStr(short PlrNo)
{
    static char TempName[22];
    char *SloppySlapperHiddenUnderTheFloorboardsInTheDiningRoom;

    SloppySlapperHiddenUnderTheFloorboardsInTheDiningRoom = PMW_GetPlayerSurnameStr(PlrNo);

    if (PMW_GetInitial(PlrNo) && strlen(SloppySlapperHiddenUnderTheFloorboardsInTheDiningRoom) < 13) {
        sprintf(TempName, "%c.%s", InitialLookUp[PMW_GetInitial(PlrNo)], SloppySlapperHiddenUnderTheFloorboardsInTheDiningRoom);
    } else {
        strcpy(TempName, SloppySlapperHiddenUnderTheFloorboardsInTheDiningRoom);
    }
    return TempName;
}

/*
================
PMW_GetInitial
================
*/
short PMW_GetInitial(short player)
{
    return GetInitial(player);
}

/*
================
PMW_SetInitial
================
*/
void PMW_SetInitial(short player, short val)
{
    SetInitial(player, val);
}

/*
================
PMW_FindTeamNo

Returns the number that it gets
================
*/
short PMW_FindTeamNo(short team)
{
    return team;
}

/*
================
PMW_GetTeamNo

Returns the number that it gets
================
*/
short PMW_GetTeamNo(short team)
{
    return team;
}

/*
================
PMW_GetPlayerSurnameStr

The player's surname. The French, German and Dutch versions change it: its first two vowels become others, and a name with fewer than two of
them gets an "i" at its end. The next call overwrites the text.
================
*/
char *PMW_GetPlayerSurnameStr(short PlrNo)
{
    static char TempName[31];
    char *ptr;

    ptr = PlayerPermanent[PlrNo].Surname;

    if ((Main_Lang == NATION_FRANCE || Main_Lang == NATION_GERMANY || Main_Lang == NATION_NETHERLANDS) && ptr != PlayerManagerName) {
        short i;
        int8 End;

        sprintf(TempName, "%s", ptr);
        i = 0;
        End = 0;
        while (End < 2 && i < 30 && TempName[i] != '\0') {
            switch (TempName[i]) {
            case 'A':
                TempName[i] = 'E';
                End++;
                break;
            case 'a':
                TempName[i] = 'e';
                End++;
                break;
            case 'E':
                TempName[i] = 'I';
                End++;
                break;
            case 'e':
                TempName[i] = 'i';
                End++;
                break;
            case 'I':
                TempName[i] = 'O';
                End++;
                break;
            case 'i':
                TempName[i] = 'o';
                End++;
                break;
            case 'O':
                TempName[i] = 'U';
                End++;
                break;
            case 'o':
                TempName[i] = 'u';
                End++;
                break;
            case 'U':
                TempName[i] = 'A';
                End++;
                break;
            case 'u':
                TempName[i] = 'a';
                End++;
                break;
            }
            i++;
        }

        if (End < 2) {
            if (i >= 29) {
                TempName[29] = 'i';
            } else {
                strcat(TempName, "i");
            }
        }
        return TempName;
    }

    sprintf(TempName, "%s", PlayerPermanent[PlrNo].Surname);
    return TempName;
}

/*
================
PMW_GetTeamNameStr

The next call overwrites the text
================
*/
char *PMW_GetTeamNameStr(short TeamNo)
{
    static char TempName[40];

    sprintf(TempName, "%s", TeamNameLookUp[TeamNo]);
    return TempName;
}

/*
================
PMW_GetNationalityStr

The name of a nation
================
*/
char *PMW_GetNationalityStr(short nat)
{
    return GetTextAddr(nat + 2310);
}

/*
================
PMW_GetNationalityNo

The number of the text with a nation's name, or -1 for a negative nation
================
*/
short PMW_GetNationalityNo(short nat)
{
    if (nat < 0) {
        return -1;
    }
    return nat + 21000;
}

/*
================
PMW_GetPlayerNameNo

The number of the text with a player's name, or -1 for a negative player
================
*/
short PMW_GetPlayerNameNo(short PlrNo)
{
    if (PlrNo < 0) {
        return -1;
    }
    return PlrNo + 3000;
}

/*
================
PMW_GetTeamNameNo

The number of the text with a team's name, or -1 for a negative team
================
*/
short PMW_GetTeamNameNo(short TeamNo)
{
    if (TeamNo < 0) {
        return -1;
    }
    return TeamNo + 13000;
}

/*
================
PMW_GetShirtNo
================
*/
short PMW_GetShirtNo(short player)
{
    return GetShirt(player);
}

/*
================
PMW_SetShirtNo
================
*/
void PMW_SetShirtNo(short player, short shirt)
{
    SetShirt(player, shirt);
}

/*
================
PMW_GetClub
================
*/
short PMW_GetClub(short player)
{
    return GetClub(player);
}

/*
================
PMW_GetNumberOfDivisions

Always 1
================
*/
short PMW_GetNumberOfDivisions(void)
{
    return 1;
}

/*
================
PMW_GetDivisionSize

Always 1
================
*/
short PMW_GetDivisionSize(short Div)
{
    return 1;
}

/*
================
PMW_GetDivision
================
*/
short PMW_GetDivision(short Team)
{
    return GetDivision(Team);
}

/*
================
PMW_GetWorldCupGroup

The World Cup group of a team, 0 to 7, or -1 if it isn't in the finals
================
*/
short PMW_GetWorldCupGroup(short Team)
{
    short i, j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (WorldCupGroup[i][j] == Team) {
                return i;
            }
        }
    }
    return -1;
}

/*
================
PMW_GetNation

Always 0, like GetNation()
================
*/
short PMW_GetNation(short Team)
{
    return GetNation(Team);
}

/*
================
PMW_UpdateForeignStats

Does nothing
================
*/
void PMW_UpdateForeignStats(short Player)
{
}

/*
================
PMW_GetIntDuty

Always 0, like GetIntDuty()
================
*/
short PMW_GetIntDuty(short player)
{
    return GetIntDuty(player);
}

/*
================
PMW_GetInjuryFlag
================
*/
short PMW_GetInjuryFlag(short player)
{
    return GetInjuryFlag(player);
}

/*
================
PMW_GetPosition
================
*/
short PMW_GetPosition(short player)
{
    return GetPosition(player);
}

/*
================
PMW_GetPositionType

The kind of player: PTYPE_KPR to PTYPE_FWD, or POSITION_MANAGER for a manager
================
*/
short PMW_GetPositionType(short player)
{
    short type;

    type = GetRealPosition(player);
    if (type == POSITION_KEEPER) {
        return PTYPE_KPR;
    } else if (type < 5) {
        return PTYPE_DEF;
    } else if (type < 10) {
        return PTYPE_MID;
    } else if (type < 13) {
        return PTYPE_FWD;
    } else if (type == POSITION_MANAGER) {
        return POSITION_MANAGER;
    }

    ExitPrintf("in funcs.c PMW_GetPositionType Error %d", type);
    return -1;
}

/*
================
PMW_GetRight
================
*/
short PMW_GetRight(short player)
{
    return GetRight(player);
}

/*
================
PMW_GetCentre
================
*/
short PMW_GetCentre(short player)
{
    return GetCentre(player);
}

/*
================
PMW_GetLeft
================
*/
short PMW_GetLeft(short player)
{
    return GetLeft(player);
}

/*
================
PMW_InjuryType
================
*/
short PMW_InjuryType(short patient)
{
    return GetInjuryType(patient);
}

/*
================
PMW_GetInjuryTime
================
*/
short PMW_GetInjuryTime(short patient)
{
    return GetInjuryTime(patient);
}

/*
================
PMW_SetTxList

Stores nothing, like SetTxList()
================
*/
void PMW_SetTxList(short player, short flag)
{
    SetTxList(player, flag);
}

/*
================
PMW_SetLoanList

Does nothing, like SetLoanList()
================
*/
void PMW_SetLoanList(short player, short flag)
{
    SetLoanList(player, flag);
}

/*
================
PMW_GetTxList

Always 0, like GetTxList()
================
*/
short PMW_GetTxList(short player)
{
    return GetTxList(player);
}

/*
================
PMW_GetTxReq

Always 0, like GetTxReq()
================
*/
short PMW_GetTxReq(short player)
{
    return GetTxReq(player);
}

/*
================
PMW_GetLoanList

Always 0, like GetLoanList()
================
*/
short PMW_GetLoanList(short player)
{
    return GetLoanList(player);
}

/*
================
PMW_GetOnLoan

Always 0, like GetOnLoan()
================
*/
short PMW_GetOnLoan(short player)
{
    return GetOnLoan(player);
}

/*
================
PMW_CheckForFixture

Has no statements in this game, so what it returns is left to chance
================
*/
short PMW_CheckForFixture(short Team, short TempDate)
{
}

/*
================
PMW_GetFixtureDate
================
*/
short PMW_GetFixtureDate(short slot)
{
    return GetFixtureDate(slot);
}

/*
================
PMW_GetCompetition
================
*/
short PMW_GetCompetition(short slot)
{
    return GetCompetition(slot);
}

/*
================
PMW_GetHomeTeam
================
*/
short PMW_GetHomeTeam(short slot)
{
    return GetHomeTeam(slot);
}

/*
================
PMW_GetAwayTeam
================
*/
short PMW_GetAwayTeam(short slot)
{
    return GetAwayTeam(slot);
}

/*
================
PMW_GetHomeScore
================
*/
short PMW_GetHomeScore(short slot)
{
    return GetHomeScore(slot);
}

/*
================
PMW_GetAwayScore
================
*/
short PMW_GetAwayScore(short slot)
{
    return GetAwayScore(slot);
}

/*
================
PMW_GetVenue
================
*/
short PMW_GetVenue(short slot)
{
    return GetVenue(slot);
}

/*
================
PMW_GetAbilityStat

What a player can do, STAT_KEEPING to STAT_DEADBALL, but never less than 10
================
*/
short PMW_GetAbilityStat(short Player, short StatType)
{
    short val;    // our name

    val = GetAbilityStat(Player, StatType);
    if (val < 10) {
        val = 10;
    }
    return val;
}

/*
================
PMW_GetPhysicalStat

STAT_PACE to STAT_COMPOSURE, but never less than 10
================
*/
short PMW_GetPhysicalStat(short Player, short StatType)
{
    short val;    // our name

    val = GetPhysicalStat(Player, StatType);
    if (val < 10) {
        val = 10;
    }
    return val;
}

/*
================
PMW_GetPersonalityStat

STAT_AGGRESSION to STAT_OUTLOOK. Aggression, intelligence and leadership are halved.
================
*/
short PMW_GetPersonalityStat(short Player, short StatType)
{
    short val;

    val = GetPersonalityStat(Player, StatType);
    if (StatType == STAT_AGGRESSION) {
        val /= 2;
    } else if (StatType == STAT_INTELLIGENCE) {
        val /= 2;
    } else if (StatType == STAT_LEADERSHIP) {
        val /= 2;
    }
    return val;
}

/*
================
PMW_GetWage

Always 0, like GetWage()
================
*/
long PMW_GetWage(short player)
{
    return GetWage(player) * 25;
}

/*
================
PMW_FindRealValuation

Always 0
================
*/
long PMW_FindRealValuation(short player)
{
    return 0;
}

/*
================
PMW_NegotiateHumanBidPrice

Always 0: *BidResult stays as it is
================
*/
long PMW_NegotiateHumanBidPrice(short ViewPlayer, long TeamBid, long LastTeamBid, long LastBoardBid, short BidAmount, short ClubBidding,
        short *BidResult, short Clause)
{
    return 0;
}

/*
================
PMW_NegotiateHumanSalePrice

Always 0: *BidResult stays as it is
================
*/
long PMW_NegotiateHumanSalePrice(short ViewPlayer, long TeamBid, short BidAmount, short ClubBidding, short *BidResult, short PriceDrop, short Clause)
{
    return 0;
}

/*
================
PMW_FindBoardValuation

Always 0
================
*/
long PMW_FindBoardValuation(short player)
{
    return 0;
}

/*
================
PMW_GetAge

A player's age in years
================
*/
short PMW_GetAge(short player)
{
    return GetAge(player) + 16;
}

/*
================
PMW_GetApps

The matches that a player has played this season. For the players of other nations it is 0: nothing sets TempApps.
================
*/
short PMW_GetApps(short player)
{
    if (PMW_GetNation(GetClub(player)) != Base) {
        PMW_UpdateForeignStats(player);
        return TempApps;
    } else {
        return GetApps(player);
    }
}

/*
================
PMW_GetContract

Always 24, like GetContract()
================
*/
short PMW_GetContract(short player)
{
    return GetContract(player);
}

/*
================
PMW_GetGoals

The goals of a player this season. For the players of other nations it is 0: nothing sets TempGoals.
================
*/
short PMW_GetGoals(short player)
{
    if (PMW_GetNation(GetClub(player)) != Base) {
        PMW_UpdateForeignStats(player);
        return TempGoals;
    } else {
        return GetGoals(player);
    }
}

/*
================
PMW_GetPerformance

How well a player has played. For the players of other nations it is 0, as in PMW_GetGoals().
================
*/
short PMW_GetPerformance(short player)
{
    if (PMW_GetNation(GetClub(player)) != Base) {
        PMW_UpdateForeignStats(player);
        return TempGoals;    // BUG: not TempPerformance
    } else {
        return GetPerformance(player);
    }
}

/*
================
PMW_GetIntCaps

Always 0, like GetIntCaps()
================
*/
short PMW_GetIntCaps(short player)
{
    return GetIntCaps(player);
}

/*
================
PMW_GetIntGoals

Always 0, like GetIntGoals()
================
*/
short PMW_GetIntGoals(short player)
{
    return GetIntGoals(player);
}

/*
================
PMW_GetNationality
================
*/
short PMW_GetNationality(short player)
{
    return GetNationality(player);
}

/*
================
PMW_PickSide

Picks a team's players by the tactic of its manager, with subs substitutes
================
*/
void PMW_PickSide(short team, short subs)
{
    ManagerNo = FindManager(team);
    GetSquad(team);
    PickSide(team, subs, 0, 0);
}

/*
================
PMW_SetClubControl

Does nothing, like SetClubControl()
================
*/
void PMW_SetClubControl(short team, short managerno)
{
    SetClubControl(team, managerno);
}

/*
================
PMW_SetContractClause

Does nothing, like SetContractClause()
================
*/
void PMW_SetContractClause(short team, short value)
{
    SetContractClause(team, value);
}

/*
================
PMW_SetTrainingClause

Does nothing, like SetTrainingClause()
================
*/
void PMW_SetTrainingClause(short team, short value)
{
    SetTrainingClause(team, value);
}

/*
================
PMW_SetFinancialClause

Does nothing, like SetFinancialClause()
================
*/
void PMW_SetFinancialClause(short team, short value)
{
    SetFinancialClause(team, value);
}

/*
================
PMW_SetHiringClause

Does nothing, like SetHiringClause()
================
*/
void PMW_SetHiringClause(short team, short value)
{
    SetHiringClause(team, value);
}

/*
================
PMW_SetStadiumClause

Does nothing, like SetStadiumClause()
================
*/
void PMW_SetStadiumClause(short team, short value)
{
    SetStadiumClause(team, value);
}

/*
================
PMW_SetPManagerClause

Does nothing, like SetPManagerClause()
================
*/
void PMW_SetPManagerClause(short team, short value)
{
    SetPManagerClause(team, value);
}

/*
================
PMW_GetClubControl
================
*/
short PMW_GetClubControl(short team)
{
    return GetClubControl(team);
}

/*
================
PMW_GetContractClause

Always 0, like GetContractClause()
================
*/
short PMW_GetContractClause(short team)
{
    return GetContractClause(team);
}

/*
================
PMW_GetTrainingClause

Always 0, like GetTrainingClause()
================
*/
short PMW_GetTrainingClause(short team)
{
    return GetTrainingClause(team);
}

/*
================
PMW_GetFinancialClause

Always 0, like GetFinancialClause()
================
*/
short PMW_GetFinancialClause(short team)
{
    return GetFinancialClause(team);
}

/*
================
PMW_GetHiringClause

Always 0, like GetHiringClause()
================
*/
short PMW_GetHiringClause(short team)
{
    return GetHiringClause(team);
}

/*
================
PMW_GetStadiumClause

Always 0, like GetStadiumClause()
================
*/
short PMW_GetStadiumClause(short team)
{
    return GetStadiumClause(team);
}

/*
================
PMW_GetPManagerClause

Always 0, like GetPManagerClause()
================
*/
short PMW_GetPManagerClause(short team)
{
    return GetPManagerClause(team);
}

/*
================
PMW_FindHumanTeam

The national team that the player manages. Teams of that kind have the numbers of their nations.
================
*/
short PMW_FindHumanTeam(void)
{
    return Base;
}

/*
================
PMW_GetFitness

A player's fitness in percent
================
*/
short PMW_GetFitness(short Player)
{
    return GetFitness(Player) * 100 / 60;
}

/*
================
PMW_GetFatigue

How tired a player is, in percent
================
*/
short PMW_GetFatigue(short Player)
{
    return GetFatigue(Player) * 100 / 15;
}

/*
================
PMW_GetTeamWork

Always 0, like GetTeamWork()
================
*/
short PMW_GetTeamWork(short Club)
{
    return GetTeamWork(Club);
}

/*
================
PMW_GetCornerSkills

Always 0, like GetCornerSkills()
================
*/
short PMW_GetCornerSkills(short Club)
{
    return GetCornerSkills(Club);
}

/*
================
PMW_GetPenaltySkills

Always 0, like GetPenaltySkills()
================
*/
short PMW_GetPenaltySkills(short Club)
{
    return GetPenaltySkills(Club);
}

/*
================
PMW_GetFreeKickSkills

Always 0, like GetFreeKickSkills()
================
*/
short PMW_GetFreeKickSkills(short Club)
{
    return GetFreeKickSkills(Club);
}

/*
================
PMW_GetDayNo
================
*/
short PMW_GetDayNo(void)
{
    return DayNo;
}

/*
================
PMW_GetDisPoints

Three times what GetDisPoints() gives
================
*/
short PMW_GetDisPoints(short player)
{
    return GetDisPoints(player) * 3;
}

/*
================
DaysThisYear

366 or 365. The year may count from 0 or from any leap year.
================
*/
short DaysThisYear(short TempYear)
{
    if (TempYear % 4 == 0) {
        return 366;
    }
    return 365;
}

/*
================
GetCompetitionNameRound

The number of the text with a competition's name, or 0 if it has none. The other two results stay as they are.
================
*/
short GetCompetitionNameRound(short TempCompetition, short *TempRound, short *TempReplay)
{
    if (TempCompetition == FIXTURE_FRIENDLY) {
        return 169;
    } else if (TempCompetition == FIXTURE_QUALIFIER) {
        return 811;
    } else if (TempCompetition == FIXTURE_WORLDCUP_GROUP || TempCompetition == FIXTURE_WORLDCUP_ROUND2 ||
            TempCompetition == FIXTURE_WORLDCUP_QUARTER || TempCompetition == FIXTURE_WORLDCUP_SEMI || TempCompetition == FIXTURE_WORLDCUP_FINAL) {
        return 812;
    } else if (TempCompetition == FIXTURE_PLAYOFF_LEG1) {
        return 112;
    } else if (TempCompetition == FIXTURE_PLAYOFF_LEG2) {
        return 113;
    }
    return 0;
}

/*
================
PMW_GetTeamFromLeaguePos

The team at a place of a group's table: of the qualification until it is over, then of the World Cup
================
*/
short PMW_GetTeamFromLeaguePos(short TempDiv, short TempPos)
{
    short TodayYear, TodayFixMonth, TodayFixDay, TodayWkDay;

    JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetDayNo(), &TodayWkDay, &TodayFixDay, &TodayFixMonth, &TodayYear);
    if ((TodayFixDay > 1 && TodayFixMonth > 10 && TodayYear > 2000) || TodayYear > 2001) {
        GetGroupTable(TempDiv, FIXTURE_WORLDCUP_GROUP);
        return WorldCupGroup[TempDiv][TempPos];
    } else {
        GetGroupTable(TempDiv, FIXTURE_QUALIFIER);
        return GroupMembers[TempDiv][TempPos];
    }
}

/*
================
PMW_GetHomeLeagueInfo

The results of the team at a place of a group's table, home and away together
================
*/
void PMW_GetHomeLeagueInfo(short TempPlace, short *TempWon, short *TempDraw, short *TempLost, short *GF, short *GA, short TempDiv)
{
    short TodayYear, TodayFixMonth, TodayFixDay, TodayWkDay;

    JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetDayNo(), &TodayWkDay, &TodayFixDay, &TodayFixMonth, &TodayYear);
    if ((TodayFixDay > 1 && TodayFixMonth > 10 && TodayYear > 2000) || TodayYear > 2001) {
        GetGroupTable(TempDiv, FIXTURE_WORLDCUP_GROUP);
    } else {
        GetGroupTable(TempDiv, FIXTURE_QUALIFIER);
    }

    *TempWon = GroupInfo[TempPlace].Won;
    *TempDraw = GroupInfo[TempPlace].Drawn;
    *TempLost = GroupInfo[TempPlace].Lost;
    *GF = GroupInfo[TempPlace].For;
    *GA = GroupInfo[TempPlace].Against;
}

/*
================
PMW_GetAwayLeagueInfo

Always 0: PMW_GetHomeLeagueInfo() gives all results
================
*/
void PMW_GetAwayLeagueInfo(short TempPlace, short *TempWon, short *TempDraw, short *TempLost, short *GF, short *GA)
{
    *TempWon = 0;
    *TempDraw = 0;
    *TempLost = 0;
    *GF = 0;
    *GA = 0;
}

/*
================
PMW_GetLeaguePointsPlayedPlaceInfo

The matches and points of the team at a place of a group's table
================
*/
void PMW_GetLeaguePointsPlayedPlaceInfo(short TempPlace, short *TempPld, short *TempPoints, short *TempPos, short TempDiv)
{
    short TodayYear, TodayFixMonth, TodayFixDay, TodayWkDay;

    JustGetTheFuckingDate(PMW_GetSeasonNo(), PMW_GetDayNo(), &TodayWkDay, &TodayFixDay, &TodayFixMonth, &TodayYear);
    if ((TodayFixDay > 1 && TodayFixMonth > 10 && TodayYear > 2000) || TodayYear > 2001) {
        GetGroupTable(TempDiv, FIXTURE_WORLDCUP_GROUP);
    } else {
        GetGroupTable(TempDiv, FIXTURE_QUALIFIER);
    }

    *TempPld = GroupInfo[TempPlace].Played;
    *TempPoints = GroupInfo[TempPlace].Points;
    *TempPos = TempPlace;
}

/*
================
PMW_GetLeagueName

The number of the text with the name of a division, or -1 if the nation has fewer divisions
================
*/
short PMW_GetLeagueName(short TempLeague)
{
    if (TempLeague >= GetNumberOfDivs()) {
        return -1;
    } else {
        return LeagueNameText[Base] + TempLeague;
    }
}

/*
================
PMW_GetFixtureSlot

The next match of a day behind the slot TempSlot, sorted by competitions, or -1 if there is no more. *TempComp says where to go on, 0 to 13: friendly
matches first, then the cups and the divisions of club football. TempFixt other than 0 keeps to the one competition.
================
*/
short PMW_GetFixtureSlot(short TempDate, short TempSlot, short TempFixt, short *TempComp)
{
    short i;
    short BeginComp, EndComp;
    short Temp, Count;

    Temp = *TempComp;

    Count = 0;
    do {
        if (Temp == 0) {
            BeginComp = FIXTURE_FRIENDLY;
            EndComp = FIXTURE_FRIENDLY;
        } else if (Temp == 1) {
            BeginComp = 101;
            EndComp = 116;
        } else if (Temp == 2) {
            BeginComp = 85;
            EndComp = 100;
        } else if (Temp == 3) {
            BeginComp = 69;
            EndComp = 84;
        } else if (Temp == 4) {
            BeginComp = 5;
            EndComp = 20;
        } else if (Temp == 5) {
            BeginComp = 21;
            EndComp = 36;
        } else if (Temp == 6) {
            BeginComp = 4;
            EndComp = 4;
        } else if (Temp == 7) {
            BeginComp = 0;
            EndComp = 0;
            Division = 0;
        } else if (Temp == 8) {
            BeginComp = 0;
            EndComp = 0;
            Division = 1;
        } else if (Temp == 9) {
            BeginComp = 0;
            EndComp = 0;
            Division = 2;
        } else if (Temp == 10) {
            BeginComp = 0;
            EndComp = 0;
            Division = 3;
        } else if (Temp == 11) {
            BeginComp = 1;
            EndComp = 1;
        } else if (Temp == 12) {
            BeginComp = 53;
            EndComp = 68;
        } else if (Temp == 13) {
            BeginComp = 37;
            EndComp = 52;
        }

        for (i = 0; i < MAX_FIXTURES; i++) {
            if (FixtureInfo[i].FixtureDate == TempDate) {
                if (FixtureInfo[i].Competition >= BeginComp && FixtureInfo[i].Competition <= EndComp) {
                    if (BeginComp != 0 || PMW_GetDivision(PMW_GetHomeTeam(i)) == Division) {
                        if (i > TempSlot) {
                            *TempComp = Temp;
                            return i;
                        }
                    }
                }
            }
        }

        Count++;
        Temp++;
        if (Temp >= 14) {
            Temp = 0;
        }
    } while (Count < 14 && TempFixt == 0);

    if (Temp >= 14) {
        Temp = 0;
    }
    *TempComp = Temp - 1;
    return -1;
}

/*
================
PMW_CheckForMaxBids

Always 0
================
*/
short PMW_CheckForMaxBids(short Club, short Player)
{
    return 0;
}

/*
================
PMW_FindBidInfoSlot

Always 0
================
*/
short PMW_FindBidInfoSlot(void)
{
    return 0;
}

/*
================
PMW_FindClubBudget

Always 0
================
*/
long PMW_FindClubBudget(short Club)
{
    return 0;
}

/*
================
PMW_FindBidInfo

Always 0
================
*/
short PMW_FindBidInfo(short Slot)
{
    return 0;
}

/*
================
PMW_SetBids

Always 0
================
*/
short PMW_SetBids(short Club, short Player, long Price, short Pos, short Clause)
{
    return 0;
}

/*
================
PMW_SetBidInfo

Does nothing
================
*/
void PMW_SetBidInfo(short Player, short Slot)
{
}

/*
================
PMW_GetNationBase

The same as PMW_FindHumanTeam()
================
*/
short PMW_GetNationBase(void)
{
    return Base;
}

/*
================
PMW_PriceRounding

Returns the sum as it is
================
*/
long PMW_PriceRounding(long value)
{
    return value;
}

/*
================
PMW_PriceRounding25

Returns the sum as it is
================
*/
long PMW_PriceRounding25(long value)
{
    return value;
}

/*
================
PMW_PriceRounding100

Returns the sum as it is
================
*/
long PMW_PriceRounding100(long value)
{
    return value;
}

/*
================
PMW_GetMorale

Always 0
================
*/
short PMW_GetMorale(short player)
{
    return 0;
}

/*
================
PMW_SetMorale
================
*/
void PMW_SetMorale(short player, short value)
{
    SetMorale(player, value);
}

/*
================
PMW_GetBidPlayer

Always 0, like GetBidPlayer()
================
*/
short PMW_GetBidPlayer(short Club, short Dept)
{
    return GetBidPlayer(Club, Dept);
}

/*
================
PMW_GetBidPrice

Always 0
================
*/
long PMW_GetBidPrice(short Club, short Dept)
{
    return 0;
}

/*
================
PMW_GetCoach

Always 0, like GetCoach()
================
*/
short PMW_GetCoach(short Club)
{
    return GetCoach(Club);
}

/*
================
PMW_GetCoachContract

Always 0, like GetCoachContract()
================
*/
short PMW_GetCoachContract(short Club)
{
    return GetCoachContract(Club);
}

/*
================
PMW_GetCoachGK

Always 0, like GetCoachGK()
================
*/
short PMW_GetCoachGK(short Club)
{
    return GetCoachGK(Club);
}

/*
================
PMW_GetCoachGKContract

Always 0, like GetCoachGKContract()
================
*/
short PMW_GetCoachGKContract(short Club)
{
    return GetCoachGKContract(Club);
}

/*
================
PMW_GetCoachDF

Always 0, like GetCoachDF()
================
*/
short PMW_GetCoachDF(short Club)
{
    return GetCoachDF(Club);
}

/*
================
PMW_GetCoachDFContract

Always 0, like GetCoachDFContract()
================
*/
short PMW_GetCoachDFContract(short Club)
{
    return GetCoachDFContract(Club);
}

/*
================
PMW_GetCoachMD

Always 0, like GetCoachMD()
================
*/
short PMW_GetCoachMD(short Club)
{
    return GetCoachMD(Club);
}

/*
================
PMW_GetCoachMDContract

Always 0, like GetCoachMDContract()
================
*/
short PMW_GetCoachMDContract(short Club)
{
    return GetCoachMDContract(Club);
}

/*
================
PMW_GetCoachFW

Always 0, like GetCoachFW()
================
*/
short PMW_GetCoachFW(short Club)
{
    return GetCoachFW(Club);
}

/*
================
PMW_GetCoachFWContract

Always 0, like GetCoachFWContract()
================
*/
short PMW_GetCoachFWContract(short Club)
{
    return GetCoachFWContract(Club);
}

/*
================
PMW_GetCoachYouth

Always 0, like GetCoachYouth()
================
*/
short PMW_GetCoachYouth(short Club)
{
    return GetCoachYouth(Club);
}

/*
================
PMW_GetCoachYouthContract

Always 0, like GetCoachYouthContract()
================
*/
short PMW_GetCoachYouthContract(short Club)
{
    return GetCoachYouthContract(Club);
}

/*
================
PMW_GetYDO

Always 0, like GetYDO()
================
*/
short PMW_GetYDO(short Club)
{
    return GetYDO(Club);
}

/*
================
PMW_GetYDOContract

Always 0, like GetYDOContract()
================
*/
short PMW_GetYDOContract(short Club)
{
    return GetYDOContract(Club);
}

/*
================
PMW_GetDietition

Always 0, like GetDietition()
================
*/
short PMW_GetDietition(short Club)
{
    return GetDietition(Club);
}

/*
================
PMW_GetDietitionContract

Always 0, like GetDietitionContract()
================
*/
short PMW_GetDietitionContract(short Club)
{
    return GetDietitionContract(Club);
}

/*
================
PMW_GetPhysio

Always 0, like GetPhysio()
================
*/
short PMW_GetPhysio(short Club)
{
    return GetPhysio(Club);
}

/*
================
PMW_GetPhysioContract

Always 0, like GetPhysioContract()
================
*/
short PMW_GetPhysioContract(short Club)
{
    return GetPhysioContract(Club);
}

/*
================
PMW_GetPsycho

Always 0, like GetPsycho()
================
*/
short PMW_GetPsycho(short Club)
{
    return GetPsycho(Club);
}

/*
================
PMW_GetPsychoContract

Always 0, like GetPsychoContract()
================
*/
short PMW_GetPsychoContract(short Club)
{
    return GetPsychoContract(Club);
}

/*
================
PMW_GetFaith

Always 0, like GetFaith()
================
*/
short PMW_GetFaith(short Club)
{
    return GetFaith(Club);
}

/*
================
PMW_GetFaithContract

Always 0, like GetFaithContract()
================
*/
short PMW_GetFaithContract(short Club)
{
    return GetFaithContract(Club);
}

/*
================
PMW_GetEmployeeUsage

Always 0
================
*/
short PMW_GetEmployeeUsage(short place)
{
    return 0;
}

/*
================
PMW_GetEmployee

Always 0
================
*/
short PMW_GetEmployee(short place)
{
    return 0;
}

/*
================
PMW_GetEmployeeStar

Always 0
================
*/
short PMW_GetEmployeeStar(short place)
{
    return 0;
}

/*
================
PMW_SetCoachGK

Does nothing, like SetCoachGK()
================
*/
void PMW_SetCoachGK(short Club, short Value)
{
    SetCoachGK(Club, Value);
}

/*
================
PMW_SetCoachDF

Does nothing, like SetCoachDF()
================
*/
void PMW_SetCoachDF(short Club, short Value)
{
    SetCoachDF(Club, Value);
}

/*
================
PMW_SetCoachMD

Does nothing, like SetCoachMD()
================
*/
void PMW_SetCoachMD(short Club, short Value)
{
    SetCoachMD(Club, Value);
}

/*
================
PMW_SetCoachFW

Does nothing, like SetCoachFW()
================
*/
void PMW_SetCoachFW(short Club, short Value)
{
    SetCoachFW(Club, Value);
}

/*
================
PMW_SetCoach

Does nothing, like SetCoach()
================
*/
void PMW_SetCoach(short Club, short Value)
{
    SetCoach(Club, Value);
}

/*
================
PMW_SetPhysio

Does nothing, like SetPhysio()
================
*/
void PMW_SetPhysio(short Club, short Value)
{
    SetPhysio(Club, Value);
}

/*
================
PMW_SetYDO

Does nothing, like SetYDO()
================
*/
void PMW_SetYDO(short Club, short Value)
{
    SetYDO(Club, Value);
}

/*
================
PMW_SetDietition

Does nothing, like SetDietition()
================
*/
void PMW_SetDietition(short Club, short Value)
{
    SetDietition(Club, Value);
}

/*
================
PMW_SetCoachYouth

Does nothing, like SetCoachYouth()
================
*/
void PMW_SetCoachYouth(short Club, short Value)
{
    SetCoachYouth(Club, Value);
}

/*
================
PMW_SetPsycho

Does nothing, like SetPsycho()
================
*/
void PMW_SetPsycho(short Club, short Value)
{
    SetPsycho(Club, Value);
}

/*
================
PMW_SetFaith

Does nothing, like SetFaith()
================
*/
void PMW_SetFaith(short Club, short Value)
{
    SetFaith(Club, Value);
}

/*
================
PMW_ChangeBalance

Does nothing, like ChangeBalance()
================
*/
void PMW_ChangeBalance(short Club, long Value)
{
    ChangeBalance(Club, Value);
}

/*
================
PMW_SetCoachContract

Does nothing, like SetCoachContract()
================
*/
void PMW_SetCoachContract(short Club, short Value)
{
    SetCoachContract(Club, Value);
}

/*
================
PMW_SetCoachGKContract

Does nothing, like SetCoachGKContract()
================
*/
void PMW_SetCoachGKContract(short Club, short Value)
{
    SetCoachGKContract(Club, Value);
}

/*
================
PMW_SetCoachDFContract

Does nothing, like SetCoachDFContract()
================
*/
void PMW_SetCoachDFContract(short Club, short Value)
{
    SetCoachDFContract(Club, Value);
}

/*
================
PMW_SetCoachMDContract

Does nothing, like SetCoachMDContract()
================
*/
void PMW_SetCoachMDContract(short Club, short Value)
{
    SetCoachMDContract(Club, Value);
}

/*
================
PMW_SetCoachFWContract

Does nothing, like SetCoachFWContract()
================
*/
void PMW_SetCoachFWContract(short Club, short Value)
{
    SetCoachFWContract(Club, Value);
}

/*
================
PMW_SetCoachYouthContract

Does nothing, like SetCoachYouthContract()
================
*/
void PMW_SetCoachYouthContract(short Club, short Value)
{
    SetCoachYouthContract(Club, Value);
}

/*
================
PMW_SetPsychoContract

Does nothing, like SetPsychoContract()
================
*/
void PMW_SetPsychoContract(short Club, short Value)
{
    SetPsychoContract(Club, Value);
}

/*
================
PMW_SetPhysioContract

Does nothing, like SetPhysioContract()
================
*/
void PMW_SetPhysioContract(short Club, short Value)
{
    SetPhysioContract(Club, Value);
}

/*
================
PMW_SetDietitionContract

Does nothing, like SetDietitionContract()
================
*/
void PMW_SetDietitionContract(short Club, short Value)
{
    SetDietitionContract(Club, Value);
}

/*
================
PMW_SetFaithContract

Does nothing, like SetFaithContract()
================
*/
void PMW_SetFaithContract(short Club, short Value)
{
    SetFaithContract(Club, Value);
}

/*
================
PMW_SetYDOContract

Does nothing, like SetYDOContract()
================
*/
void PMW_SetYDOContract(short Club, short Value)
{
    SetYDOContract(Club, Value);
}

/*
================
PMW_GetSquadSize

Always 0
================
*/
short PMW_GetSquadSize(short Club)
{
    return 0;
}

/*
================
ClearHumanBids

Does nothing
================
*/
void ClearHumanBids(void)
{
}

/*
================
ClearNegotiateHumanContract

Does nothing
================
*/
void ClearNegotiateHumanContract(void)
{
}

/*
================
ClearNegotiateHumanSales

Does nothing
================
*/
void ClearNegotiateHumanSales(void)
{
}

/*
================
AnyHumanContracts

Always 0
================
*/
short AnyHumanContracts(void)
{
    return 0;
}

/*
================
AnyHumanSales

Always 0
================
*/
short AnyHumanSales(void)
{
    return 0;
}

/*
================
ClearContract

Does nothing
================
*/
void ClearContract(short player)
{
}

/*
================
ClearSales

Does nothing
================
*/
void ClearSales(short player)
{
}

/*
================
PMW_GetHumanContracts

Always 0
================
*/
short PMW_GetHumanContracts(short manager)
{
    return 0;
}

/*
================
PMW_GetHumanSales

Always 0
================
*/
short PMW_GetHumanSales(short manager)
{
    return 0;
}

/*
================
PMW_GetHumanSalesTeam

Always 0
================
*/
short PMW_GetHumanSalesTeam(short manager)
{
    return 0;
}

/*
================
PMW_GetRRClause

Always 0, like GetRRClause()
================
*/
short PMW_GetRRClause(short player)
{
    return GetRRClause(player);
}

/*
================
PMW_GetBRClause

Always 0, like GetBRClause()
================
*/
short PMW_GetBRClause(short player)
{
    return GetBRClause(player);
}

/*
================
PMW_OfferContract
================
*/
short PMW_OfferContract(short Player, short Manager, short Contract, short BRClause, short RRClause, long Wage, short *ContractResult)
{
    return OfferContract(Player, Manager, Contract, BRClause, RRClause, Wage, ContractResult);
}

/*
================
PMW_Effect_Transfer

Does nothing
================
*/
void PMW_Effect_Transfer(short Player)
{
}

/*
================
PMW_TransferPlayer

Does nothing
================
*/
void PMW_TransferPlayer(short Player, short Club, long Price, short Clause)
{
}

/*
================
PMW_LoanPlayer

Does nothing
================
*/
void PMW_LoanPlayer(short Player, short Club)
{
}

/*
================
PMW_ClearBidInfo

Does nothing
================
*/
void PMW_ClearBidInfo(short slot)
{
}

/*
================
PMW_GetBidInfoPlayer

Always 0
================
*/
short PMW_GetBidInfoPlayer(short slot)
{
    return 0;
}

/*
================
PMW_FindBidSlot

Always 0
================
*/
short PMW_FindBidSlot(short Player)
{
    return 0;
}

/*
================
PMW_SetBidPlayer

Does nothing
================
*/
void PMW_SetBidPlayer(short Club, short Dept, short Value, short Price, short Clause)
{
}

/*
================
PMW_ClearPlayerBid

Does nothing
================
*/
void PMW_ClearPlayerBid(short Club, short Price)
{
}

/*
================
FindHumanSalesSlot

Does nothing
================
*/
void FindHumanSalesSlot(short Manager, short Player, short Club)
{
}

/*
================
PMW_FindHumanSales

Always 0
================
*/
short PMW_FindHumanSales(short Manager)
{
    return 0;
}

/*
================
PMW_FindHumanSalesTeam

Always 0
================
*/
short PMW_FindHumanSalesTeam(short Manager)
{
    return 0;
}

/*
================
PMW_GetLoanFromTeam

Always -1, like GetLoanFromTeam()
================
*/
short PMW_GetLoanFromTeam(short Player)
{
    return GetLoanFromTeam(Player);
}

/*
================
PMW_SetLoanFromTeam
================
*/
void PMW_SetLoanFromTeam(short Player, short Value)
{
    SetLoanFromTeam(Player, Value);
}

/*
================
PMW_SetClub
================
*/
void PMW_SetClub(short player, short team)
{
    SetClub(player, team);
}

/*
================
PMW_SetWage

Does nothing, like SetWage()
================
*/
void PMW_SetWage(short player, short wage)
{
    SetWage(player, wage);
}

/*
================
PMW_PickSpareShirts
================
*/
void PMW_PickSpareShirts(short club, short subs, short mode)
{
    PickSpareShirts(club, subs, mode, 0);
}

/*
================
PMW_GetFinalDay
================
*/
short PMW_GetFinalDay(void)
{
    return FinalDay;
}

/*
================
PMW_StoreFixture

Does nothing
================
*/
void PMW_StoreFixture(short Date, short Competition, short Home, short Away, short Venue)
{
}

/*
================
PMW_CheckForFriendlyFixture

Always 0
================
*/
short PMW_CheckForFriendlyFixture(short Team, short TempDate)
{
    return 0;
}

/*
================
PMW_GetFirstDay
================
*/
short PMW_GetFirstDay(void)
{
    return FirstDay;
}

/*
================
PMW_GetFormTextForTeam

Always NULL
================
*/
char *PMW_GetFormTextForTeam(short team)
{
    return NULL;
}

/*
================
PMW_GetLeaguePosTextForTeam

Always NULL
================
*/
char *PMW_GetLeaguePosTextForTeam(short team, short div)
{
    return NULL;
}

/*
================
PMW_GetManagersRating

Always 0
================
*/
short PMW_GetManagersRating(short team)
{
    return 0;
}

/*
================
PMW_GetAvgAttendance

Always 0, like GetAvgAttendance()
================
*/
long PMW_GetAvgAttendance(short team)
{
    return GetAvgAttendance(team);
}

/*
================
PMW_GetBalance

Always 0, like GetBalance()
================
*/
long PMW_GetBalance(short team)
{
    return GetBalance(team);
}

/*
================
PMW_GetTactic
================
*/
short PMW_GetTactic(short team)
{
    return GetTactic(team);
}

/*
================
PMW_GetStyle

The style of a team's manager
================
*/
short PMW_GetStyle(short team)
{
    return GetManagerStyle(PMW_FindManager(team));
}

/*
================
PMW_GetNextFixtureOppents

The team that a team meets next, or -1 if it has no more matches
================
*/
short PMW_GetNextFixtureOppents(short team)
{
    short slot;

    slot = PMW_GetNextFixtureSlot(team);
    if (slot == -1) {
        return -1;
    }

    if (FixtureInfo[slot].HomeTeam == team) {
        return FixtureInfo[slot].AwayTeam;
    } else {
        return FixtureInfo[slot].HomeTeam;
    }
}

/*
================
PMW_GetNextFixtureSlot

The team's next fixture from today on, or -1
================
*/
short PMW_GetNextFixtureSlot(short team)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate >= DayNo) {
            if (FixtureInfo[slot].HomeTeam == team) {
                return slot;
            } else if (FixtureInfo[slot].AwayTeam == team) {
                return slot;
            }
        }
    }
    return -1;
}

/*
================
PMW_IsHeSuspended
================
*/
short PMW_IsHeSuspended(short Player)
{
    return IsHeSuspended(Player);
}

/*
================
PMW_GetManagerStyle
================
*/
short PMW_GetManagerStyle(short managerno)
{
    return GetManagerStyle(managerno);
}

/*
================
PMW_GetNextCupFixture

The team's next fixture from today on that isn't a friendly match, a training day or a match of the first division, or -1
================
*/
short PMW_GetNextCupFixture(short team)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate < DayNo) {
            continue;
        }
        if (FixtureInfo[slot].Competition == FIXTURE_FRIENDLY) {
            continue;
        }
        if (FixtureInfo[slot].Competition == FIXTURE_TRAINING) {
            continue;
        }
        if (PMW_GetCompetition(slot) == 0) {
            continue;
        }

        if (FixtureInfo[slot].HomeTeam == team) {
            return slot;
        }
        if (FixtureInfo[slot].AwayTeam == team) {
            return slot;
        }
    }
    return -1;
}

/*
================
SetUpPriceFormat

Takes two prices apart into their digits, tens of millions first, for the menus that set them: Value1 into MoneyArray1[], and with BidType 1 Value2
into MoneyArray2[]. The last digit is always 0.
================
*/
void SetUpPriceFormat(short BidType, long Value1, long Value2)
{
    Value1 = PMW_PriceRounding100(Value1);
    Value2 = PMW_PriceRounding100(Value2);

    if (BidType == 1) {
        MoneyArray2[0] = Value2 / 10000000;
        Value2 -= MoneyArray2[0] * 10000000;
        MoneyArray2[1] = Value2 / 1000000;
        Value2 -= MoneyArray2[1] * 1000000;
        MoneyArray2[2] = Value2 / 100000;
        Value2 -= MoneyArray2[2] * 100000;
        MoneyArray2[3] = Value2 / 10000;
        Value2 -= MoneyArray2[3] * 10000;
        MoneyArray2[4] = Value2 / 1000;
        Value2 -= MoneyArray2[4] * 1000;
        MoneyArray2[5] = Value2 / 100;
        Value2 -= MoneyArray2[5] * 100;
        MoneyArray2[6] = Value2 / 10;
        MoneyArray2[7] = 0;
    }

    MoneyArray1[0] = Value1 / 10000000;
    Value1 -= MoneyArray1[0] * 10000000;
    MoneyArray1[1] = Value1 / 1000000;
    Value1 -= MoneyArray1[1] * 1000000;
    MoneyArray1[2] = Value1 / 100000;
    Value1 -= MoneyArray1[2] * 100000;
    MoneyArray1[3] = Value1 / 10000;
    Value1 -= MoneyArray1[3] * 10000;
    MoneyArray1[4] = Value1 / 1000;
    Value1 -= MoneyArray1[4] * 1000;
    MoneyArray1[5] = Value1 / 100;
    Value1 -= MoneyArray1[5] * 100;
    MoneyArray1[6] = Value1 / 10;
    MoneyArray1[7] = 0;
}

/*
================
SetUpWageFormat

The same as SetUpPriceFormat() for wages, whose last digit counts
================
*/
void SetUpWageFormat(short BidType, long Value1, long Value2)
{
    if (BidType == 1) {
        MoneyArray2[0] = Value2 / 10000000;
        Value2 -= MoneyArray2[0] * 10000000;
        MoneyArray2[1] = Value2 / 1000000;
        Value2 -= MoneyArray2[1] * 1000000;
        MoneyArray2[2] = Value2 / 100000;
        Value2 -= MoneyArray2[2] * 100000;
        MoneyArray2[3] = Value2 / 10000;
        Value2 -= MoneyArray2[3] * 10000;
        MoneyArray2[4] = Value2 / 1000;
        Value2 -= MoneyArray2[4] * 1000;
        MoneyArray2[5] = Value2 / 100;
        Value2 -= MoneyArray2[5] * 100;
        MoneyArray2[6] = Value2 / 10;
        Value2 -= MoneyArray2[6] * 10;
        MoneyArray2[7] = Value2;
    }

    MoneyArray1[0] = Value1 / 10000000;
    Value1 -= MoneyArray1[0] * 10000000;
    MoneyArray1[1] = Value1 / 1000000;
    Value1 -= MoneyArray1[1] * 1000000;
    MoneyArray1[2] = Value1 / 100000;
    Value1 -= MoneyArray1[2] * 100000;
    MoneyArray1[3] = Value1 / 10000;
    Value1 -= MoneyArray1[3] * 10000;
    MoneyArray1[4] = Value1 / 1000;
    Value1 -= MoneyArray1[4] * 1000;
    MoneyArray1[5] = Value1 / 100;
    Value1 -= MoneyArray1[5] * 100;
    MoneyArray1[6] = Value1 / 10;
    Value1 -= MoneyArray1[6] * 10;
    MoneyArray1[7] = Value1;
}

/*
================
PMW_GetAmountOfBids

How many clubs have made an offer for a player. Each club has room for four offers.
================
*/
short PMW_GetAmountOfBids(short player)
{
    short i;
    short found;
    short loop;

    found = 0;

    for (i = 0; i < 250; i++) {
        for (loop = 0; loop < 4; loop++) {
            if (PMW_GetBidPlayer(i, loop) == player) {
                found++;
            }
        }
    }
    return found;
}

/*
================
PMW_FindClubWageBudget
================
*/
long PMW_FindClubWageBudget(short club)
{
    PMW_GetSquad(club);
    return FindClubWageBudget(club);
}

/*
================
IsCompTwoLegs

Always 0
================
*/
short IsCompTwoLegs(short TempComp)
{
    return 0;
}

/*
================
FindSlotForYourTeamToday

The fixture of the first team that a person controls on a day, or -1
================
*/
short FindSlotForYourTeamToday(short TempDay)
{
    short i;
    short Team;

    for (i = 0; i < 250; i++) {
        if (PMW_GetClubControl(i) != 0) {
            break;
        }
    }
    if (i >= 250) {
        return -1;
    }
    Team = i;

    for (i = 0; i < MAX_FIXTURES; i++) {
        if (PMW_GetFixtureDate(i) == TempDay) {
            if (PMW_GetHomeTeam(i) == Team || PMW_GetAwayTeam(i) == Team) {
                return i;
            }
        }
    }
    return -1;
}

/*
================
PMW_AdvanceDays
================
*/
void PMW_AdvanceDays(void)
{
    AdvanceDays();
}

/*
================
PMW_PlayDay
================
*/
short PMW_PlayDay(short *TempSlot)
{
    return PlayDay(TempSlot);
}

/*
================
PMW_GetRecordBuyPrice

Always 0, like GetRecordBuyPrice()
================
*/
long PMW_GetRecordBuyPrice(short Club)
{
    return GetRecordBuyPrice(Club);
}

/*
================
PMW_GetRecordCrowd

Always 0, like GetRecordCrowd()
================
*/
long PMW_GetRecordCrowd(short Club)
{
    return GetRecordCrowd(Club);
}

/*
================
PMW_GetRecordSalePrice

Always 0, like GetRecordBuyPrice()
================
*/
long PMW_GetRecordSalePrice(short Club)
{
    return GetRecordBuyPrice(Club);    // BUG: probably meant to be GetRecordSalePrice()
}

/*
================
PMW_GetRecordWinGoalsFor

Always 0, like GetRecordWinGoalsFor()
================
*/
short PMW_GetRecordWinGoalsFor(short Club)
{
    return GetRecordWinGoalsFor(Club);
}

/*
================
PMW_GetRecordWinGoalsAgainst

Always 0, like GetRecordWinGoalsAgainst()
================
*/
short PMW_GetRecordWinGoalsAgainst(short Club)
{
    return GetRecordWinGoalsAgainst(Club);
}

/*
================
PMW_GetRecordDefeatGoalsFor

Always 0, like GetRecordDefeatGoalsFor()
================
*/
short PMW_GetRecordDefeatGoalsFor(short Club)
{
    return GetRecordDefeatGoalsFor(Club);
}

/*
================
PMW_GetRecordDefeatGoalsAgainst

Always 0, like GetRecordDefeatGoalsAgainst()
================
*/
short PMW_GetRecordDefeatGoalsAgainst(short Club)
{
    return GetRecordDefeatGoalsAgainst(Club);
}

/*
================
PMW_GetRecordGoals

Always 0, like GetRecordGoals()
================
*/
long PMW_GetRecordGoals(short Club)
{
    return GetRecordGoals(Club);
}

/*
================
GetIconForPlayer

The picture that shows why a player can't play, or I_BlankIcon if he can
================
*/
short GetIconForPlayer(short player)
{
    CheckForNextComp(GetClub(player));

    if (PMW_GetInjuryFlag(player)) {
        if (PMW_InjuryType(player) < 8 && PMW_InjuryType(player) != 0) {
            return I_Sick;
        }
        if (PMW_InjuryType(player) != 0) {
            return I_Injury;
        }
        if (PMW_InjuryType(player) == 0) {
            return I_Awoal;
        }
    } else if (PMW_GetIntDuty(player)) {
        return I_SQ2_Int_Duty;
    }

    if (PMW_IsHeSuspended(player)) {
        return I_Suspended;
    }
    return I_BlankIcon;
}

/*
================
PMW_GetAbilityStatTime
================
*/
short PMW_GetAbilityStatTime(short Player, short StatType, short value1, short value2)
{
    return GetAbilityStatTime(Player, StatType, value1, value2);
}

/*
================
PMW_AnyMatchRecording

Does nothing
================
*/
void PMW_AnyMatchRecording(void)
{
}

/*
================
PMW_DummyOfferContract

Always 0: *ContractResult stays as it is
================
*/
short PMW_DummyOfferContract(short Player, short Team, short Length, short Term1, short Term2, long Wage, short *ContractResult)
{
    return 0;
}

/*
================
PMW_SwapHumanFixture

1 if the player's own team has a match today. Despite its name it swaps nothing.
================
*/
short PMW_SwapHumanFixture(void)
{
    return SwapHumanFixture();
}

/*
================
PMW_GetTraining
================
*/
short PMW_GetTraining(short player)
{
    return GetTraining(player);
}

/*
================
PMW_GetNumGamesPlayed

Always 0
================
*/
short PMW_GetNumGamesPlayed(short team)
{
    return 0;
}

/*
================
PMW_PManagerSetup

Does nothing
================
*/
void PMW_PManagerSetup(short Manager, short OldManager)
{
}

/*
================
PMW_CheckForFullSquad

TRUE if the team can't play as it is: somebody with one of the shirts 1 to 11 or of the substitutes is suspended, injured, away or too tired, or a
shirt is free. When no other player could take his place he loses the shirt.
================
*/
short PMW_CheckForFullSquad(short Team)
{
    short i;
    short a;
    short spare;
    short Subs;    // BUG: nothing sets it
    short bad;

    spare = 0;
    bad = 0;

    CheckForNextComp(Team);
    PMW_GetSquad(Team);

    for (i = 0; i < SquadCount; i++) {
        if (PMW_GetShirtNo(Squad[i]) == 0 && GetClub(Squad[i]) == Team) {
            if (PMW_IsHeSuspended(Squad[i]) == 0) {
                if (PMW_GetInjuryFlag(Squad[i]) == 0) {
                    if (PMW_GetIntDuty(Squad[i]) == 0) {
                        if (GetFitness(Squad[i]) >= 48) {
                            spare++;
                        }
                    }
                }
            }
        }
    }

    a = 0;
    for (i = 0; i < SquadCount; i++) {
        if (PMW_GetShirtNo(Squad[i]) < Subs + 12 && PMW_GetShirtNo(Squad[i]) > 0 && GetClub(Squad[i]) == Team) {
            a++;
            if (PMW_IsHeSuspended(Squad[i]) != 0) {
                if (spare == 0) {
                    PMW_SetShirtNo(Squad[i], 0);
                }
                bad++;
            }
            if (PMW_GetInjuryFlag(Squad[i]) != 0) {
                if (spare == 0) {
                    PMW_SetShirtNo(Squad[i], 0);
                }
                bad++;
            } else if (PMW_GetIntDuty(Squad[i]) != 0) {
                if (spare == 0) {
                    PMW_SetShirtNo(Squad[i], 0);
                }
                bad++;
            } else if (GetFitness(Squad[i]) < 48) {
                if (spare == 0) {
                    PMW_SetShirtNo(Squad[i], 0);
                }
                bad++;
            }
        }
    }

    if (a < Subs + 11) {
        bad++;
    }
    return bad != 0;
}

/*
================
PMW_CheckForCaptain

Whether one of the players with the shirts 1 to 11 is the captain
================
*/
short PMW_CheckForCaptain(short Team)
{
    short i;
    short found;

    PMW_GetSquad(Team);

    found = 0;
    for (i = 0; i < SquadCount; i++) {
        if (PMW_GetShirtNo(Squad[i]) < 12 && PMW_GetShirtNo(Squad[i]) > 0 && PMW_GetCaptain(Squad[i]) != 0) {
            found++;
        }
    }
    return found;
}

/*
================
PMW_GetSkinColour
================
*/
short PMW_GetSkinColour(short player)
{
    return PlayerPermanent[player].SkinColour;
}

/*
================
PMW_GetHairColour
================
*/
short PMW_GetHairColour(short player)
{
    return PlayerPermanent[player].HairColour;
}

/*
================
PMW_GetHairStyle
================
*/
short PMW_GetHairStyle(short player)
{
    return PlayerPermanent[player].HairStyle;
}

/*
================
PMW_SetPManager

Does nothing, like SetPManager()
================
*/
void PMW_SetPManager(short player, short val)
{
    SetPManager(player, val);
}

/*
================
PMW_GetCaptain
================
*/
short PMW_GetCaptain(short player)
{
    return GetCaptain(player);
}

/*
================
PMW_SetCaptain
================
*/
void PMW_SetCaptain(short Player, short Value)
{
    SetCaptain(Player, Value);
}

/*
================
PMW_ClearCaptains
================
*/
void PMW_ClearCaptains(short Club)
{
    ClearCaptains(Club);
}

/*
================
PMW_GetPManager

Always 0, like GetPManager()
================
*/
short PMW_GetPManager(short player)
{
    return GetPManager(player);
}

/*
================
PMW_GetPastTransferInfo

An entry of PastTransfers[]
================
*/
PastTransfersT *PMW_GetPastTransferInfo(short index)
{
    return &PastTransfers[index];
}

/*
================
GetTheTeamsHistory

An entry of TeamInfo[]
================
*/
TeamsT *GetTheTeamsHistory(short TempTeam)
{
    return &TeamInfo[TempTeam];
}

/*
================
PMW_GetTicketPrice

Always 0
================
*/
short PMW_GetTicketPrice(short div)
{
    return 0;
}

/*
================
PMW_GetMonthTable
================
*/
short *PMW_GetMonthTable(void)
{
    return MonthTable;
}

/*
================
PMW_GetSeasonNo
================
*/
short PMW_GetSeasonNo(void)
{
    return SeasonNo;
}

/*
================
PMW_FindTeamsWithNoManager

Always 0: *teams stays as it is
================
*/
short PMW_FindTeamsWithNoManager(short *teams)
{
    return 0;
}

/*
================
PMW_ApplyForJob

Always 0
================
*/
short PMW_ApplyForJob(short team, short mode)
{
    return 0;
}

/*
================
PMW_ClearAppointmentsForManager

Does nothing
================
*/
void PMW_ClearAppointmentsForManager(void)
{
}

/*
================
PMW_GetJobTeam

Always 0
================
*/
short PMW_GetJobTeam(void)
{
    return 0;
}

/*
================
PMW_GetJobAnswer

Always 0
================
*/
short PMW_GetJobAnswer(void)
{
    return 0;
}

/*
================
PMW_GetJobDate

Always 0
================
*/
short PMW_GetJobDate(void)
{
    return 0;
}

/*
================
PMW_FindPositionPercentage

Always 0
================
*/
short PMW_FindPositionPercentage(short team)
{
    return 0;
}

/*
================
PMW_FindFormPercentage

Always 0
================
*/
short PMW_FindFormPercentage(short team)
{
    return 0;
}

/*
================
PMW_FindCashPercentage

Always 0
================
*/
short PMW_FindCashPercentage(short team)
{
    return 0;
}

/*
================
PMW_GetOhweeshandsNumberStringWithCommasInternal

Writes a number with a comma behind each group of three digits, "12,345,678". There is room for four groups; 0 and everything below it give "0".
================
*/
static char *PMW_GetOhweeshandsNumberStringWithCommasInternal(long paddock, char *its_in_no_no_it_isnt)
{
    long bad_news[4];
    long oh_yes;
    short ricochet;

    sprintf(its_in_no_no_it_isnt, "0");
    oh_yes = paddock;
    ricochet = 0;

    while (ricochet < 4 && oh_yes > 0) {
        bad_news[ricochet] = oh_yes % 1000;
        oh_yes /= 1000;
        ricochet++;
    }

    if (ricochet > 0) {
        ricochet--;
        sprintf(its_in_no_no_it_isnt, "%d", bad_news[ricochet]);
        while (ricochet > 0) {
            ricochet--;
            sprintf(its_in_no_no_it_isnt, "%s,%03d", its_in_no_no_it_isnt, bad_news[ricochet]);
        }
    }
    return its_in_no_no_it_isnt;
}

/*
================
PMW_GetOhweeshandsNumberStringWithCommas

Always NULL. PMW_GetOhweeshandsNumberStringWithCommas2() does the work.
================
*/
char *PMW_GetOhweeshandsNumberStringWithCommas(long paddock)
{
    return NULL;
}

/*
================
PMW_GetOhweeshandsNumberStringWithCommas2

A number as a text with commas between its thousands. The next call overwrites it.
================
*/
char *PMW_GetOhweeshandsNumberStringWithCommas2(long paddock)
{
    static char its_in_no_no_it_isnt[20];

    return PMW_GetOhweeshandsNumberStringWithCommasInternal(paddock, its_in_no_no_it_isnt);
}

/*
================
UpdatePlayerMatchStatsForSeason

Does nothing
================
*/
void UpdatePlayerMatchStatsForSeason(short team_venue, short player_no, short buff_index, TeamReturnT *team_info)
{
}

/*
================
PMW_GetReputation

A player's reputation in percent
================
*/
short PMW_GetReputation(short player)
{
    return GetReputation(player) * 100 / 63;
}

/*
================
PMW_GetClubReputation

Always 0, like GetClubReputation()
================
*/
short PMW_GetClubReputation(short team)
{
    return GetClubReputation(team);
}

/*
================
PMW_GetExperience

A player's experience, from 0 to 100
================
*/
short PMW_GetExperience(short player)
{
    short exper;

    if (PMW_GetNation(GetClub(player)) != Base) {
        PMW_UpdateForeignStats(player);
        exper = TempCareerApps / 7;
        exper = exper * 100 / 63;
    } else {
        exper = GetExperience(player);
    }
    return exper;
}

/*
================
PMW_DidIWinThisComp

Always 0
================
*/
short PMW_DidIWinThisComp(short Team, short Comp, short TempYear)
{
    return 0;
}

/*
================
PMW_GetCupHistory

Always 0: *RunnersUp stays as it is
================
*/
short PMW_GetCupHistory(short TempYear, short TempComp, short *RunnersUp)
{
    return 0;
}

/*
================
PMW_GetMangerOfTheYear

Always 0: *Club stays as it is
================
*/
short PMW_GetMangerOfTheYear(short TempYear, short Division, short *Club)
{
    return 0;
}

/*
================
PMW_GetPlayerOfTheYear

Always 0: *Club stays as it is
================
*/
short PMW_GetPlayerOfTheYear(short TempYear, short Division, short *Club)
{
    return 0;
}

/*
================
PMW_GoldenBootWinner

Always 0: *Club and *Goals stay as they are
================
*/
short PMW_GoldenBootWinner(short TempYear, short Division, short *Club, short *Goals)
{
    return 0;
}

/*
================
PMW_YoungPlayerOfTheYear

Always 0: *Club stays as it is
================
*/
short PMW_YoungPlayerOfTheYear(short TempYear, short Division, short *Club)
{
    return 0;
}

/*
================
PMW_GetRecordTransferInfo

Always 0: *Player, *ClubTo, *ClubFrom and *Year stay as they are
================
*/
long PMW_GetRecordTransferInfo(short *Player, short *ClubTo, short *ClubFrom, short *Year)
{
    return 0;
}

/*
================
PMW_GetShortLeagueName

The number of the text with a shorter name of a division, or -1 if the nation has fewer divisions
================
*/
short PMW_GetShortLeagueName(short TempLeague)
{
    if (TempLeague == 4) {
        return 808;
    } else if (TempLeague > GetNumberOfDivs()) {    // BUG: >=, as in PMW_GetLeagueName()
        return -1;
    } else {
        return ShortendLeagueNameText[Base] + TempLeague;
    }
}

/*
================
PMW_GetHumanSackedValue

Always 0
================
*/
short PMW_GetHumanSackedValue(void)
{
    return 0;
}

/*
================
PMW_GetHumanPoachedValue

Always 0
================
*/
short PMW_GetHumanPoachedValue(void)
{
    return 0;
}

/*
================
PMW_SetHumanSackedValue

Does nothing
================
*/
void PMW_SetHumanSackedValue(short val)
{
}

/*
================
PMW_SetHumanPoachedValue

Does nothing
================
*/
void PMW_SetHumanPoachedValue(short val)
{
}

/*
================
PMW_GetHumanPoachedTeam

Always 0
================
*/
short PMW_GetHumanPoachedTeam(void)
{
    return 0;
}

/*
================
PMW_SackComputerTeam

Does nothing
================
*/
void PMW_SackComputerTeam(short team)
{
}

/*
================
PMW_GetBase

The same as PMW_FindHumanTeam()
================
*/
short PMW_GetBase(void)
{
    return Base;
}

/*
================
PMW_ClearAllPastTransfers

Does nothing
================
*/
void PMW_ClearAllPastTransfers(void)
{
}

/*
================
PMW_GetLeaguePos

Always 0
================
*/
short PMW_GetLeaguePos(short team)
{
    return 0;
}

/*
================
PMW_GetShortestLeagueName
================
*/
short PMW_GetShortestLeagueName(short TempLeague)
{
    if (TempLeague > GetNumberOfDivs()) {    // BUG: >=, as in PMW_GetLeagueName()
        return -1;
    } else {
        return ShortLeagueNameText[Base] + TempLeague;
    }
}

/*
================
PMW_SetSaleStatus

Does nothing, like SetSaleStatus()
================
*/
void PMW_SetSaleStatus(short player, short value)
{
    SetSaleStatus(player, value);
}

/*
================
PMW_GetSaleStatus

What it returns is left to chance, as with GetSaleStatus()
================
*/
short PMW_GetSaleStatus(short player)
{
    return GetSaleStatus(player);
}

/*
================
PMW_GetCaretaker

What it returns is left to chance: GetCaretaker(), which is always 0, sets the register for it
================
*/
short PMW_GetCaretaker(short managerno)
{
    GetCaretaker(managerno);    // BUG: probably meant to be returned
}

/*
================
PMW_FindCaptain
================
*/
short PMW_FindCaptain(short Club)
{
    return GetFakeCaptain(Club);
}

/*
================
PMW_FindFreeKickTaker
================
*/
short PMW_FindFreeKickTaker(short Club)
{
    return GetFakeFreeKick(Club);
}

/*
================
PMW_FindCornerTaker
================
*/
short PMW_FindCornerTaker(short Club)
{
    return GetFakeCornerTaker(Club);
}

/*
================
PMW_FindPenaltyTaker
================
*/
short PMW_FindPenaltyTaker(short Club)
{
    return GetFakePenaltyTaker(Club);
}

/*
================
PMW_HireAndFire

Does nothing
================
*/
void PMW_HireAndFire(void)
{
}

/*
================
PMW_ManagerDecisions

Does nothing
================
*/
void PMW_ManagerDecisions(short val)
{
}

/*
================
PMW_GetSurnameStr

Always an empty text
================
*/
char *PMW_GetSurnameStr(short NameNo)
{
    return "";
}

/*
================
GetRoundsInCup

How many rounds a cup of the player's own nation has
================
*/
short GetRoundsInCup(short TempComp)
{
    return CupRounds[Base][TempComp];
}

/*
================
PMW_GetChampionsLeagueTeam

A team of a group in the Champions League, or -1 if the group hasn't been drawn: then all its teams are the same.
================
*/
short PMW_GetChampionsLeagueTeam(short index, short TempGroup, short Round)
{
    if (ChampGroups[Round][TempGroup].ChampTeams[0] == ChampGroups[Round][TempGroup].ChampTeams[1]) {
        return -1;
    } else {
        return ChampGroups[Round][TempGroup].ChampTeams[index];
    }
}

/*
================
GetCompetitionFullTitle

The name of a competition: in the leagues the division's name comes first, elsewhere `round_flag` adds the round. The next call overwrites the text.
================
*/
char *GetCompetitionFullTitle(short comp, short div, short round_flag)
{
    static char title[40];
    short round;
    short replay;
    short comp_text_no;

    comp_text_no = GetCompetitionNameRound(comp, &round, &replay);

    if (comp >= 0 && comp <= 3) {
        div = PMW_GetLeagueName(div);
        sprintf(title, "%s", GetTextAddr(div));
        if (comp != 0) {
            sprintf(title, "%s %s", title, GetTextAddr(comp_text_no));
        }
    } else {
        sprintf(title, "%s", GetTextAddr(comp_text_no));
        if (round_flag) {
            // BUG: GetCompetitionNameRound() doesn't set them
            if (round != -1) {
                sprintf(title, "%s %s", title, GetTextAddr(round));
            }
            if (round != -1) {
                sprintf(title, "%s %s", title, GetTextAddr(replay));
            }
        }
    }
    return title;
}

/*
================
PMW_GetTopGoalScorer

The player of a team with the most goals this season, goalkeepers left out, or -1 if nobody has scored
================
*/
short PMW_GetTopGoalScorer(short TempTeam)
{
    short TheTeam[32];
    short counter;
    short i;
    short TopScorer;
    short TopGoals;

    PMW_GetSquad(TempTeam);

    counter = 0;
    for (i = 0; i < 32; i++) {
        if (Squad[i] >= 0) {
            TheTeam[counter] = Squad[i];
            counter++;
        }
    }

    TopGoals = 0;
    TopScorer = -1;
    for (i = 0; i < counter; i++) {
        if (PMW_GetPositionType(TheTeam[i]) != PTYPE_KPR) {
            if (PMW_GetGoals(TheTeam[i]) > TopGoals) {
                TopScorer = TheTeam[i];
                TopGoals = PMW_GetGoals(TopScorer);
            }
        }
    }
    return TopScorer;
}

/*
================
HasHePlayedEnough

Whether a player was in more than 60% of his team's matches so far
================
*/
short HasHePlayedEnough(short TempPlayer, short TempTeam)
{
    short Count;
    short i;

    Count = 0;
    for (i = 0; i < MAX_FIXTURES; i++) {
        if (GetFixtureDate(i) < DayNo) {
            if (GetHomeTeam(i) == TempTeam || GetAwayTeam(i) == TempTeam) {
                Count++;
            }
        }
    }

    if (Count * 60 / 100 < PMW_GetApps(TempPlayer)) {
        return TRUE;
    }
    return FALSE;
}

/*
================
PMW_GetKeyPlayer

The player of a team with the best performance among those who have played enough, or -1
================
*/
short PMW_GetKeyPlayer(short TempTeam)
{
    short TheTeam[32];
    short counter;
    short i;
    short PlayerNo;
    short PlayerPerf;

    PMW_GetSquad(TempTeam);

    counter = 0;
    for (i = 0; i < 32; i++) {
        if (Squad[i] >= 0) {
            TheTeam[counter] = Squad[i];
            counter++;
        }
    }

    PlayerNo = -1;
    PlayerPerf = 0;
    for (i = 0; i < counter; i++) {
        if (PMW_GetPerformance(TheTeam[i]) > PlayerPerf) {
            if (HasHePlayedEnough(TheTeam[i], TempTeam) == TRUE) {
                PlayerNo = TheTeam[i];
                PlayerPerf = PMW_GetPerformance(PlayerNo);
            }
        }
    }
    return PlayerNo;
}

/*
================
PMW_GetLeaguePlace

Always 0
================
*/
short PMW_GetLeaguePlace(short TempTeam)
{
    return 0;
}

/*
================
PMW_InitialCoach

Does nothing
================
*/
void PMW_InitialCoach(void)
{
}

/*
================
PMW_GetTransferDeadlineStart

Always 0
================
*/
short PMW_GetTransferDeadlineStart(void)
{
    return 0;
}

/*
================
PMW_CheckTour

Always 0
================
*/
short PMW_CheckTour(short team)
{
    return 0;
}

/*
================
PMW_SetUpTour

Does nothing
================
*/
void PMW_SetUpTour(short team, short base)
{
}

/*
================
PMW_ClearOnLoan

Does nothing
================
*/
void PMW_ClearOnLoan(short player)
{
}

/*
================
PMW_TheTeamsGoalKeeper

Puts a goalkeeper into the team of the week if he is better than the one there
================
*/
static void PMW_TheTeamsGoalKeeper(int TempPlayer, int TempValue)
{
    if (TempValue > TeamOfTheWeek[0][1]) {
        TeamOfTheWeek[0][0] = TempPlayer;
        TeamOfTheWeek[0][1] = TempValue;
    }
}

/*
================
PMW_TheTeamsDefenders

Puts a defender into the places 1 to 4 of the team of the week, the best one first
================
*/
static void PMW_TheTeamsDefenders(int TempPlayer, int TempValue)
{
    short i, j;

    for (i = 0; i < 4; i++) {
        if (TempValue > TeamOfTheWeek[i + 1][1]) {
            for (j = 4; j > i + 1; j--) {
                TeamOfTheWeek[j][0] = TeamOfTheWeek[j - 1][0];
                TeamOfTheWeek[j][1] = TeamOfTheWeek[j - 1][1];
            }
            TeamOfTheWeek[i + 1][0] = TempPlayer;
            TeamOfTheWeek[i + 1][1] = TempValue;
            return;
        }
    }
}

/*
================
PMW_TheTeamsMidfield

The same for the midfield, places 5 to 8
================
*/
static void PMW_TheTeamsMidfield(int TempPlayer, int TempValue)
{
    short i, j;

    for (i = 0; i < 4; i++) {
        if (TempValue > TeamOfTheWeek[i + 5][1]) {
            for (j = 8; j > i + 5; j--) {
                TeamOfTheWeek[j][0] = TeamOfTheWeek[j - 1][0];
                TeamOfTheWeek[j][1] = TeamOfTheWeek[j - 1][1];
            }
            TeamOfTheWeek[i + 5][0] = TempPlayer;
            TeamOfTheWeek[i + 5][1] = TempValue;
            return;
        }
    }
}

/*
================
PMW_TheTeamsAttack

The same for the forwards, places 9 and 10
================
*/
static void PMW_TheTeamsAttack(int TempPlayer, int TempValue)
{
    short i, j;

    for (i = 0; i < 2; i++) {
        if (TempValue > TeamOfTheWeek[i + 9][1]) {
            for (j = 10; j > i + 9; j--) {
                TeamOfTheWeek[j][0] = TeamOfTheWeek[j - 1][0];
                TeamOfTheWeek[j][1] = TeamOfTheWeek[j - 1][1];
            }
            TeamOfTheWeek[i + 9][0] = TempPlayer;
            TeamOfTheWeek[i + 9][1] = TempValue;
            return;
        }
    }
}

/*
================
ClearTeam

Empties the team of the week
================
*/
static void ClearTeam(void)
{
    short i;

    for (i = 0; i < 11; i++) {
        TeamOfTheWeek[i][0] = -1;
        TeamOfTheWeek[i][1] = -1;
    }
}

/*
================
PMW_GetTeamOfTheWeek

Finds the best players of a division, by their performance: a goalkeeper, four defenders, four for the midfield and two forwards. TeamOfTheWeek[]
has each player and his value.
================
*/
void PMW_GetTeamOfTheWeek(short TeamType, short TempDiv)
{
    short i;

    ClearTeam();
    TimerBarMax = ACTIVE_PLAYERS;

    for (i = 0; i < ACTIVE_PLAYERS; i++) {
        TimerBarValue = i;
        if (PMW_GetPosition(i) != POSITION_MANAGER && PMW_GetClub(i) < 250) {
            if (PMW_GetNation(PMW_GetClub(i)) == PMW_GetNationBase()) {
                switch (PMW_GetPositionType(i)) {
                case PTYPE_KPR:
                    if (PMW_GetDivision(PMW_GetClub(i)) == TempDiv) {
                        if (HasHePlayedEnough(i, PMW_GetClub(i)) == TRUE) {
                            PMW_TheTeamsGoalKeeper(i, PMW_GetPerformance(i));
                        }
                    }
                    break;
                case PTYPE_DEF:
                    if (PMW_GetDivision(PMW_GetClub(i)) == TempDiv) {
                        if (HasHePlayedEnough(i, PMW_GetClub(i)) == TRUE) {
                            PMW_TheTeamsDefenders(i, PMW_GetPerformance(i));
                        }
                    }
                    break;
                case PTYPE_MID:
                    if (PMW_GetDivision(PMW_GetClub(i)) == TempDiv) {
                        if (HasHePlayedEnough(i, PMW_GetClub(i)) == TRUE) {
                            PMW_TheTeamsMidfield(i, PMW_GetPerformance(i));
                        }
                    }
                    break;
                case PTYPE_FWD:
                    if (PMW_GetDivision(PMW_GetClub(i)) == TempDiv) {
                        if (HasHePlayedEnough(i, PMW_GetClub(i)) == TRUE) {
                            PMW_TheTeamsAttack(i, PMW_GetPerformance(i));
                        }
                    }
                    break;
                }
            }
        }
    }
}

/*
================
PMW_GetCompetitionName

The number of the text with the name of a competition of the player's own nation
================
*/
short PMW_GetCompetitionName(short TempComp)
{
    return TempComp + CompetitionTableText[Base];
}

/*
================
PMW_GetFixtureRealDate2

The date of a day of the season, whose day 0 is 8 July of TheYear. The month counts from 1; WeekDay may be NULL.
================
*/
void PMW_GetFixtureRealDate2(short TheDate, short *Day, short *Month, short *WeekDay, short TheYear)
{
    short TheMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    short TempDay, TempMonth;
    short i;
    short WkDay;

    TempDay = 8;
    TempMonth = 6;
    GetMonthIntoSeason(PMW_GetMonth() >= 6);    // nothing uses the result

    for (i = 0; i < TheDate; i++) {
        if (TempDay >= TheMonth[TempMonth]) {
            if (TempMonth >= 11) {
                TheYear++;
                if (DaysThisYear(TheYear) == 366) {
                    TheMonth[1] = 29;
                }
                TempMonth = 0;
                TempDay = 0;
            } else {
                TempMonth++;
                TempDay = 0;
            }
        }
        TempDay++;
    }

    if (TempMonth > 6 && PMW_GetMonth() < 6) {
        TheYear--;
    }

    WkDay = TheYear + (TheYear - 1) / 4;
    for (i = 0; i < TempMonth; i++) {
        WkDay += TheMonth[i];
    }
    WkDay += TempDay - 1;
    WkDay %= 7;

    *Day = TempDay;
    *Month = TempMonth + 1;
    if (WeekDay) {
        *WeekDay = WkDay;
    }
}

/*
================
PMW_GetPlayerHistory

Always 0: *history stays as it is
================
*/
short PMW_GetPlayerHistory(short player, PHistoryT *history)
{
    return 0;
}

/*
================
GetCupNumberForRules

Which of the seven cups of club football a competition from 5 to 116 belongs to, or -2 for all others
================
*/
short GetCupNumberForRules(short comp)
{
    short cup;    // our name

    if (comp >= 5 && comp <= 116) {
        cup = (comp - 5) / 16;
        if (cup < 8) {
            return cup;
        }
    }
    return -2;
}

/*
================
GetCupNumberForComp

The same as GetCupNumberForRules(), but the sixth and the seventh cup are one
================
*/
short GetCupNumberForComp(short comp)
{
    short cup;

    if (comp >= 5 && comp <= 116) {
        cup = (comp - 5) / 16;
        if (cup == 5) {
            cup = 6;
        }
        if (cup < 8) {
            return cup;
        }
    }
    return -2;
}

/*
================
PMW_GetRealPosition
================
*/
short PMW_GetRealPosition(short player)
{
    return GetRealPosition(player);
}

/*
================
GetNumberOfDivs

How many divisions the player's own nation has
================
*/
short GetNumberOfDivs(void)
{
    switch (PMW_GetNationBase()) {
    case NATION_ENGLAND:
    case NATION_SCOTLAND:
    case NATION_ITALY:
    case NATION_GERMANY:
        return 4;

    case NATION_FRANCE:
        return 3;

    case NATION_SPAIN:
    case NATION_NETHERLANDS:
    case NATION_PORTUGAL:
    case NATION_BELGIUM:
        return 2;
    }
}

/*
================
GetNumberOfCups

How many cups the player's own nation has
================
*/
short GetNumberOfCups(void)
{
    switch (PMW_GetNationBase()) {
    case NATION_ENGLAND:
    case NATION_SCOTLAND:
        return 3;

    case NATION_BELGIUM:
        return 2;

    case NATION_ITALY:
    case NATION_GERMANY:
    case NATION_SPAIN:
    case NATION_NETHERLANDS:
    case NATION_FRANCE:
    case NATION_PORTUGAL:
        return 1;
    }
    return 1;
}

/*
================
GetNumberOfFixturesToday

How many of today's matches belong to the player's own competition: only his own match counts, and all others go to *other_fixtures.
================
*/
void GetNumberOfFixturesToday(short *human_comp_fixtures, short *other_fixtures)
{
    short slot;
    short human_div, human_cup, human_round;
    short human_slot;

    human_slot = -1;
    *human_comp_fixtures = 0;
    *other_fixtures = 0;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate > DayNo) {
            break;
        }
        if (FixtureInfo[slot].FixtureDate == DayNo) {
            if (HumanTeamPlayedToday(slot)) {
                GetSomeUsefulCompetitionInfo(slot, &human_div, &human_cup, &human_round);
                human_slot = slot;
                break;
            }
        }
    }

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate > DayNo) {
            break;
        }
        if (FixtureInfo[slot].FixtureDate == DayNo) {
            if (slot == human_slot) {
                (*human_comp_fixtures)++;
            } else {
                (*other_fixtures)++;
            }
        }
    }
}

/*
================
HumanTeamPlayedToday

Whether the player's own team plays in a fixture
================
*/
short HumanTeamPlayedToday(short slot)
{
    short team;    // our name

    team = PMW_FindHumanTeam();
    if (FixtureInfo[slot].HomeTeam == team || FixtureInfo[slot].AwayTeam == team) {
        return TRUE;
    }
    return FALSE;
}

/*
================
GetCupRoundNumber

Always 0
================
*/
short GetCupRoundNumber(short comp)
{
    return 0;
}

/*
================
GetSomeUsefulCompetitionInfo

Does nothing: the three numbers stay as they are
================
*/
void GetSomeUsefulCompetitionInfo(short slot, short *div, short *cup, short *round)
{
}

/*
================
PMW_GetMenuPlayerTextColour

The colour of a player's name in the menus: red if he can't play
================
*/
short PMW_GetMenuPlayerTextColour(short Player)
{
    short injurytype;

    if (PMW_GetInjuryFlag(Player)) {
        injurytype = PMW_InjuryType(Player);
        if (injurytype <= 0) {
            return FCOL_Red;
        }
        // guess: that illnesses, 1 to 7, and injuries had colours of their own
        if (injurytype < 8) {
            return FCOL_Red;
        }
        return FCOL_Red;
    }
    if (PMW_IsHeSuspended(Player)) {
        return FCOL_Red;
    } else if (PMW_GetIntDuty(Player)) {
        return FCOL_Red;
    }
    return FCOL_White;
}

/*
================
PMW_GetMenuPlayerShirtNumber

A player's shirt for a menu's number, which shows nothing for -32768: he has no shirt from 1 to 16, or isn't in the squad that is looked at
================
*/
short PMW_GetMenuPlayerShirtNumber(short Player)
{
    if (PMW_GetShirtNo(Player) != 0 && PMW_GetShirtNo(Player) < 17 && PMW_GetClub(Player) == ViewSquad) {
        return PMW_GetShirtNo(Player);
    } else {
        return -32768;
    }
}

/*
================
PMW_GetChampionsLeagueGroup

Always -1
================
*/
short PMW_GetChampionsLeagueGroup(short Team, short Round)
{
    return -1;
}

/*
================
PMW_GetEuroQualifiers

Does nothing: the two numbers stay as they are
================
*/
void PMW_GetEuroQualifiers(short *ChampTeamsCount, short *UEFATeamsCount)
{
}

/*
================
PMW_GetReasonForEuroPlace

Always 0
================
*/
short PMW_GetReasonForEuroPlace(short Team)
{
    return 0;
}

/*
================
PMW_NoOfPlayOffPlaces

Always 4
================
*/
short PMW_NoOfPlayOffPlaces(short Division)
{
    return 4;
}

/*
================
PMW_TeamsInPlayOff

Always 0: *winner stays as it is
================
*/
short PMW_TeamsInPlayOff(short Division, short *winner, short Index)
{
    return 0;
}

/*
================
PMW_StoreClubHistory

Does nothing
================
*/
void PMW_StoreClubHistory(short Player, short Club1, short Club2, long Data, short Ident)
{
}

/*
================
PMW_GetManager

Always 0, like GetManager()
================
*/
short PMW_GetManager(short Player)
{
    return GetManager(Player);
}

/*
================
IsItSecondLeg

Always 0
================
*/
short IsItSecondLeg(short slot)
{
    return 0;
}

/*
================
GetMonthIntoSeason

Turns a month of the calendar, 0 for January, into one of the season, which begins in July
================
*/
short GetMonthIntoSeason(short calendar_mth)
{
    short season_mth;

    if (calendar_mth >= 6) {
        season_mth = calendar_mth - 6;
    } else {
        season_mth = calendar_mth + 6;
    }
    return season_mth;
}

/*
================
GetShirtIcon

The picture of a shirt in the colour of the player's position
================
*/
short GetShirtIcon(short player)
{
    short icon;
    short shirts[4] = { I_ShirtGreen, I_ShirtBlue, I_ShirtGold, I_ShirtRed };

    switch (PMW_GetPositionType(player)) {
    case PTYPE_KPR:
        icon = shirts[0];
        break;
    case PTYPE_DEF:
        icon = shirts[1];
        break;
    case PTYPE_MID:
        icon = shirts[2];
        break;
    case PTYPE_FWD:
        icon = shirts[3];
        break;
    default:
        icon = I_BlankIcon;
        break;
    }
    return icon;
}

/*
================
PMW_GetRecordWinClub

Always 0: *BeatenTeam and *Year stay as they are
================
*/
short PMW_GetRecordWinClub(short *BeatenTeam, short *Year)
{
    return 0;
}

/*
================
PMW_GetRecordCrowdClub

Always 0: *Year and *Team2 stay as they are
================
*/
short PMW_GetRecordCrowdClub(short *Year, short *Team2)
{
    return 0;
}

/*
================
PMW_GetRecordGoalsScoredInSeason

Always 0: *Year and *Player stay as they are
================
*/
short PMW_GetRecordGoalsScoredInSeason(short *Year, short *Player)
{
    return 0;
}

/*
================
PMW_GetYearFromThis

The full year of a number with two digits: 97 is 1997, 2 is 2002
================
*/
short PMW_GetYearFromThis(short Year)
{
    if (Year == 0) {
        return 2000;
    } else if (Year > 96) {
        return Year + 1900;
    } else {
        return Year + 2000;
    }
}

/*
================
GetSideTextNo

The number of the text for a side of the pitch
================
*/
short GetSideTextNo(short side)
{
    short text_no;

    switch (side) {
    case 1:
        text_no = 36;
        break;
    case 2:
        text_no = 37;
        break;
    case 3:
        text_no = 38;
        break;
    default:
        text_no = -1;
        break;
    }
    return text_no;
}

/*
================
GetIndexInDivisionFromTeamNo

Where a team stands among those of its division, in the order of their numbers, or -1 if it has none
================
*/
short GetIndexInDivisionFromTeamNo(short team_no)
{
    short div;
    short i;
    short index;

    index = -1;
    if (team_no < 250) {
        div = GetRealLeagueDiv(team_no);
        if (div < PMW_GetNumberOfDivisions()) {
            index = 0;
            for (i = 0; i < team_no; i++) {
                if (GetRealLeagueDiv(i) == div) {
                    index++;
                }
            }
        }
    }
    return index;
}

/*
================
GetPlayerWithShirtNo

The player of Squad[] with a shirt, or -1
================
*/
short GetPlayerWithShirtNo(short shirt)
{
    short i;

    for (i = 0; i < 32; i++) {
        if (Squad[i] >= 0) {
            if (PMW_GetShirtNo(Squad[i]) == shirt) {
                return Squad[i];
            }
        }
    }
    return -1;
}

/*
================
PMW_SetManagersPrice

Does nothing
================
*/
void PMW_SetManagersPrice(short Player, long SetPrice)
{
}

/*
================
PMW_GetManagersPrice

Always 0
================
*/
long PMW_GetManagersPrice(short Player)
{
    return 0;
}

/*
================
AlphaSortTeams

Sorts a list of teams by their names. With human_at_top team 0 comes first, wherever its name belongs.
================
*/
void AlphaSortTeams(short *team_list, short num_teams, short human_at_top)
{
    short i, j;
    char name[2][50];
    short temp;
    short human_team;
    short start;

    start = 0;
    human_team = 0;

    if (human_at_top) {
        for (i = 0; i < num_teams; i++) {
            if (team_list[i] == human_team) {
                temp = team_list[i];
                team_list[i] = team_list[0];
                team_list[0] = temp;
                start = 1;
                break;
            }
        }
    }

    for (i = start; i < num_teams - 1; i++) {
        for (j = i + 1; j < num_teams; j++) {
            sprintf(name[0], "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(team_list[i]))));
            sprintf(name[1], "%s", GetTextAddr(PMW_GetTeamNameNo(PMW_GetTeamNo(team_list[j]))));
            if (strcmp(name[0], name[1]) > 0) {
                temp = team_list[i];
                team_list[i] = team_list[j];
                team_list[j] = temp;
            }
        }
    }
}

/*
================
GetRealLeaguePos

A team's place in its division, or 0 if it is in none
================
*/
short GetRealLeaguePos(short Team)
{
    short i, i2;

    for (i2 = 0; i2 < 4; i2++) {
        for (i = 0; i < 24; i++) {
            if (LeagueList.Division[i2].Club[i] == Team) {
                return LeagueTemp[LeagueList.Division[i2].Club[i]].LeaguePosition;
            }
        }
    }
    return 0;
}

/*
================
GetRealLeagueDiv

A team's division, 0 to 3, or 4 if it is in none
================
*/
short GetRealLeagueDiv(short Team)
{
    short i, i2;

    for (i2 = 0; i2 < 4; i2++) {
        for (i = 0; i < 24; i++) {
            if (LeagueList.Division[i2].Club[i] == Team) {
                return i2;
            }
        }
    }
    return 4;
}

/*
================
GetReallyRealLeagueDiv

A team's division in DivisionTable[], 0 to 3; it is 0 as well for a team that is in none
================
*/
short GetReallyRealLeagueDiv(short Team)
{
    short i, i2;

    for (i2 = 0; i2 < 4; i2++) {
        for (i = 0; i < 24; i++) {
            if (DivisionTable[i2][i] == Team) {
                return i2;
            }
        }
    }
    return 0;
}

/*
================
GetRealLeagueDivIfAny

The same as GetRealLeagueDiv()
================
*/
short GetRealLeagueDivIfAny(short Team)
{
    short i, i2;

    for (i2 = 0; i2 < 4; i2++) {
        for (i = 0; i < 24; i++) {
            if (LeagueList.Division[i2].Club[i] == Team) {
                return i2;
            }
        }
    }
    return 4;
}

/*
================
GetWeeklyWageBill

What the players of a club earn together
================
*/
long GetWeeklyWageBill(short club)
{
    short i;
    long bill;

    bill = 0;
    if (club >= 0 && club < 250 && PMW_GetTeamNo(club) != TEAM_NONE) {
        PMW_GetSquad(club);
        for (i = 0; i < 32; i++) {
            if (Squad[i] != -1) {
                bill += PMW_GetWage(Squad[i]);
            }
        }
    }
    return bill;
}

/*
================
GetSquadComposition

Counts a club's players for each PlayerTypeT: all of them, those lent out and borrowed, and those who are for sale
================
*/
void GetSquadComposition(short club, SquadCompositionT *squad)
{
    short i;
    short type;    // our name

    for (i = 0; i < 4; i++) {
        squad->num_plrs[i] = 0;
        squad->loaned_out[i] = 0;
        squad->loaned_in[i] = 0;
        squad->listed[i] = 0;
    }

    if (club >= 0 && club < 250 && PMW_GetTeamNo(club) != TEAM_NONE) {
        PMW_GetSquad(club);
        for (i = 0; i < 32; i++) {
            if (Squad[i] >= 0) {
                type = PMW_GetPositionType(Squad[i]);
                squad->num_plrs[type]++;
                if (PMW_GetOnLoan(Squad[i])) {
                    if (PMW_GetClub(Squad[i]) == club) {
                        squad->loaned_out[type]++;
                    } else {
                        squad->loaned_in[type]++;
                    }
                }
                if (PMW_GetTxList(Squad[i]) && PMW_GetClub(Squad[i]) == club) {
                    squad->listed[type]++;
                }
            }
        }
    }
}

/*
================
PMW_CreateInitialHumanPlayers

Creates no players: it prepares the kits that can be designed
================
*/
void PMW_CreateInitialHumanPlayers(short Team)
{
    InitialiseDesignedKits(Team);
}

/*
================
ClearMiscBollocks

Forgets the ratings of the managers and the mean attendances
================
*/
void ClearMiscBollocks(void)
{
    short i;

    for (i = 0; i < 114; i++) {
        MiscBollocks[i].CurrentManagersRating = -1;
        MiscBollocks[i].OldManagersRating = -1;
        MiscBollocks[i].OldAvgAttendance = 0;
    }
}

/*
================
PMW_FindRealValuationByCalculation
================
*/
long PMW_FindRealValuationByCalculation(short Player)
{
    return FindRealValuationByCalculation(Player);
}

/*
================
ReCalculatePlayerPrice_ANiceBigBumLikeAnekaRice

Works out the prices of all players anew. With MessagesNeeded it shows how far it is, two crosses that turn into ticks one after the other, and
does every player; without it each call does every tenth one only.
================
*/
void ReCalculatePlayerPrice_ANiceBigBumLikeAnekaRice(short MessagesNeeded)
{
    long i;
    short bits;
    short w, h;
    short which_half;
    short AnekasUpdateVariable;    // BUG: probably meant to be static, for it counts the calls

    which_half = 0;
    ResetTimerBar();

    if (MessagesNeeded) {
        bits = 1;
        TimerBarMax = ACTIVE_PLAYERS;
        AnekasUpdateVariable = 1;

        RetGraphicSize(I_CrossMorphingIntoTick1, &w, &h);
        HourGlassHide(TRUE);
        PreserveScreenSection(5, 460, 218, w, h);
        DoGraphic(460, 218, I_CrossMorphingIntoTick1, ALIGN_TOPLEFT);
        HourGlassHide(FALSE);
        IStoleLardLadsDoughnut = 0;
    } else {
        bits = 10;
        TimerBarMax = ACTIVE_PLAYERS / 10;
        AnekasUpdateVariable++;
        AnekasUpdateVariable %= bits;
    }

    TimerBarValue = 0;
    for (i = AnekasUpdateVariable; i < ACTIVE_PLAYERS; i += bits) {
        Price[i] = FindRealValuationByCalculation(i);
        TimerBarValue++;

        if (MessagesNeeded) {
            // the first half is done: the next cross
            if (TimerBarValue == TimerBarMax / 2) {
                HourGlassHide(TRUE);
                RestoreScreenSection2(5);
                DoGraphic(460, 218, I_CrossMorphingIntoTick20, ALIGN_TOPLEFT);
                ResetScreenSection(5);
                PreserveScreenSection(5, 460, 326, w, h);
                if (MessagesNeeded == 1) {
                    DoFont(0);
                    DoText(320, 334, 253, ALIGN_CENTRE);
                } else {
                    DoFont(1);
                    DoText(320, 334, 1727, ALIGN_CENTRE);
                }
                HourGlassHide(FALSE);
                which_half = 1;
            }

            if ((TimerBarValue - which_half * TimerBarMax / 2) * 19 / (TimerBarMax / 2) != IStoleLardLadsDoughnut) {
                IStoleLardLadsDoughnut = (TimerBarValue - which_half * TimerBarMax / 2) * 19 / (TimerBarMax / 2);
                HourGlassHide(TRUE);
                RestoreScreenSection2(5);
                DoGraphic(460, (54 << which_half) * 2 + 110, I_CrossMorphingIntoTick1 + IStoleLardLadsDoughnut, ALIGN_TOPLEFT);
                HourGlassHide(FALSE);
                printf("IStoleLardLadsDoughnut = %d\n", IStoleLardLadsDoughnut);
            }
        }
    }

    ResetScreenSection(5);
    ResetTimerBar();
}

/*
================
PMW_GetSeasonsFromThis

The two years of a season with two digits each: 1 gives 0 and *Year2 1, for 2000/01
================
*/
short PMW_GetSeasonsFromThis(short Season, short *Year2)
{
    short Year1;    // our name

    Year1 = (Season + 99) % 100;
    *Year2 = (Season + 100) % 100;
    return Year1;
}

/*
================
PMW_GetClubReputationPosition

A team's place among those of the player's own nation when they are sorted by their reputation, 0 for the best one
================
*/
short PMW_GetClubReputationPosition(short Team)
{
    short AmountInList;
    short TheList[250];
    short i, j;
    short temp;    // our name

    AmountInList = 0;
    for (i = 0; i < 250; i++) {
        if (PMW_GetNation(i) == PMW_GetNationBase()) {
            if (PMW_GetDivision(i) < 4) {
                TheList[AmountInList] = i;
                AmountInList++;
            }
        }
    }

    for (i = 0; i < AmountInList; i++) {
        for (j = 0; j < AmountInList - 1; j++) {
            if (PMW_GetClubReputation(TheList[j]) < PMW_GetClubReputation(TheList[i])) {
                temp = TheList[i];
                TheList[i] = TheList[j];
                TheList[j] = temp;
            }
        }
    }

    for (i = 0; i < 250; i++) {
        if (TheList[i] == Team) {
            return i;
        }
    }

    ExitPrintf("in funcs.c PMW_GetClubReputationPos Team Not Found");
    return 0;
}

/*
================
PMW_GetStadCapacity
================
*/
short PMW_GetStadCapacity(short Team)
{
    return GetSouthCapacity(Team) + GetNorthCapacity(Team) + GetEastCapacity(Team) + GetWestCapacity(Team);
}

/*
================
PMW_GetExpectations

Has no statements in this game, so what it returns is left to chance
================
*/
short PMW_GetExpectations(short Team)
{
}

/*
================
PMW_GetManagersInShit

Fills a list with up to TeamsWanted teams of the player's nation, and the rest of it with -1. The result is their number. The managers don't
count: only the teams 29 to 33 are looked at.
================
*/
short PMW_GetManagersInShit(short *teams, short TeamsWanted)
{
    short i;
    short counter;

    for (i = 0; i < TeamsWanted; i++) {
        teams[i] = -1;
    }

    for (i = 0, counter = 0; i < 250; i++) {
        if (counter < TeamsWanted) {
            if (i > 28 && i < 34) {
                if (GetNation(i) == Base && GetDivision(i) < GetNumberOfDivs()) {
                    teams[counter] = i;
                    counter++;
                }
            }
        } else {
            break;
        }
    }
    return counter;
}

/*
================
PMW_GetLastBalance
================
*/
long PMW_GetLastBalance(void)
{
    return Finance.LastBalance;
}

/*
================
PMW_GetIncome

The income since the balance was last noted (Finance.LastBalance), by its kinds. The result is the sum of all.
================
*/
long PMW_GetIncome(long *PlrSold, long *Gate, long *Spons, long *TV, long *Misc, long *SeasonTickets,
        long *LoanTaken, long *DomesticCup, long *EuroCup, long *Merchandising)
{
    long total;    // our name

    *PlrSold = Finance.PlrSold;
    *Gate = Finance.Gate;
    *Spons = Finance.Spons;
    *TV = Finance.TV;
    *Misc = Finance.MiscIn;
    *SeasonTickets = Finance.SeasonTicket;
    *LoanTaken = Finance.LoanTaken;
    *DomesticCup = Finance.DomesticCup;
    *EuroCup = Finance.EuroCup;
    *Merchandising = Finance.Merchandising;

    // BUG: Cum_MiscIn instead of MiscIn
    total = Finance.PlrSold + Finance.Gate + Finance.Spons + Finance.TV + Finance.Cum_MiscIn +
            Finance.SeasonTicket + Finance.LoanTaken + Finance.DomesticCup + Finance.EuroCup + Finance.Merchandising;
    return total;
}

/*
================
PMW_GetExpend

What was spent since the balance was last noted, by its kinds. The result is the sum of all.
================
*/
long PMW_GetExpend(long *PlrBght, long *Wages, long *Staff, long *Misc, long *Bonuses, long *LoanRepayment,
        long *ContractTerminations, long *Stadium, long *Fixed, long *Maintenance)
{
    long total;    // our name

    *PlrBght = Finance.PlrBght;
    *Wages = Finance.Wages;
    *Staff = Finance.Staff;
    *Misc = Finance.MiscOut;
    *Bonuses = Finance.Bonuses;
    *LoanRepayment = Finance.LoanRepayment;
    *ContractTerminations = Finance.ContractTerminations;
    *Stadium = Finance.Stadium;
    *Fixed = Finance.Fixed;
    *Maintenance = Finance.Maintenance;

    total = Finance.PlrBght + Finance.Wages + Finance.Staff + Finance.MiscOut + Finance.Bonuses +
            Finance.LoanRepayment + Finance.ContractTerminations + Finance.Stadium + Finance.Fixed + Finance.Maintenance;
    return total;
}

/*
================
PMW_GetCum_Income

The income since the first balance (Finance.StartBalance), by its kinds. The result is the sum of all.
================
*/
long PMW_GetCum_Income(long *PlrSold, long *Gate, long *Spons, long *TV, long *Misc, long *SeasonTickets,
        long *LoanTaken, long *DomesticCup, long *EuroCup, long *Merchandising)
{
    long total;    // our name

    *PlrSold = Finance.Cum_PlrSold;
    *Gate = Finance.Cum_Gate;
    *Spons = Finance.Cum_Spons;
    *TV = Finance.Cum_TV;
    *Misc = Finance.Cum_MiscIn;
    *SeasonTickets = Finance.Cum_SeasonTickets;
    *LoanTaken = Finance.Cum_LoanTaken;
    *DomesticCup = Finance.Cum_DomesticCup;
    *EuroCup = Finance.Cum_EuroCup;
    *Merchandising = Finance.Cum_Merchandising;

    total = Finance.Cum_PlrSold + Finance.Cum_Gate + Finance.Cum_Spons + Finance.Cum_TV + Finance.Cum_MiscIn +
            Finance.Cum_SeasonTickets + Finance.Cum_LoanTaken + Finance.Cum_DomesticCup + Finance.Cum_EuroCup + Finance.Cum_Merchandising;
    return total;
}

/*
================
PMW_GetCum_Expend

What was spent since the first balance, by its kinds. The result is the sum of all.
================
*/
long PMW_GetCum_Expend(long *PlrBght, long *Wages, long *Staff, long *Misc, long *Bonuses, long *LoanRepayment,
        long *ContractTerminations, long *Stadium, long *Fixed, long *Maintenance)
{
    long total;    // our name

    *PlrBght = Finance.Cum_PlrBght;
    *Wages = Finance.Cum_Wages;
    *Staff = Finance.Cum_Staff;
    *Misc = Finance.Cum_MiscOut;
    *Bonuses = Finance.Cum_Bonuses;
    *LoanRepayment = Finance.Cum_LoanRepayment;
    *ContractTerminations = Finance.Cum_ContractTerminations;
    *Stadium = Finance.Cum_Stadium;
    *Fixed = Finance.Cum_Fixed;
    *Maintenance = Finance.Cum_Maintenance;

    total = Finance.Cum_PlrBght + Finance.Cum_Wages + Finance.Cum_Staff + Finance.Cum_MiscOut + Finance.Cum_Bonuses +
            Finance.Cum_LoanRepayment + Finance.Cum_ContractTerminations + Finance.Cum_Stadium + Finance.Cum_Fixed + Finance.Cum_Maintenance;
    return total;
}

/*
================
PMW_GetCurrentDisPoints

What the players of a team have been booked for this season
================
*/
short PMW_GetCurrentDisPoints(short Team)
{
    return TeamInfo[Team].SeasonDispoints;
}

/*
================
PMW_GetRecordGoalsSeason

The year of the season with the most goals of a team
================
*/
short PMW_GetRecordGoalsSeason(short Team)
{
    return TeamInfo[Team].RecordGoalsYear;
}

/*
================
PMW_GetRecordPoints
================
*/
short PMW_GetRecordPoints(short Team)
{
    return TeamInfo[Team].RecordPointsTotal;
}

/*
================
PMW_GetRecordPointsClub

The team with the most points in one season, the year, and the number of the text with its name
================
*/
short PMW_GetRecordPointsClub(short *Year, short *Team2)
{
    short PointsTeam;
    short i;

    PointsTeam = 0;
    *Year = -1;

    for (i = 0; i < 114; i++) {
        if (TeamInfo[i].RecordPointsTotal > TeamInfo[PointsTeam].RecordPointsTotal) {
            PointsTeam = i;
        }
    }

    *Year = TeamInfo[PointsTeam].RecordPointsYear;
    *Team2 = PMW_GetTeamNameNo(PMW_GetTeamNo(PointsTeam));
    return PointsTeam;
}

/*
================
PMW_GetRecordGoalsSeasonClub

Always 0: *Year and *Team2 stay as they are
================
*/
short PMW_GetRecordGoalsSeasonClub(short *Year, short *Team2)
{
    return 0;
}

/*
================
GetDiscPerfColour

How well a player did in the last match, from 0 to 9, as the colour of a disc: Mode 0 for his defending, 1 for his work and keeping the ball, 2 for
his passes, 3 for goals from free kicks, corners and penalties, 4 for his attacking and 5 for everything
================
*/
short GetDiscPerfColour(short Player, short Team, short Mode)
{
    short points;
    TeamReturnT *Teams;
    PlayerRetInfoT *Plr;

    Teams = GetExitInfo()->TeamReturn;
    Teams += Team;
    Plr = &Teams->PlayerRetInfo[Player];

    switch (Mode) {
    case 0:
        points = 0;
        points += (Plr->MatchRecord.ChallengesMade + Plr->MatchRecord.TacklesWon + Plr->MatchRecord.DefensiveHeadersWon +
                Plr->MatchRecord.Clearances + Plr->MatchRecord.Interceptions) * 3;
        points += Plr->MatchRecord.TacklesWon * 11;
        points += Plr->MatchRecord.DefensiveHeadersWon * 9;
        points += Plr->MatchRecord.Clearances * 9;
        points += Plr->MatchRecord.Interceptions * 9;
        points -= Plr->MatchRecord.Handballs * 11;
        points -= Plr->MatchRecord.OwnGoals * 17;
        points -= (Plr->MatchRecord.ChallengesMade - Plr->MatchRecord.TacklesWon) * 10;
        points -= (Plr->MatchRecord.GeneralFouls + Plr->MatchRecord.MinorFouls + Plr->MatchRecord.DirtyFouls +
                Plr->MatchRecord.CynicalFouls) * 7;
        break;

    case 1:
        points = 0;
        points += Plr->MatchRecord.WorkRate / 2;
        points += Plr->MatchRecord.Involvement / 2;
        points += Plr->MatchRecord.GroundCovered / 2;
        points += Plr->MatchRecord.KeptPossession;
        points -= Plr->MatchRecord.FailedToControl * 8;
        points -= Plr->MatchRecord.GotTackled * 8;
        points -= Plr->MatchRecord.LostPossession * 8;
        break;

    case 2:
        points = 0;
        points += Plr->MatchRecord.CompletedPasses + Plr->MatchRecord.PoorPasses + Plr->MatchRecord.PassesToSpace +
                Plr->MatchRecord.PassesToSpaceComplete + Plr->MatchRecord.PoorCrosses + Plr->MatchRecord.UsefulCrosses;
        points += Plr->MatchRecord.CompletedPasses * 9;
        points += Plr->MatchRecord.PassesToSpaceComplete * 11;
        points += Plr->MatchRecord.UsefulCrosses * 17;
        points += Plr->MatchRecord.Assists * 21;
        points -= Plr->MatchRecord.PoorCrosses * 7;
        points -= Plr->MatchRecord.PoorPasses * 5;
        points -= (Plr->MatchRecord.PassesToSpace - Plr->MatchRecord.PassesToSpaceComplete) * 6;
        break;

    case 3:
        points = 0;
        points += Plr->MatchRecord.PensScored * 33;
        points += Plr->MatchRecord.FKScored * 33;
        points += Plr->MatchRecord.CornerScored * 33;
        break;

    case 4:
        points = 0;
        points += (Plr->MatchRecord.ShotsOnTarget + Plr->MatchRecord.AttackingHeadersWon + Plr->MatchRecord.RunsMade +
                Plr->MatchRecord.Goals) * 3;
        points += Plr->MatchRecord.Goals * 17;
        points += Plr->MatchRecord.RunsMade * 2;
        points += Plr->MatchRecord.CrossesReceivedOpenPlay * 7;
        points += Plr->MatchRecord.CrossesReceivedSetPiece * 7;
        points += Plr->MatchRecord.ShotsOnTarget * 11;
        points += Plr->MatchRecord.AttackingHeadersWon * 11;
        points += Plr->MatchRecord.SoloGoals * 11;
        points -= Plr->MatchRecord.ShotsOffTarget * 7;
        points -= Plr->MatchRecord.MissedPens * 11;
        points -= Plr->MatchRecord.MissedSitters * 11;
        points -= Plr->MatchRecord.Offsides * 5;
        break;

    case 5:
    default:
        points = Plr->MatchRecord.Performance;
        points -= 40;
        if (points < 0) {
            points = 0;
        }
        points = points * 100 / 60;
        break;
    }

    if (points > 99) {
        points = 99;
    }
    if (points < 0) {
        points = 0;
    }
    return points / 10;
}

/*
================
PMW_GetGroupTextNo

The number of the text for a group
================
*/
short PMW_GetGroupTextNo(short Group)
{
    return GroupTextList[Group];
}

/*
================
InitProcessingTeamName

Shows a cross at the height ProcessingTeamNameYPos, for the work that ProcessingTeamName() tells about
================
*/
void InitProcessingTeamName(void)
{
    short w, h;

    HourGlassHide(TRUE);
    PreserveScreenSection(0, 200, ProcessingTeamNameYPos + 20, 240, 24);
    RetGraphicSize(I_CrossMorphingIntoTick1, &w, &h);
    PreserveScreenSection(5, 460, ProcessingTeamNameYPos - 8, w, h);
    DoGraphic(460, ProcessingTeamNameYPos - 8, I_CrossMorphingIntoTick1, ALIGN_TOPLEFT);
    IStoleLardLadsDoughnut = 0;
    HourGlassHide(FALSE);
}

/*
================
ProcessingTeamName

Shows which team is worked on just now, and turns the cross into a tick bit by bit. A negative number ends it.
================
*/
void ProcessingTeamName(short SmallTeamNum)
{
    DoFont(2);
    HourGlassHide(TRUE);
    RestoreScreenSection2(0);

    if (SmallTeamNum >= 0) {
        DoText(320, ProcessingTeamNameYPos + 24, PMW_GetTeamNameNo(PMW_GetTeamNo(SmallTeamNum)), ALIGN_TOP);

        if (TimerBarValue * 19 / TimerBarMax != IStoleLardLadsDoughnut) {
            IStoleLardLadsDoughnut = TimerBarValue * 19 / TimerBarMax;
            RestoreScreenSection2(5);
            DoGraphic(460, ProcessingTeamNameYPos - 8, I_CrossMorphingIntoTick1 + IStoleLardLadsDoughnut, ALIGN_TOPLEFT);
            printf("IStoleLardLadsDoughnut = %d\n", IStoleLardLadsDoughnut);
        }
    } else {
        ResetScreenSection(0);
        ResetScreenSection(5);
    }

    HourGlassHide(FALSE);
}

/*
================
PMW_GetTotalSales

What the player's own club has taken for players, or -1 for another club
================
*/
unsigned long PMW_GetTotalSales(short Team)
{
    if (GetClubControl(Team)) {
        return HumanTotalSales;
    }
    return -1;
}

/*
================
PMW_GetTotalSignings

What the player's own club has paid for players, or -1 for another club
================
*/
unsigned long PMW_GetTotalSignings(short Team)
{
    if (GetClubControl(Team)) {
        return HumanTotalSignings;
    }
    return -1;
}

/*
================
PMW_GetAbilityCurve

How good a player is in his own position, see GetPlayerRating()
================
*/
short PMW_GetAbilityCurve(short Player)
{
    return GetPlayerRating(Player);
}

/*
================
PMW_CreateNewHumanPlayer

Does nothing
================
*/
void PMW_CreateNewHumanPlayer(short Player, long Wage)
{
}

/*
================
PMW_CheckHumanPlayer

Does nothing
================
*/
void PMW_CheckHumanPlayer(short Player)
{
}

/*
================
PMW_GetPlayerReputation

A player's reputation, or 60 for one who isn't active
================
*/
short PMW_GetPlayerReputation(short Player)
{
    if (Player < 0) {
        ExitPrintf("Player Num<0 ,PMW_GetPlayerReputation() Funcs.c");
    } else if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Reputation;
    }
    return 60;
}

/*
================
PMW_GetPlayerPotential

How much a player can still get better at what his position needs most, up to 100. It is 50 for one who isn't active.
================
*/
short PMW_GetPlayerPotential(short Player)
{
    short then;
    short now;

    then = 0;
    now = 0;

    if (Player < 0) {
        ExitPrintf("Player Num<0 ,PMW_GetPlayerReputation() Funcs.c");
    } else if (Player < ACTIVE_PLAYERS) {
        switch (PMW_GetPositionType(Player)) {
        case PTYPE_KPR:
            now = GetAbilityStat(Player, STAT_KEEPING);
            then = GetAbilityStatPotential(Player, STAT_KEEPING, 10);
            break;
        case PTYPE_DEF:
            now = GetAbilityStat(Player, STAT_TACKLING);
            then = GetAbilityStatPotential(Player, STAT_TACKLING, 10);
            break;
        case PTYPE_MID:
            now = GetAbilityStat(Player, STAT_PASSING);
            then = GetAbilityStatPotential(Player, STAT_PASSING, 10);
            break;
        case PTYPE_FWD:
            now = GetAbilityStat(Player, STAT_SHOOTING);
            then = GetAbilityStatPotential(Player, STAT_SHOOTING, 10);
            break;
        }

        printf("now = %d\n", now);
        printf("then = %d\n", then);

        now = then - now;
        now *= 100;
        now /= 60;
        if (now > 100) {
            now = 100;
        }
        return now;
    }
    return 50;
}

/*
================
PMW_GetDaysSinceLastSave
================
*/
short PMW_GetDaysSinceLastSave(void)
{
    return DaysSinceLastSave;
}

/*
================
PMW_IsThereAPlayOff

Always 0
================
*/
short PMW_IsThereAPlayOff(short Div)
{
    return 0;
}

/*
================
PMW_GetTheTeamNameIfTheOthersDontWork

Always -1
================
*/
short PMW_GetTheTeamNameIfTheOthersDontWork(short Team)
{
    return -1;
}

/*
================
PMW_ClearChampGroups
================
*/
void PMW_ClearChampGroups(void)
{
    short i, j;
    short round;

    for (round = 0; round < 2; round++) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 4; j++) {
                ChampGroups[round][i].ChampTeams[j] = TEAM_NONE;
            }
        }
    }
}

/*
================
NewSeasonScreen

The picture behind the work between two seasons
================
*/
void NewSeasonScreen(void)
{
    DoBackground(B_New2);
    BGComplete();
    DoColour(2, FCOL_White);
    DoTransFill(32, 100, 576, 340, 25);
    DoFont(1);
    XDoTextAddr(64, 120, GetTextAddr(1709), ALIGN_CENTRE, 512, 80);
    DoFont(2);
    DoText(320, 210, 750, ALIGN_CENTRE);
    FinishedDrawing();
    ProcessingTeamNameYPos = 206;
}

/*
================
SetSkillLevel

guess: how much help the player of the game gets
================
*/
void SetSkillLevel(short Help)
{
    HelpMeSomebodyHelpMe_IWonderWhereIAm = Help;
}

/*
================
PMW_LateFitnessTest

Tests nothing: it only puts the club's players into Squad[]
================
*/
void PMW_LateFitnessTest(short Club)
{
    GetSquad(Club);
}

/*
================
PMW_WhatHeWants

Does nothing: what the pointers lead to stays as it is
================
*/
void PMW_WhatHeWants(short Player, short Club, long *Clause1, short *Clause2, short *Clause3, short *Clause8, long *Wage, short *Length)
{
}

/*
================
PMW_FindSlotForLastGame

The team's last fixture in front of today, or -1
================
*/
short PMW_FindSlotForLastGame(short team)
{
    short slot;

    for (slot = MAX_FIXTURES - 1; slot >= 0; slot--) {
        if (FixtureInfo[slot].FixtureDate < DayNo) {
            if (FixtureInfo[slot].HomeTeam == team || FixtureInfo[slot].AwayTeam == team) {
                return slot;
            }
        }
    }
    return -1;
}

/*
================
JustGetTheFuckingDate

The date of a day of a season: day 0 of season 0 is 8 July 2000. *month counts from 0 for January, *weekday from 0 for the weekday of that first day.
================
*/
void JustGetTheFuckingDate(short season, short day_no, short *weekday, short *day_of_mth, short *month, short *year)
{
    short month_days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    short temp_wkday;
    short temp_date;
    short temp_month;
    short temp_year;
    short i;
    short days_in_season;

    temp_wkday = 0;
    temp_date = 8;
    temp_month = 6;
    temp_year = 2000;

    // a day in front of the first season
    while (day_no < 0) {
        days_in_season = DaysThisYear(temp_year + season);
        season--;
        temp_year--;
        day_no += days_in_season;
        temp_wkday = (temp_wkday + 6) % 7;
    }

    while (temp_year < 2000 + season) {
        days_in_season = DaysThisYear(temp_year + 1);
        for (i = 0; i < days_in_season; i++) {
            temp_wkday = (temp_wkday + 1) % 7;
        }
        temp_year++;
    }

    do {
        days_in_season = DaysThisYear(temp_year + 1);
        if (days_in_season == 366) {
            month_days[1] = 29;
        } else {
            month_days[1] = 28;
        }

        for (i = 0; i < days_in_season; i++) {
            if (i == day_no) {
                break;
            }

            temp_date++;
            temp_wkday = (temp_wkday + 1) % 7;
            if (temp_date > month_days[temp_month]) {
                temp_month++;
                temp_date = 1;
                if (temp_month >= 12) {
                    temp_month = 0;
                    temp_year++;
                }
            }
        }
        day_no -= days_in_season;
    } while (day_no > 0);

    *weekday = temp_wkday;
    *day_of_mth = temp_date;
    *month = temp_month;
    *year = temp_year;
}

/*
================
PMW_GetStat

One of a player's values: STAT_KEEPING to STAT_OUTLOOK, or 27 for PMW_GetPlayerPotential(). 22 to 26 are 50 for everybody. Nothing uses `a`.
================
*/
short PMW_GetStat(short Player, short stat, short a)
{
    if (stat < 8) {
        return PMW_GetAbilityStat(Player, stat);
    } else if (stat < 15) {
        return PMW_GetPhysicalStat(Player, stat);
    } else if (stat == STAT_SPIRIT) {
        return PMW_GetPersonalityStat(Player, STAT_SPIRIT);
    } else if (stat == 27) {
        return PMW_GetPlayerPotential(Player);
    } else if (stat == 25 || stat == 23 || stat == 24 || stat == 26 || stat == STAT_CONSISTENCY) {
        return 50;
    }
    return PMW_GetPersonalityStat(Player, stat);
}

/*
================
GetRandomCommonLanguage

Always English
================
*/
CommonLingoT GetRandomCommonLanguage(void)
{
    return LINGO_ENG;
}

/*
================
DoWeSpeakaDaSameLingo

Always 1
================
*/
short DoWeSpeakaDaSameLingo(short nation1, short nation2)
{
    return 1;
}

/*
================
PMW_SetStats

guess: that the third parameter was the new value. SetAbilityStats() and SetPhysicalStats() don't get it.
================
*/
void PMW_SetStats(short Player, short stat, short a)
{
    if (stat < 8) {
        SetAbilityStats(Player, stat);
    } else if (stat < 15) {
        SetPhysicalStats(Player, stat);
    }
}

/*
================
GetFixtureForClubOnThisDay

A team's fixture on a day, or -1
================
*/
short GetFixtureForClubOnThisDay(short club, short day_no)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == day_no) {
            if (FixtureInfo[slot].HomeTeam == club || FixtureInfo[slot].AwayTeam == club) {
                break;
            }
        }
    }
    if (slot >= MAX_FIXTURES) {
        slot = -1;
    }
    return slot;
}

/*
================
GetCommonLanguageTextNo

Always -1, for no text: the players' languages don't count in this game
================
*/
short GetCommonLanguageTextNo(int8 lingo)
{
    short text_no;

    // guess: that the language decided. Both ways end in no text
    if (lingo) {
        text_no = -1;
    } else {
        text_no = -1;
    }
    printf("\n text_no=%d", text_no);
    return text_no;
}

/*
================
GetStat

The same as PMW_GetStat()
================
*/
short GetStat(short Player, short stat, short a)
{
    return PMW_GetStat(Player, stat, a);
}

/*
================
PMW_GetTacticFamiliarity

Always 0
================
*/
short PMW_GetTacticFamiliarity(short club)
{
    return 0;
}

/*
================
PMW_GetHumanAgentAvailableValue
================
*/
short PMW_GetHumanAgentAvailableValue(void)
{
    return HumanAgentPlayerAvailable;
}

/*
================
PMW_SetHumanAgentAvailableValue
================
*/
void PMW_SetHumanAgentAvailableValue(short val)
{
    HumanAgentPlayerAvailable = val;
}

/*
================
PMW_GetMatchFitness

How fit a player is for a match, in percent: never more than his fitness as a whole
================
*/
short PMW_GetMatchFitness(short Player)
{
    short fitness;    // our name
    short mfitness;

    fitness = GetFitness(Player) * 100 / 63;
    mfitness = GetMatchFitness(Player) * 100 / 63;
    if (fitness < mfitness) {
        return fitness;
    }
    return mfitness;
}

/*
================
PMW_GetPlayerForm

guess: how a player has done lately. The mark that FakePerformance has, and half of his performance, or 32 instead of it if he has none
================
*/
short PMW_GetPlayerForm(short Player)
{
    short form;

    form = PlayerInfo[Player].FakePerformance;
    if (PMW_GetPerformance(Player) > 0) {
        form += PMW_GetPerformance(Player) / 2;
    } else {
        form += 32;
    }
    return form;
}

/*
================
PMW_GetPlayerConfidence

A player's confidence in percent
================
*/
short PMW_GetPlayerConfidence(short Player)
{
    return GetConfidence(Player) * 100 / 32;
}

/*
================
PMW_GetSquadValue

What the players of a club are worth together
================
*/
long PMW_GetSquadValue(short club)
{
    long val;
    short i;

    val = 0;
    GetSquad(club);
    for (i = 0; i < SquadSize; i++) {
        if (Squad[i] != -1) {
            val += PMW_FindRealValuationByCalculation(Squad[i]);
        }
    }
    return val;
}

/*
================
PMW_GetLoanSquadValue

The same as PMW_GetSquadValue() with the values that FindCheckRealValuation() gives
================
*/
long PMW_GetLoanSquadValue(short club)
{
    long val;
    short i;

    val = 0;
    GetSquad(club);
    for (i = 0; i < SquadSize; i++) {
        if (Squad[i] != -1) {
            val += FindCheckRealValuation(Squad[i]);
        }
    }
    return val;
}

/*
================
NewAgent

A player changes to a club, which pays FishPlyers for him, and gets his contract and his wage there
================
*/
void NewAgent(short Player, short Club, short Wage, short Length, short Contract, long FishPlyers)
{
    Finance.PlrBght += FishPlyers;
    Finance.Cum_PlrBght += FishPlyers;
    SetRRClause(Player, Contract);
    SetContract(Player, Length);
    SetWage(Player, Wage);
    ChangeBalance(Club, -FishPlyers);
    SetShirt(Player, 0);
    SetBRClause(Player, 0);
    SetClause3(Player, 0);
    SetClause8(Player, 0);
    SetClub(Player, Club);
    Price[Player] = FishPlyers;
    SetConfidence(Player, 31);
    SetFitness(Player, rand() % 35 + 25);
    SetMorale(Player, 60);
    InitTrainingForNewPlayer(Player);
    PMW_CreateNewHumanPlayer(Player, GetWage(Player));
}

/*
================
PMW_SetFitness

Sets a player's fitness, which is given in percent
================
*/
void PMW_SetFitness(short player, short fitness)
{
    SetFitness(player, (fitness + 1) * 63 / 100);
}

/*
================
PMW_SetFatigue

Sets how tired a player is, which is given in percent
================
*/
void PMW_SetFatigue(short player, short fatigue)
{
    SetFatigue(player, (fatigue + 1) * 63 / 100);
}

/*
================
PMW_GetClubStaffWageBudget

A third of the club's budget for wages
================
*/
long PMW_GetClubStaffWageBudget(short club)
{
    long budget;    // our name

    budget = PMW_FindClubWageBudget(club) / 3;
    return budget;
}

/*
================
ValidateTheDuties

Goes through the five players for each duty of the team: who isn't in the squad any more is taken out, and the first player of the shirts 2 to 10
who isn't on the list follows at its end
================
*/
void ValidateTheDuties(short Team)
{
    static short *duties_vars[4] = { Cap, Cor, Frk, Pen };
    short duty;
    short place;
    short i;
    short place2;

    PMW_GetSquad(Team);

    for (duty = 0; duty < 4; duty++) {
        place = 0;
        do {
            if (duties_vars[duty][place] >= 0) {
                for (i = 0; i < 32; i++) {
                    if (Squad[i] == duties_vars[duty][place]) {
                        break;
                    }
                }

                if (i >= 32) {
                    for (place2 = place; place2 < 4; place2++) {
                        duties_vars[duty][place2] = duties_vars[duty][place2 + 1];
                    }
                    duties_vars[duty][4] = -1;

                    for (i = 0; i < 32; i++) {
                        if (PMW_GetShirtNo(Squad[i]) < 11 && PMW_GetShirtNo(Squad[i]) > 1) {
                            if (duties_vars[duty][0] == Squad[i]) {
                                continue;
                            }
                            if (duties_vars[duty][1] == Squad[i]) {
                                continue;
                            }
                            if (duties_vars[duty][2] == Squad[i]) {
                                continue;
                            }
                            if (duties_vars[duty][3] == Squad[i]) {
                                continue;
                            }
                            if (duties_vars[duty][4] != Squad[i]) {
                                duties_vars[duty][4] = Squad[i];
                                break;
                            }
                        }
                    }
                } else {
                    place++;
                }
            } else {
                place++;
            }
        } while (place < 5);
    }
}

/*
================
SetTheDuties

Names the captain and who takes the corners, the free kicks and the penalties: for each the first of his five players who is in the squad and has a
shirt from 1 to 11. FALSE if a duty stays without a player, the first of them in WhichDutieIsEmpty.
================
*/
bool SetTheDuties(short Team)
{
    short i, j;
    short Flag[4];

    WhichDutieIsEmpty = 0;
    ValidateTheDuties(Team);

    for (i = 0; i < 4; i++) {
        Flag[i] = FALSE;
    }
    PMW_ClearCaptains(Team);
    PMW_GetSquad(Team);

    for (j = 0; j < 5; j++) {
        if (!Flag[0] && Cap[j] >= 0) {
            for (i = 0; i < 32; i++) {
                if (Squad[i] == Cap[j]) {
                    break;
                }
            }
            if (i < 32 && PMW_GetShirtNo(Cap[j]) > 0 && PMW_GetShirtNo(Cap[j]) < 12) {
                PMW_SetCaptain(Cap[j], TRUE);
                Captain_PlayerNo = Cap[j];
                Flag[0] = TRUE;
            }
        }

        if (!Flag[1] && Cor[j] >= 0) {
            for (i = 0; i < 32; i++) {
                if (Squad[i] == Cor[j]) {
                    break;
                }
            }
            if (i < 32 && PMW_GetShirtNo(Cor[j]) > 0 && PMW_GetShirtNo(Cor[j]) < 12) {
                Corner_PlayerNo = Cor[j];
                Flag[1] = TRUE;
            }
        }

        if (!Flag[2] && Frk[j] >= 0) {
            for (i = 0; i < 32; i++) {
                if (Squad[i] == Frk[j]) {
                    break;
                }
            }
            if (i < 32 && PMW_GetShirtNo(Frk[j]) > 0 && PMW_GetShirtNo(Frk[j]) < 12) {
                FreeKick_PlayerNo = Frk[j];
                Flag[2] = TRUE;
            }
        }

        if (!Flag[3] && Pen[j] >= 0) {
            for (i = 0; i < 32; i++) {
                if (Squad[i] == Pen[j]) {
                    break;
                }
            }
            if (i < 32 && PMW_GetShirtNo(Pen[j]) > 0 && PMW_GetShirtNo(Pen[j]) < 12) {
                Penalty_PlayerNo = Pen[j];
                Flag[3] = TRUE;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (!Flag[i]) {
            WhichDutieIsEmpty = i;
            break;
        }
    }
    if (Flag[0] == TRUE && Flag[1] == TRUE && Flag[2] == TRUE && Flag[3] == TRUE) {
        return TRUE;
    }
    return FALSE;
}

/*
================
PMW_RoundUpMoney

Takes the small figures away from a sum: a sum above a million is cut to whole millions, one above 100000 to whole hundred thousands and so on
================
*/
void PMW_RoundUpMoney(long *Money)
{
    if (*Money > 1000000) {
        *Money /= 1000000;
        *Money *= 1000000;
    } else if (*Money > 100000) {
        *Money /= 100000;
        *Money *= 100000;
    } else if (*Money > 10000) {
        *Money /= 10000;
        *Money *= 10000;
    } else if (*Money > 1000) {
        *Money /= 1000;
        *Money *= 1000;
    } else if (*Money > 100) {
        *Money /= 100;
        *Money *= 100;
    }
}

/*
================
PMW_GetClubReputationFactor

How many teams have a better reputation than a team, in percent: all teams, or only those of its nation. Those with the same reputation count half.
================
*/
short PMW_GetClubReputationFactor(short club, short all_clubs)
{
    short num_clubs, bigger_clubs, equal_clubs;
    short club_rep;
    short club_base;
    short team;
    short team_rep;
    short factor;

    num_clubs = 0;
    bigger_clubs = 0;
    equal_clubs = 0;
    factor = 0;

    club_rep = PMW_GetClubReputation(club);
    club_base = PMW_GetNation(club);

    for (team = 0; team < MAX_TEAMS; team++) {
        if (all_clubs || PMW_GetNation(team) == club_base) {
            num_clubs++;
            team_rep = PMW_GetClubReputation(team);
            if (team_rep > club_rep) {
                bigger_clubs++;
            } else if (team_rep == club_rep) {
                equal_clubs++;
            }
        }
    }

    if (num_clubs > 0) {
        factor = (bigger_clubs + equal_clubs / 2) * 100 / num_clubs;
    }
    return factor;
}

/*
================
PMW_GetLastRepayment

The month and the year of the last payment for the loan, as a text
================
*/
char *PMW_GetLastRepayment(void)
{
    static char text[50];
    short temp;
    short i;
    short month, year;

    temp = Finance.RepaymentMonthsLeft;
    month = PMW_GetMonth();
    year = PMW_GetYear();

    for (i = 0; i < temp; i++) {
        month++;
        if (month >= 12) {
            month = 0;
            year++;
        }
    }

    sprintf(text, "%s,%d", GetTextAddr(month + 9), year);
    printf("hello dave = yourmum %s\n", text);
    return text;
}

/*
================
PMW_HasDivisionKickedOff

Whether a division has played a match before today
================
*/
short PMW_HasDivisionKickedOff(short Division)
{
    short fixture;

    for (fixture = 0; fixture < MAX_FIXTURES; fixture++) {
        if (FixtureInfo[fixture].FixtureDate >= DayNo) {
            return FALSE;
        }
        if (FixtureInfo[fixture].Competition == 0 && GetRealLeagueDivIfAny(FixtureInfo[fixture].HomeTeam) == Division) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
PMW_IsPlayerMatchFit

Whether a player has at least 48 of the 60 points of fitness
================
*/
short PMW_IsPlayerMatchFit(short Player)
{
    return GetFitness(Player) >= 48;
}

/*
================
PMW_GetNumberOfMatchesPlayedByClubSoFarThisSeason

How many matches a team has had up to today; training doesn't count
================
*/
short PMW_GetNumberOfMatchesPlayedByClubSoFarThisSeason(short team)
{
    short slot;
    short count;

    count = 0;
    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate > DayNo) {
            break;
        }
        if ((FixtureInfo[slot].HomeTeam == team || FixtureInfo[slot].AwayTeam == team) &&
                FixtureInfo[slot].Competition != FIXTURE_TRAINING) {
            count++;
        }
    }
    return count;
}

/*
================
PMW_FindSeasonFormPercentage

Always 0
================
*/
short PMW_FindSeasonFormPercentage(short Team)
{
    return 0;
}

/*
================
GetTacticPosText

The number of the text for a place in a team: the goalkeeper, one of the ten on the pitch by their team's tactic, or a substitute
================
*/
short GetTacticPosText(short Position, short TeamNo)
{
    short formation;

    if (Position < 0) {
        return -1;
    }
    if (Position == 0) {
        return 2563;
    }
    if (Position >= 11) {
        return Position + 2566;
    }

    if (TeamNo != PMW_FindHumanTeam()) {
        formation = FindManager(TeamNo);
        formation = GetTactic(formation);
    } else {
        formation = HumanTacticNumber;
    }
    return GetTacticPosTextByCalculation(formation, Position);
}

/*
================
GetMaxNormalLeagueGames

Returns a value that nothing sets
================
*/
short GetMaxNormalLeagueGames(short nation, short div)
{
    short max_fixtures;

    return max_fixtures;    // BUG: nothing sets it
}

/*
================
PMW_GetLastFixtureSlot

The last fixture up to today of the team that is looked at, or -1. Nothing uses Team.
================
*/
short PMW_GetLastFixtureSlot(short Team)
{
    short slot;
    short i;

    slot = -1;
    for (i = 0; i < MAX_FIXTURES; i++) {
        if (PMW_GetFixtureDate(i) > PMW_GetDayNo()) {
            break;
        }
        if (PMW_GetHomeTeam(i) == ViewSquad || (PMW_GetAwayTeam(i) == ViewSquad && PMW_GetCompetition(i) != FIXTURE_FRIENDLY)) {
            slot = i;
        }
    }
    return slot;
}

/*
================
PMW_GetActualSquadSize

Always 0
================
*/
short PMW_GetActualSquadSize(short Club)
{
    return 0;
}

/*
================
PMW_SetUpSponsorship

Does nothing
================
*/
void PMW_SetUpSponsorship(void)
{
}

/*
================
PMW_GetInternationalTeamName

The name of a national team in French or English
================
*/
char *PMW_GetInternationalTeamName(short TeamNo)
{
    if (TeamNo < 0 || TeamNo > 110) {
        ExitPrintf("Invalid Team No GetInternationalTeamName %d", TeamNo);
    }

    if (Language) {
        if (Language == 1) {
            return CountryFreNameLookUp[TeamNo];
        }
    }
    return CountryNameLookUp[TeamNo];
}

/*
================
IsItTimeToPick

How many players the national team has to pick if that was its last fixture: 32 for its squad, 23 for the finals, otherwise 0
================
*/
short IsItTimeToPick(void)
{
    short Comp;

    Comp = PMW_GetLastFixtureComp(Base);
    if (Comp == FIXTURE_PICK_SQUAD) {
        return 32;
    } else if (Comp == FIXTURE_PICK_FINALS_SQUAD) {
        return 23;
    }
    return 0;
}

/*
================
PickTrainingTeams

Makes two teams of the squad that is looked at, which play against each other in training. Both take the tactic of the player's own team.
================
*/
void PickTrainingTeams(void)
{
    short i;
    short index;
    short Side;      // our name
    short player;    // our name
    PlayerTacticsT *TacticPosition;

    GetSquad(ViewSquad);
    for (i = 0; i < SquadSize; i++) {
        TrainingTeamA[i] = -1;    // BUG: 16 players have room here, and a squad can have more
        TrainingTeamB[i] = -1;
    }

    player = FindTrainingPlayer(0, 3);
    TrainingTeamA[0] = player;
    for (i = 1; i < 11; i++) {
        index = PickImportance[0].Shirt[i - 1] - 2;
        Side = TacticStyle[0].Tactic[5].Layout[index].PlayerSide;
        player = FindTrainingPlayer(TacticStyle[0].Tactic[5].Layout[index].PlayerType, Side);
        TrainingTeamA[index + 1] = player;
    }

    player = FindTrainingPlayer(0, 3);
    TrainingTeamB[0] = player;
    for (i = 1; i < 11; i++) {
        index = PickImportance[0].Shirt[i - 1] - 2;
        Side = TacticStyle[0].Tactic[5].Layout[index].PlayerSide;
        player = FindTrainingPlayer(TacticStyle[0].Tactic[5].Layout[index].PlayerType, Side);
        TrainingTeamB[index + 1] = player;
    }

    player = FindTrainingPlayer(0, 3);
    TrainingTeamA[11] = player;
    player = FindTrainingPlayer(0, 3);
    TrainingTeamB[11] = player;
    player = FindTrainingPlayer(4, 3);
    TrainingTeamA[12] = player;
    player = FindTrainingPlayer(4, 3);
    TrainingTeamB[12] = player;
    player = FindTrainingPlayer(5, 3);
    TrainingTeamA[13] = player;
    player = FindTrainingPlayer(5, 3);
    TrainingTeamB[13] = player;
    player = FindTrainingPlayer(11, 3);
    TrainingTeamA[14] = player;
    player = FindTrainingPlayer(11, 3);
    TrainingTeamB[14] = player;
    player = FindTrainingPlayer(6, 3);
    TrainingTeamA[15] = player;
    player = FindTrainingPlayer(6, 3);
    TrainingTeamB[15] = player;

    TacticPosition = GetHumanTacticData(HumanTacticNumber);
    for (i = 0; i < 11; i++) {
        TrainingTeamATactics[i].HoldX = TacticPosition[i].HoldX;
        TrainingTeamATactics[i].HoldY = TacticPosition[i].HoldY;
        TrainingTeamATactics[i].RunToX = TacticPosition[i].RunToX;
        TrainingTeamATactics[i].RunToY = TacticPosition[i].RunToY;
        TrainingTeamATactics[i].DefRunToX = TacticPosition[i].DefRunToX;
        TrainingTeamATactics[i].DefRunToY = TacticPosition[i].DefRunToY;
        TrainingTeamATactics[i].FeedAreaX = TacticPosition[i].FeedAreaX;
        TrainingTeamATactics[i].FeedAreaY = TacticPosition[i].FeedAreaY;
        TrainingTeamATactics[i].ShootOnSight = TacticPosition[i].ShootOnSight;
        TrainingTeamATactics[i].LongBall = TacticPosition[i].LongBall;
        TrainingTeamATactics[i].Cross = TacticPosition[i].Cross;
        TrainingTeamATactics[i].PlayerToFeed = TacticPosition[i].PlayerToFeed;
    }
    for (i = 0; i < 11; i++) {
        TrainingTeamBTactics[i].HoldX = TacticPosition[i].HoldX;
        TrainingTeamBTactics[i].HoldY = TacticPosition[i].HoldY;
        TrainingTeamBTactics[i].RunToX = TacticPosition[i].RunToX;
        TrainingTeamBTactics[i].RunToY = TacticPosition[i].RunToY;
        TrainingTeamBTactics[i].DefRunToX = TacticPosition[i].DefRunToX;
        TrainingTeamBTactics[i].DefRunToY = TacticPosition[i].DefRunToY;
        TrainingTeamBTactics[i].FeedAreaX = TacticPosition[i].FeedAreaX;
        TrainingTeamBTactics[i].FeedAreaY = TacticPosition[i].FeedAreaY;
        TrainingTeamBTactics[i].ShootOnSight = TacticPosition[i].ShootOnSight;
        TrainingTeamBTactics[i].LongBall = TacticPosition[i].LongBall;
        TrainingTeamBTactics[i].Cross = TacticPosition[i].Cross;
        TrainingTeamBTactics[i].PlayerToFeed = TacticPosition[i].PlayerToFeed;
    }
}

/*
================
FindTrainingPlayer

The best player of Squad[] for a position who isn't in a training team yet and isn't injured, or -1. Type is the position, by PickingTheoriesPlus[],
and Side 0 the middle, 1 and 2 the two sides of the pitch and 3 any of them.
================
*/
short FindTrainingPlayer(short Type, short Side)
{
    short player;
    short found;
    long quality;
    short top_quality;
    short player_side;    // BUG: nothing sets it
    short used;
    short i;

    found = -1;
    top_quality = 0;

    for (player = 0; player < SquadSize; player++) {
        quality = 0;
        used = 0;
        for (i = 0; i < 16; i++) {
            if (TrainingTeamA[i] == Squad[player]) {
                used++;
            }
            if (TrainingTeamB[i] == Squad[player]) {
                used++;
            }
        }

        if (used == 0 && !GetInjuryFlag(Squad[player])) {
            if (PickingTheoriesPlus[Type].Keeping) {
                quality += GetAbilityStat(Squad[player], STAT_KEEPING) * PickingTheoriesPlus[Type].Keeping;
            }
            if (PickingTheoriesPlus[Type].Tackling) {
                quality += GetAbilityStat(Squad[player], STAT_TACKLING) * PickingTheoriesPlus[Type].Tackling;
            }
            if (PickingTheoriesPlus[Type].Passing) {
                quality += GetAbilityStat(Squad[player], STAT_PASSING) * PickingTheoriesPlus[Type].Passing;
            }
            if (PickingTheoriesPlus[Type].Shooting) {
                quality += GetAbilityStat(Squad[player], STAT_SHOOTING) * PickingTheoriesPlus[Type].Shooting;
            }
            if (PickingTheoriesPlus[Type].Heading) {
                quality += GetAbilityStat(Squad[player], STAT_HEADING) * PickingTheoriesPlus[Type].Heading;
            }
            if (PickingTheoriesPlus[Type].Dribbling) {
                quality += GetAbilityStat(Squad[player], STAT_DRIBBLING) * PickingTheoriesPlus[Type].Dribbling;
            }
            if (PickingTheoriesPlus[Type].Agility) {
                quality += GetPhysicalStat(Squad[player], STAT_AGILITY) * PickingTheoriesPlus[Type].Agility;
            }
            if (PickingTheoriesPlus[Type].Vision) {
                quality += GetPhysicalStat(Squad[player], STAT_VISION) * PickingTheoriesPlus[Type].Vision;
            }
            if (PickingTheoriesPlus[Type].Pace) {
                quality += GetPhysicalStat(Squad[player], STAT_PACE) * PickingTheoriesPlus[Type].Pace;
            }
            if (PickingTheoriesPlus[Type].Power) {
                quality += GetPhysicalStat(Squad[player], STAT_POWER) * PickingTheoriesPlus[Type].Power;
            }
            if (PickingTheoriesPlus[Type].Control) {
                quality += GetAbilityStat(Squad[player], STAT_CONTROL) * PickingTheoriesPlus[Type].Control;
            }
            if (PickingTheoriesPlus[Type].Composure) {
                quality += GetPhysicalStat(Squad[player], STAT_COMPOSURE) * PickingTheoriesPlus[Type].Composure;
            }
            if (PickingTheoriesPlus[Type].Intelligence) {
                quality += GetPersonalityStat(Squad[player], STAT_INTELLIGENCE) * PickingTheoriesPlus[Type].Intelligence;
            }
            quality += GetPhysicalStat(Squad[player], STAT_STAMINA) * 20;

            if (GetMorale(Squad[player]) < 30) {
                quality = quality / 70 * (GetMorale(Squad[player]) + 10);
            }
            quality = quality / 70 * (GetFitness(Squad[player]) + 10);
            quality = quality / 25 * (25 - GetFatigue(Squad[player]));

            if (BasicPositions[GetRealPosition(Squad[player])] != BasicPositions[Type]) {
                quality = quality / 100 * 60;
            }

            // on the wrong side
            if (Type) {
                if (Side == 1) {
                    if (player_side != 1 && player_side != 3) {
                        quality /= 2;
                    }
                } else if (Side == 2) {
                    if (player_side != 2 && player_side != 3) {
                        quality /= 2;
                    }
                } else if (Side == 0) {
                    if (player_side == 1 || player_side == 2) {
                        quality = quality * 80 / 100;
                    }
                }
            }

            if (quality == 0) {
                quality++;
            }
            if (quality > top_quality) {
                top_quality = quality;
                found = Squad[player];
            }
        }
    }
    return found;
}

/*
================
PMW_SwapPlayerTraining

Swaps two players of the training teams
================
*/
void PMW_SwapPlayerTraining(short Player1, short Player2)
{
    short i;
    short Player1Team, Player1Index;
    short Player2Team, Player2Index;

    for (i = 0; i < 16; i++) {
        if (TrainingTeamA[i] == Player1) {
            Player1Team = 0;
            Player1Index = i;
        }
        if (TrainingTeamA[i] == Player2) {
            Player2Team = 0;
            Player2Index = i;
        }

        if (TrainingTeamB[i] == Player1) {
            Player1Team = 1;
            Player1Index = i;
        }
        if (TrainingTeamB[i] == Player2) {
            Player2Team = 1;
            Player2Index = i;
        }
    }

    if (Player1Team == 0) {
        TrainingTeamA[Player1Index] = Player2;
    } else {
        TrainingTeamB[Player1Index] = Player2;
    }
    if (Player2Team == 0) {
        TrainingTeamA[Player2Index] = Player1;
    } else {
        TrainingTeamB[Player2Index] = Player1;
    }
}

/*
================
PMW_GetTrainingShirtNo

Where a player stands in a training team, 0 for A and any other number for B, or -1
================
*/
short PMW_GetTrainingShirtNo(short Player, short Team)
{
    short i;

    if (Team == 0) {
        for (i = 0; i < 16; i++) {
            if (TrainingTeamA[i] == Player) {
                return i;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (TrainingTeamB[i] == Player) {
                return i;
            }
        }
    }
    return -1;
}

/*
================
PMW_GetPlayerFromTrainingShirtNo

The player at a place in a training team, 0 for A and any other number for B
================
*/
short PMW_GetPlayerFromTrainingShirtNo(short ShirtNo, short Team)
{
    if (Team == 0) {
        return TrainingTeamA[ShirtNo];
    }
    return TrainingTeamB[ShirtNo];
}

/*
================
PMW_GetTrainingTeamTactics

A training team's tactic, 0 for A and any other number for B
================
*/
PlayerTacticsT *PMW_GetTrainingTeamTactics(short Team)
{
    if (Team == 0) {
        return TrainingTeamATactics;
    }
    return TrainingTeamBTactics;
}

/*
================
PMW_GetManagerName

The name that the player of the game has given himself
================
*/
char *PMW_GetManagerName(void)
{
    return PlayerManagerName;
}

/*
================
PMW_GetLastFixtureComp

The competition of a team's fixture of yesterday, or -1
================
*/
short PMW_GetLastFixtureComp(short team)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate >= DayNo) {
            break;
        }
    }
    slot--;
    for (; slot > 0; slot--) {
        if (FixtureInfo[slot].FixtureDate < DayNo - 1) {
            break;
        }
        if (FixtureInfo[slot].HomeTeam == team) {
            return FixtureInfo[slot].Competition;
        } else if (FixtureInfo[slot].AwayTeam == team) {
            return FixtureInfo[slot].Competition;
        }
    }
    return -1;
}

/*
================
PMW_GetTodaysFixtureComp

The competition of a team's fixture of today, or -1
================
*/
short PMW_GetTodaysFixtureComp(short team)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate == DayNo) {
            if (FixtureInfo[slot].HomeTeam == team || FixtureInfo[slot].AwayTeam == team) {
                return FixtureInfo[slot].Competition;
            }
        }
    }
    return -1;
}

/*
================
PMW_GetNextFixtureComp

The competition of a team's next fixture, today's as well, or -1
================
*/
short PMW_GetNextFixtureComp(short team)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].FixtureDate >= DayNo) {
            if (FixtureInfo[slot].HomeTeam == team) {
                return FixtureInfo[slot].Competition;
            } else if (FixtureInfo[slot].AwayTeam == team) {
                return FixtureInfo[slot].Competition;
            }
        }
    }
    return -1;
}

/*
================
PMW_GetWorldCupVictor

The team that has won the final of the World Cup, or -1 if there is no final.
After a draw it is the away team if Penalties is set.
================
*/
short PMW_GetWorldCupVictor(void)
{
    short slot;

    for (slot = 0; slot < MAX_FIXTURES; slot++) {
        if (FixtureInfo[slot].Competition == FIXTURE_WORLDCUP_FINAL) {
            if (FixtureInfo[slot].HomeScore > FixtureInfo[slot].AwayScore) {
                return FixtureInfo[slot].HomeTeam;
            }
            if (FixtureInfo[slot].HomeScore < FixtureInfo[slot].AwayScore) {
                return FixtureInfo[slot].AwayTeam;
            }
            if (FixtureInfo[slot].Penalties) {
                return FixtureInfo[slot].AwayTeam;
            }
            return FixtureInfo[slot].HomeTeam;
        }
    }
    return -1;
}
