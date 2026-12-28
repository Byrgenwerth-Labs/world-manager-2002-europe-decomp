// search.c -- filters and scores players for the search screen

#include "common.h"

inline long GiveMeValueFor(short player, short Skill);

static short NewOrder[] = { 44, 45, 43, 42, 46, 41, 47, 58, 833, 48, 49, 52, 50, 51, 54, 55, 56, 57 };
SearchCriteriaT QuickSearchCriteria[2];
SavedCriteriaT SavedSearchCriteria;
bool WhichCriteria;
static long *Value;

/*
================
GetSortValue

The value that SortFunction() sorts players by: their priority score
================
*/
long GetSortValue(short Player)
{
    return GetPriorityValue(Player);
}

/*
================
SortFunction

Compares two players for qsort() by GetSortValue(), the highest first
================
*/
int SortFunction(void *d1, void *d2)
{
    long Temp1;
    long Temp2;

    Temp1 = GetSortValue(*(short *) d1);
    Temp2 = GetSortValue(*(short *) d2);
    if (Temp1 < Temp2) {
        return 1;
    } else if (Temp1 > Temp2) {
        return -1;
    } else {
        return 0;
    }
}

/*
================
AmITheSameType

TRUE if a player fits the position and side of the active search criteria. Managers are always excluded.
================
*/
bool AmITheSameType(short player)
{
    short Position;

    if (PMW_GetPositionType(player) == POSITION_MANAGER || (PMW_GetManager(player) && !PMW_GetPManager(player))) {
        return FALSE;
    }
    Position = PMW_GetPositionType(player);
    if (Position == PTYPE_KPR && !QuickSearchCriteria[WhichCriteria].GKeeper) {
        return FALSE;
    } else if (Position == PTYPE_DEF && !QuickSearchCriteria[WhichCriteria].Defender) {
        return FALSE;
    } else if (Position == PTYPE_MID && !QuickSearchCriteria[WhichCriteria].Midfield) {
        return FALSE;
    } else if (Position == PTYPE_FWD && !QuickSearchCriteria[WhichCriteria].Forward) {
        return FALSE;
    }
    if (!QuickSearchCriteria[WhichCriteria].AnySide) {
        if (GetCentre(player) < 3 && QuickSearchCriteria[WhichCriteria].Centre == TRUE) {
            return FALSE;
        }
        if (GetLeft(player) < 3 && QuickSearchCriteria[WhichCriteria].Left == TRUE) {
            return FALSE;
        }
        if (GetRight(player) < 3 && QuickSearchCriteria[WhichCriteria].Right == TRUE) {
            return FALSE;
        }
        if (QuickSearchCriteria[WhichCriteria].AllSides == TRUE) {
            if (GetRight(player) < 3 || GetLeft(player) < 3 || GetCentre(player) < 3) {
                return FALSE;
            }
        }
        if (QuickSearchCriteria[WhichCriteria].BothSides == TRUE) {
            if (GetRight(player) < 3 || GetLeft(player) < 3) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/*
================
AmIGoingInTheListDev

TRUE if a player passes the active search criteria: position, side, age, the managed nation and the minimum stats
================
*/
bool AmIGoingInTheListDev(short player)
{
    short position_type;
    SearchCriteriaT *sc;
    short age;    // our name

    sc = &QuickSearchCriteria[WhichCriteria];
    position_type = PMW_GetPositionType(player);
    if (position_type == POSITION_MANAGER || GetManager(player)) {
        if (!GetPManager(player)) {
            return FALSE;
        }
    }
    age = PMW_GetAge(player);
    if (age < sc->MinAge || age > sc->MaxAge) {
        return FALSE;
    }
    if (position_type == PTYPE_KPR && !sc->GKeeper) {
        return FALSE;
    } else if (position_type == PTYPE_DEF && !sc->Defender) {
        return FALSE;
    } else if (position_type == PTYPE_MID && !sc->Midfield) {
        return FALSE;
    } else if (position_type == PTYPE_FWD && !sc->Forward) {
        return FALSE;
    }
    if (!sc->AnySide) {
        short centre;
        short left;
        short right;

        centre = GetCentre(player) < 3;
        if (centre && sc->Centre == TRUE) {
            return FALSE;
        }
        left = GetLeft(player) < 3;
        if (left && sc->Left == TRUE) {
            return FALSE;
        }
        right = GetRight(player) < 3;
        if (right && sc->Right == TRUE) {
            return FALSE;
        }
        if (sc->AllSides == TRUE) {
            if (right || left || centre) {
                return FALSE;
            }
        }
        if (sc->BothSides == TRUE) {
            if (right || left) {
                return FALSE;
            }
        }
    }
    if (PMW_GetNationality(player) != PMW_GetNationBase()) {
        return FALSE;
    }
    if (!HesStatsAreGoodEnough(sc, player)) {
        return FALSE;
    }
    return TRUE;
}

/*
================
GetPriorityValue

A player's score for the active search criteria: each stat times the weight that it has there. He becomes ViewPlayer as well.
================
*/
long GetPriorityValue(short Player)
{
    long TempTotal;
    SearchCriteriaT *sc;
    short pristatval;

    sc = &QuickSearchCriteria[WhichCriteria];
    ViewPlayer = Player;
    TempTotal = 0;

    pristatval = GetPriStatValue(0, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 44) * pristatval;
    }
    pristatval = GetPriStatValue(1, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 45) * pristatval;
    }
    pristatval = GetPriStatValue(2, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 43) * pristatval;
    }
    pristatval = GetPriStatValue(3, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 42) * pristatval;
    }
    pristatval = GetPriStatValue(4, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 46) * pristatval;
    }
    pristatval = GetPriStatValue(5, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 41) * pristatval;
    }
    pristatval = GetPriStatValue(6, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 47) * pristatval;
    }
    pristatval = GetPriStatValue(7, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 58) * pristatval;
    }
    pristatval = GetPriStatValue(8, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 833) * pristatval;
    }
    pristatval = GetPriStatValue(9, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 48) * pristatval;
    }
    pristatval = GetPriStatValue(10, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 49) * pristatval;
    }
    pristatval = GetPriStatValue(11, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 52) * pristatval;
    }
    pristatval = GetPriStatValue(12, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 50) * pristatval;
    }
    pristatval = GetPriStatValue(13, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 51) * pristatval;
    }
    pristatval = GetPriStatValue(14, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 54) * pristatval;
    }
    pristatval = GetPriStatValue(15, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 55) * pristatval;
    }
    pristatval = GetPriStatValue(16, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 56) * pristatval;
    }
    pristatval = GetPriStatValue(17, sc);
    if (pristatval > 0) {
        TempTotal += GiveMeValueFor(Player, 57) * pristatval;
    }
    TempTotal /= 100;
    return TempTotal;
}

/*
================
GiveMeValueFor

A player's stat for a skill's text number, as NewOrder[] lists them. Spirit is halved; 402 and unknown numbers give 0.
================
*/
inline long GiveMeValueFor(short player, short Skill)
{
    switch (Skill) {
    case 41:
        return PMW_GetAbilityStat(player, STAT_KEEPING);
    case 42:
        return PMW_GetAbilityStat(player, STAT_HEADING);
    case 43:
        return PMW_GetAbilityStat(player, STAT_TACKLING);
    case 44:
        return PMW_GetAbilityStat(player, STAT_PASSING);
    case 45:
        return PMW_GetAbilityStat(player, STAT_SHOOTING);
    case 46:
        return PMW_GetAbilityStat(player, STAT_DRIBBLING);
    case 47:
        return PMW_GetAbilityStat(player, STAT_CONTROL);
    case 48:
        return PMW_GetAbilityStat(player, STAT_DEADBALL);
    case 49:
        return PMW_GetPhysicalStat(player, STAT_PACE);
    case 50:
        return PMW_GetPhysicalStat(player, STAT_AGILITY);
    case 51:
        return PMW_GetPhysicalStat(player, STAT_POWER);
    case 52:
        return PMW_GetPhysicalStat(player, STAT_STAMINA);
    case 54:
        return PMW_GetPhysicalStat(player, STAT_VISION);
    case 55:
        return PMW_GetPhysicalStat(player, STAT_COMPOSURE);
    case 56:
        return PMW_GetPersonalityStat(player, STAT_AGGRESSION);
    case 57:
        return PMW_GetPersonalityStat(player, STAT_INTELLIGENCE);
    case 58:
        return PMW_GetPersonalityStat(player, STAT_LEADERSHIP);
    case 833:
        return PMW_GetPersonalityStat(player, STAT_SPIRIT) / 2;
    case 402:
        return 0;
    default:
        printf("GiveMeValuefor(): Passing an invalid skill\n");
        return 0;
    }
}

/*
================
GetMinStatValue

The minimum value set in Criteria for the Stat-th skill of NewOrder[], or -1 if it isn't listed
================
*/
short GetMinStatValue(short Stat, SearchCriteriaT *Criteria)
{
    switch (NewOrder[Stat]) {
    case 41:
        return Criteria->MinKeeping;
    case 42:
        return Criteria->MinHeading;
    case 43:
        return Criteria->MinTackling;
    case 44:
        return Criteria->MinPassing;
    case 45:
        return Criteria->MinShooting;
    case 46:
        return Criteria->MinDribbling;
    case 47:
        return Criteria->MinControl;
    case 48:
        return Criteria->MinDeadball;
    case 49:
        return Criteria->MinPace;
    case 50:
        return Criteria->MinAgility;
    case 51:
        return Criteria->MinPower;
    case 52:
        return Criteria->MinStamina;
    case 54:
        return Criteria->MinVision;
    case 55:
        return Criteria->MinComposure;
    case 56:
        return Criteria->MinAggression;
    case 833:
        return Criteria->MinSpirit;
    case 57:
        return Criteria->MinInteligence;
    case 58:
        return Criteria->MinLeadership;
    }
    return -1;
}

/*
================
GetPriStatValue

The priority weight set in Criteria for the Stat-th skill of NewOrder[], or -1 if it isn't listed
================
*/
short GetPriStatValue(short Stat, SearchCriteriaT *Criteria)
{
    switch (NewOrder[Stat]) {
    case 41:
        return Criteria->PriKeeping;
    case 42:
        return Criteria->PriHeading;
    case 43:
        return Criteria->PriTackling;
    case 44:
        return Criteria->PriPassing;
    case 45:
        return Criteria->PriShooting;
    case 46:
        return Criteria->PriDribbling;
    case 47:
        return Criteria->PriControl;
    case 48:
        return Criteria->PriDeadball;
    case 49:
        return Criteria->PriPace;
    case 50:
        return Criteria->PriAgility;
    case 51:
        return Criteria->PriPower;
    case 52:
        return Criteria->PriStamina;
    case 54:
        return Criteria->PriVision;
    case 55:
        return Criteria->PriComposure;
    case 56:
        return Criteria->PriAggression;
    case 833:
        return Criteria->PriSpirit;
    case 57:
        return Criteria->PriInteligence;
    case 58:
        return Criteria->PriLeadership;
    }
    return -1;
}

/*
================
ClearMinimumBarsCriteria

Clears all minimum stat filters in Criteria
================
*/
void ClearMinimumBarsCriteria(SearchCriteriaT *Criteria)
{
    Criteria->MinKeeping = 0;
    Criteria->MinHeading = 0;
    Criteria->MinTackling = 0;
    Criteria->MinPassing = 0;
    Criteria->MinShooting = 0;
    Criteria->MinDribbling = 0;
    Criteria->MinControl = 0;
    Criteria->MinDeadball = 0;
    Criteria->MinPace = 0;
    Criteria->MinAgility = 0;
    Criteria->MinPower = 0;
    Criteria->MinStamina = 0;
    Criteria->MinVision = 0;
    Criteria->MinComposure = 0;
    Criteria->MinAggression = 0;
    Criteria->MinSpirit = 0;
    Criteria->MinInteligence = 0;
    Criteria->MinLeadership = 0;
}

/*
================
ClearBarsCriteria

Clears all minimum stat filters and priority weights in Criteria
================
*/
void ClearBarsCriteria(SearchCriteriaT *Criteria)
{
    Criteria->MinKeeping = 0;
    Criteria->MinHeading = 0;
    Criteria->MinTackling = 0;
    Criteria->MinPassing = 0;
    Criteria->MinShooting = 0;
    Criteria->MinDribbling = 0;
    Criteria->MinControl = 0;
    Criteria->MinDeadball = 0;
    Criteria->MinPace = 0;
    Criteria->MinAgility = 0;
    Criteria->MinPower = 0;
    Criteria->MinStamina = 0;
    Criteria->MinVision = 0;
    Criteria->MinComposure = 0;
    Criteria->MinAggression = 0;
    Criteria->MinSpirit = 0;
    Criteria->MinInteligence = 0;
    Criteria->MinLeadership = 0;

    Criteria->PriKeeping = 0;
    Criteria->PriHeading = 0;
    Criteria->PriTackling = 0;
    Criteria->PriPassing = 0;
    Criteria->PriShooting = 0;
    Criteria->PriDribbling = 0;
    Criteria->PriControl = 0;
    Criteria->PriDeadball = 0;
    Criteria->PriPace = 0;
    Criteria->PriAgility = 0;
    Criteria->PriPower = 0;
    Criteria->PriStamina = 0;
    Criteria->PriVision = 0;
    Criteria->PriComposure = 0;
    Criteria->PriAggression = 0;
    Criteria->PriSpirit = 0;
    Criteria->PriInteligence = 0;
    Criteria->PriLeadership = 0;
}

/*
================
Func_SaveCrit

Keeps the settings of the present search in place store of SavedSearchCriteria
================
*/
void Func_SaveCrit(short store)
{
    SavedSearchCriteria.IfTheresASave[store] = TRUE;
    SavedSearchCriteria.SearchCriteria[store].GKeeper = QuickSearchCriteria[WhichCriteria].GKeeper;
    SavedSearchCriteria.SearchCriteria[store].Defender = QuickSearchCriteria[WhichCriteria].Defender;
    SavedSearchCriteria.SearchCriteria[store].Midfield = QuickSearchCriteria[WhichCriteria].Midfield;
    SavedSearchCriteria.SearchCriteria[store].Forward = QuickSearchCriteria[WhichCriteria].Forward;
    SavedSearchCriteria.SearchCriteria[store].Left = QuickSearchCriteria[WhichCriteria].Left;
    SavedSearchCriteria.SearchCriteria[store].Right = QuickSearchCriteria[WhichCriteria].Right;
    SavedSearchCriteria.SearchCriteria[store].Centre = QuickSearchCriteria[WhichCriteria].Centre;
    SavedSearchCriteria.SearchCriteria[store].AllSides = QuickSearchCriteria[WhichCriteria].BothSides;    // BUG: BothSides, not AllSides
    SavedSearchCriteria.SearchCriteria[store].BothSides = QuickSearchCriteria[WhichCriteria].BothSides;
    SavedSearchCriteria.SearchCriteria[store].AnySide = QuickSearchCriteria[WhichCriteria].AnySide;
    SavedSearchCriteria.SearchCriteria[store].MinAge = QuickSearchCriteria[WhichCriteria].MinAge;
    SavedSearchCriteria.SearchCriteria[store].MaxAge = QuickSearchCriteria[WhichCriteria].MaxAge;
    SavedSearchCriteria.SearchCriteria[store].TransListed = QuickSearchCriteria[WhichCriteria].TransListed;
    SavedSearchCriteria.SearchCriteria[store].LoanListed = QuickSearchCriteria[WhichCriteria].LoanListed;
    SavedSearchCriteria.SearchCriteria[store].Unsettled = QuickSearchCriteria[WhichCriteria].Unsettled;
    SavedSearchCriteria.SearchCriteria[store].ContExpiring = QuickSearchCriteria[WhichCriteria].ContExpiring;
    SavedSearchCriteria.SearchCriteria[store].FreeAgent = QuickSearchCriteria[WhichCriteria].FreeAgent;
    SavedSearchCriteria.SearchCriteria[store].AnyAgent = QuickSearchCriteria[WhichCriteria].AnyAgent;
    SavedSearchCriteria.SearchCriteria[store].IncludeShortList = QuickSearchCriteria[WhichCriteria].IncludeShortList;
    SavedSearchCriteria.SearchCriteria[store].IncludeSameType = QuickSearchCriteria[WhichCriteria].IncludeSameType;
    SavedSearchCriteria.SearchCriteria[store].IncludeYourSqaud = QuickSearchCriteria[WhichCriteria].IncludeYourSqaud;
    SavedSearchCriteria.SearchCriteria[store].Domestic = QuickSearchCriteria[WhichCriteria].Domestic;
    SavedSearchCriteria.SearchCriteria[store].Europe = QuickSearchCriteria[WhichCriteria].Europe;
    SavedSearchCriteria.SearchCriteria[store].Division[0] = QuickSearchCriteria[WhichCriteria].Division[0];
    SavedSearchCriteria.SearchCriteria[store].Division[1] = QuickSearchCriteria[WhichCriteria].Division[1];
    SavedSearchCriteria.SearchCriteria[store].Division[2] = QuickSearchCriteria[WhichCriteria].Division[2];
    SavedSearchCriteria.SearchCriteria[store].Division[3] = QuickSearchCriteria[WhichCriteria].Division[3];
    SavedSearchCriteria.SearchCriteria[store].Division[4] = QuickSearchCriteria[WhichCriteria].Division[4];
    SavedSearchCriteria.SearchCriteria[store].Division[5] = QuickSearchCriteria[WhichCriteria].Division[5];
    SavedSearchCriteria.SearchCriteria[store].Division[6] = QuickSearchCriteria[WhichCriteria].Division[6];    // BUG: Division has 6 entries; this is an unused byte
    SavedSearchCriteria.SearchCriteria[store].MaxPrice = QuickSearchCriteria[WhichCriteria].MaxPrice;
    SavedSearchCriteria.SearchCriteria[store].MaxWage = QuickSearchCriteria[WhichCriteria].MaxWage;
    SavedSearchCriteria.SearchCriteria[store].MinKeeping = QuickSearchCriteria[WhichCriteria].MinKeeping;
    SavedSearchCriteria.SearchCriteria[store].MinHeading = QuickSearchCriteria[WhichCriteria].MinHeading;
    SavedSearchCriteria.SearchCriteria[store].MinTackling = QuickSearchCriteria[WhichCriteria].MinTackling;
    SavedSearchCriteria.SearchCriteria[store].MinPassing = QuickSearchCriteria[WhichCriteria].MinPassing;
    SavedSearchCriteria.SearchCriteria[store].MinShooting = QuickSearchCriteria[WhichCriteria].MinShooting;
    SavedSearchCriteria.SearchCriteria[store].MinDribbling = QuickSearchCriteria[WhichCriteria].MinDribbling;
    SavedSearchCriteria.SearchCriteria[store].MinControl = QuickSearchCriteria[WhichCriteria].MinControl;
    SavedSearchCriteria.SearchCriteria[store].MinDeadball = QuickSearchCriteria[WhichCriteria].MinDeadball;
    SavedSearchCriteria.SearchCriteria[store].MinPace = QuickSearchCriteria[WhichCriteria].MinPace;
    SavedSearchCriteria.SearchCriteria[store].MinAgility = QuickSearchCriteria[WhichCriteria].MinAgility;
    SavedSearchCriteria.SearchCriteria[store].MinPower = QuickSearchCriteria[WhichCriteria].MinPower;
    SavedSearchCriteria.SearchCriteria[store].MinStamina = QuickSearchCriteria[WhichCriteria].MinStamina;
    SavedSearchCriteria.SearchCriteria[store].MinVision = QuickSearchCriteria[WhichCriteria].MinVision;
    SavedSearchCriteria.SearchCriteria[store].MinComposure = QuickSearchCriteria[WhichCriteria].MinComposure;
    SavedSearchCriteria.SearchCriteria[store].MinAggression = QuickSearchCriteria[WhichCriteria].MinAggression;
    SavedSearchCriteria.SearchCriteria[store].MinSpirit = QuickSearchCriteria[WhichCriteria].MinSpirit;
    SavedSearchCriteria.SearchCriteria[store].MinInteligence = QuickSearchCriteria[WhichCriteria].MinInteligence;
    SavedSearchCriteria.SearchCriteria[store].MinLeadership = QuickSearchCriteria[WhichCriteria].MinLeadership;
    SavedSearchCriteria.SearchCriteria[store].PriKeeping = QuickSearchCriteria[WhichCriteria].PriKeeping;
    SavedSearchCriteria.SearchCriteria[store].PriHeading = QuickSearchCriteria[WhichCriteria].PriHeading;
    SavedSearchCriteria.SearchCriteria[store].PriTackling = QuickSearchCriteria[WhichCriteria].PriTackling;
    SavedSearchCriteria.SearchCriteria[store].PriPassing = QuickSearchCriteria[WhichCriteria].PriPassing;
    SavedSearchCriteria.SearchCriteria[store].PriShooting = QuickSearchCriteria[WhichCriteria].PriShooting;
    SavedSearchCriteria.SearchCriteria[store].PriDribbling = QuickSearchCriteria[WhichCriteria].PriDribbling;
    SavedSearchCriteria.SearchCriteria[store].PriControl = QuickSearchCriteria[WhichCriteria].PriControl;
    SavedSearchCriteria.SearchCriteria[store].PriDeadball = QuickSearchCriteria[WhichCriteria].PriDeadball;
    SavedSearchCriteria.SearchCriteria[store].PriPace = QuickSearchCriteria[WhichCriteria].PriPace;
    SavedSearchCriteria.SearchCriteria[store].PriAgility = QuickSearchCriteria[WhichCriteria].PriAgility;
    SavedSearchCriteria.SearchCriteria[store].PriPower = QuickSearchCriteria[WhichCriteria].PriPower;
    SavedSearchCriteria.SearchCriteria[store].PriStamina = QuickSearchCriteria[WhichCriteria].PriStamina;
    SavedSearchCriteria.SearchCriteria[store].PriVision = QuickSearchCriteria[WhichCriteria].PriVision;
    SavedSearchCriteria.SearchCriteria[store].PriComposure = QuickSearchCriteria[WhichCriteria].PriComposure;
    SavedSearchCriteria.SearchCriteria[store].PriAggression = QuickSearchCriteria[WhichCriteria].PriAggression;
    SavedSearchCriteria.SearchCriteria[store].PriSpirit = QuickSearchCriteria[WhichCriteria].PriSpirit;
    SavedSearchCriteria.SearchCriteria[store].PriInteligence = QuickSearchCriteria[WhichCriteria].PriInteligence;
    SavedSearchCriteria.SearchCriteria[store].PriLeadership = QuickSearchCriteria[WhichCriteria].PriLeadership;
    SavedSearchCriteria.SearchCriteria[store].FirstTeam = QuickSearchCriteria[WhichCriteria].FirstTeam;
    SavedSearchCriteria.SearchCriteria[store].ReserveTeam = QuickSearchCriteria[WhichCriteria].ReserveTeam;
    SavedSearchCriteria.SearchCriteria[store].YouthSquad = QuickSearchCriteria[WhichCriteria].YouthSquad;
    SavedSearchCriteria.SearchCriteria[store].SearchSortFlag = QuickSearchCriteria[WhichCriteria].SearchSortFlag;
}

/*
================
Func_RestoreSave

Makes what place store of SavedSearchCriteria holds the settings of the present search. Domestic is left out and keeps the value that it has.
================
*/
void Func_RestoreSave(short store)
{
    QuickSearchCriteria[WhichCriteria].GKeeper = SavedSearchCriteria.SearchCriteria[store].GKeeper;
    QuickSearchCriteria[WhichCriteria].Defender = SavedSearchCriteria.SearchCriteria[store].Defender;
    QuickSearchCriteria[WhichCriteria].Midfield = SavedSearchCriteria.SearchCriteria[store].Midfield;
    QuickSearchCriteria[WhichCriteria].Forward = SavedSearchCriteria.SearchCriteria[store].Forward;
    QuickSearchCriteria[WhichCriteria].Left = SavedSearchCriteria.SearchCriteria[store].Left;
    QuickSearchCriteria[WhichCriteria].Right = SavedSearchCriteria.SearchCriteria[store].Right;
    QuickSearchCriteria[WhichCriteria].Centre = SavedSearchCriteria.SearchCriteria[store].Centre;
    QuickSearchCriteria[WhichCriteria].AllSides = SavedSearchCriteria.SearchCriteria[store].BothSides;    // BUG: BothSides, not AllSides
    QuickSearchCriteria[WhichCriteria].BothSides = SavedSearchCriteria.SearchCriteria[store].BothSides;
    QuickSearchCriteria[WhichCriteria].AnySide = SavedSearchCriteria.SearchCriteria[store].AnySide;
    QuickSearchCriteria[WhichCriteria].MinAge = SavedSearchCriteria.SearchCriteria[store].MinAge;
    QuickSearchCriteria[WhichCriteria].MaxAge = SavedSearchCriteria.SearchCriteria[store].MaxAge;
    QuickSearchCriteria[WhichCriteria].TransListed = SavedSearchCriteria.SearchCriteria[store].TransListed;
    QuickSearchCriteria[WhichCriteria].LoanListed = SavedSearchCriteria.SearchCriteria[store].LoanListed;
    QuickSearchCriteria[WhichCriteria].Unsettled = SavedSearchCriteria.SearchCriteria[store].Unsettled;
    QuickSearchCriteria[WhichCriteria].ContExpiring = SavedSearchCriteria.SearchCriteria[store].ContExpiring;
    QuickSearchCriteria[WhichCriteria].FreeAgent = SavedSearchCriteria.SearchCriteria[store].FreeAgent;
    QuickSearchCriteria[WhichCriteria].AnyAgent = SavedSearchCriteria.SearchCriteria[store].AnyAgent;
    QuickSearchCriteria[WhichCriteria].IncludeShortList = SavedSearchCriteria.SearchCriteria[store].IncludeShortList;
    QuickSearchCriteria[WhichCriteria].IncludeSameType = SavedSearchCriteria.SearchCriteria[store].IncludeSameType;
    QuickSearchCriteria[WhichCriteria].IncludeYourSqaud = SavedSearchCriteria.SearchCriteria[store].IncludeYourSqaud;
    QuickSearchCriteria[WhichCriteria].Europe = SavedSearchCriteria.SearchCriteria[store].Europe;
    QuickSearchCriteria[WhichCriteria].Division[0] = SavedSearchCriteria.SearchCriteria[store].Division[0];
    QuickSearchCriteria[WhichCriteria].Division[1] = SavedSearchCriteria.SearchCriteria[store].Division[1];
    QuickSearchCriteria[WhichCriteria].Division[2] = SavedSearchCriteria.SearchCriteria[store].Division[2];
    QuickSearchCriteria[WhichCriteria].Division[3] = SavedSearchCriteria.SearchCriteria[store].Division[3];
    QuickSearchCriteria[WhichCriteria].Division[4] = SavedSearchCriteria.SearchCriteria[store].Division[4];
    QuickSearchCriteria[WhichCriteria].Division[5] = SavedSearchCriteria.SearchCriteria[store].Division[5];
    QuickSearchCriteria[WhichCriteria].Division[6] = SavedSearchCriteria.SearchCriteria[store].Division[6];    // BUG: Division has 6 entries; this is an unused byte
    QuickSearchCriteria[WhichCriteria].MaxPrice = SavedSearchCriteria.SearchCriteria[store].MaxPrice;
    QuickSearchCriteria[WhichCriteria].MaxWage = SavedSearchCriteria.SearchCriteria[store].MaxWage;
    QuickSearchCriteria[WhichCriteria].MinKeeping = SavedSearchCriteria.SearchCriteria[store].MinKeeping;
    QuickSearchCriteria[WhichCriteria].MinHeading = SavedSearchCriteria.SearchCriteria[store].MinHeading;
    QuickSearchCriteria[WhichCriteria].MinTackling = SavedSearchCriteria.SearchCriteria[store].MinTackling;
    QuickSearchCriteria[WhichCriteria].MinPassing = SavedSearchCriteria.SearchCriteria[store].MinPassing;
    QuickSearchCriteria[WhichCriteria].MinShooting = SavedSearchCriteria.SearchCriteria[store].MinShooting;
    QuickSearchCriteria[WhichCriteria].MinDribbling = SavedSearchCriteria.SearchCriteria[store].MinDribbling;
    QuickSearchCriteria[WhichCriteria].MinControl = SavedSearchCriteria.SearchCriteria[store].MinControl;
    QuickSearchCriteria[WhichCriteria].MinDeadball = SavedSearchCriteria.SearchCriteria[store].MinDeadball;
    QuickSearchCriteria[WhichCriteria].MinPace = SavedSearchCriteria.SearchCriteria[store].MinPace;
    QuickSearchCriteria[WhichCriteria].MinAgility = SavedSearchCriteria.SearchCriteria[store].MinAgility;
    QuickSearchCriteria[WhichCriteria].MinPower = SavedSearchCriteria.SearchCriteria[store].MinPower;
    QuickSearchCriteria[WhichCriteria].MinStamina = SavedSearchCriteria.SearchCriteria[store].MinStamina;
    QuickSearchCriteria[WhichCriteria].MinVision = SavedSearchCriteria.SearchCriteria[store].MinVision;
    QuickSearchCriteria[WhichCriteria].MinComposure = SavedSearchCriteria.SearchCriteria[store].MinComposure;
    QuickSearchCriteria[WhichCriteria].MinAggression = SavedSearchCriteria.SearchCriteria[store].MinAggression;
    QuickSearchCriteria[WhichCriteria].MinSpirit = SavedSearchCriteria.SearchCriteria[store].MinSpirit;
    QuickSearchCriteria[WhichCriteria].MinInteligence = SavedSearchCriteria.SearchCriteria[store].MinInteligence;
    QuickSearchCriteria[WhichCriteria].MinLeadership = SavedSearchCriteria.SearchCriteria[store].MinLeadership;
    QuickSearchCriteria[WhichCriteria].PriKeeping = SavedSearchCriteria.SearchCriteria[store].PriKeeping;
    QuickSearchCriteria[WhichCriteria].PriHeading = SavedSearchCriteria.SearchCriteria[store].PriHeading;
    QuickSearchCriteria[WhichCriteria].PriTackling = SavedSearchCriteria.SearchCriteria[store].PriTackling;
    QuickSearchCriteria[WhichCriteria].PriPassing = SavedSearchCriteria.SearchCriteria[store].PriPassing;
    QuickSearchCriteria[WhichCriteria].PriShooting = SavedSearchCriteria.SearchCriteria[store].PriShooting;
    QuickSearchCriteria[WhichCriteria].PriDribbling = SavedSearchCriteria.SearchCriteria[store].PriDribbling;
    QuickSearchCriteria[WhichCriteria].PriControl = SavedSearchCriteria.SearchCriteria[store].PriControl;
    QuickSearchCriteria[WhichCriteria].PriDeadball = SavedSearchCriteria.SearchCriteria[store].PriDeadball;
    QuickSearchCriteria[WhichCriteria].PriPace = SavedSearchCriteria.SearchCriteria[store].PriPace;
    QuickSearchCriteria[WhichCriteria].PriAgility = SavedSearchCriteria.SearchCriteria[store].PriAgility;
    QuickSearchCriteria[WhichCriteria].PriPower = SavedSearchCriteria.SearchCriteria[store].PriPower;
    QuickSearchCriteria[WhichCriteria].PriStamina = SavedSearchCriteria.SearchCriteria[store].PriStamina;
    QuickSearchCriteria[WhichCriteria].PriVision = SavedSearchCriteria.SearchCriteria[store].PriVision;
    QuickSearchCriteria[WhichCriteria].PriComposure = SavedSearchCriteria.SearchCriteria[store].PriComposure;
    QuickSearchCriteria[WhichCriteria].PriAggression = SavedSearchCriteria.SearchCriteria[store].PriAggression;
    QuickSearchCriteria[WhichCriteria].PriSpirit = SavedSearchCriteria.SearchCriteria[store].PriSpirit;
    QuickSearchCriteria[WhichCriteria].PriInteligence = SavedSearchCriteria.SearchCriteria[store].PriInteligence;
    QuickSearchCriteria[WhichCriteria].PriLeadership = SavedSearchCriteria.SearchCriteria[store].PriLeadership;
    QuickSearchCriteria[WhichCriteria].FirstTeam = SavedSearchCriteria.SearchCriteria[store].FirstTeam;
    QuickSearchCriteria[WhichCriteria].ReserveTeam = SavedSearchCriteria.SearchCriteria[store].ReserveTeam;
    QuickSearchCriteria[WhichCriteria].YouthSquad = SavedSearchCriteria.SearchCriteria[store].YouthSquad;
    QuickSearchCriteria[WhichCriteria].SearchSortFlag = SavedSearchCriteria.SearchCriteria[store].SearchSortFlag;
}

/*
================
HesStatsAreGoodEnough

TRUE if Player meets every non-zero minimum stat filter in sc
================
*/
bool HesStatsAreGoodEnough(SearchCriteriaT *sc, short Player)
{
    if (sc->MinKeeping && PMW_GetStat(Player, STAT_KEEPING, 0) < sc->MinKeeping) {
        return FALSE;
    }
    if (sc->MinHeading && PMW_GetStat(Player, STAT_HEADING, 0) < sc->MinHeading) {
        return FALSE;
    }
    if (sc->MinTackling && PMW_GetStat(Player, STAT_TACKLING, 0) < sc->MinTackling) {
        return FALSE;
    }
    if (sc->MinPassing && PMW_GetStat(Player, STAT_PASSING, 0) < sc->MinPassing) {
        return FALSE;
    }
    if (sc->MinShooting && PMW_GetStat(Player, STAT_SHOOTING, 0) < sc->MinShooting) {
        return FALSE;
    }
    if (sc->MinDribbling && PMW_GetStat(Player, STAT_DRIBBLING, 0) < sc->MinDribbling) {
        return FALSE;
    }
    if (sc->MinControl && PMW_GetStat(Player, STAT_CONTROL, 0) < sc->MinControl) {
        return FALSE;
    }
    if (sc->MinDeadball && PMW_GetStat(Player, STAT_DEADBALL, 0) < sc->MinDeadball) {
        return FALSE;
    }
    if (sc->MinPace && PMW_GetStat(Player, STAT_PACE, 0) < sc->MinPace) {
        return FALSE;
    }
    if (sc->MinAgility && PMW_GetStat(Player, STAT_AGILITY, 0) < sc->MinAgility) {
        return FALSE;
    }
    if (sc->MinPower && PMW_GetStat(Player, STAT_POWER, 0) < sc->MinPower) {
        return FALSE;
    }
    if (sc->MinStamina && PMW_GetStat(Player, STAT_STAMINA, 0) < sc->MinStamina) {
        return FALSE;
    }
    if (sc->MinVision && PMW_GetStat(Player, STAT_VISION, 0) < sc->MinVision) {
        return FALSE;
    }
    if (sc->MinComposure && PMW_GetStat(Player, STAT_COMPOSURE, 0) < sc->MinComposure) {
        return FALSE;
    }
    if (sc->MinAggression && PMW_GetStat(Player, STAT_AGGRESSION, 0) < sc->MinAggression) {
        return FALSE;
    }
    if (sc->MinSpirit && PMW_GetStat(Player, STAT_SPIRIT, 0) < sc->MinSpirit) {
        return FALSE;
    }
    if (sc->MinInteligence && PMW_GetStat(Player, STAT_INTELLIGENCE, 0) < sc->MinInteligence) {
        return FALSE;
    }
    if (sc->MinLeadership && PMW_GetStat(Player, STAT_LEADERSHIP, 0) < sc->MinLeadership) {
        return FALSE;
    }
    return TRUE;
}

/*
================
SetStatValue

Sets the minimum filter or priority weight in Criteria for the Stat-th skill of NewOrder[], according to MinFilterViewing
================
*/
void SetStatValue(short Value, short Stat, SearchCriteriaT *Criteria, bool MinFilterViewing)
{
    switch (NewOrder[Stat]) {
    case 41:
        if (MinFilterViewing == TRUE) {
            Criteria->MinKeeping = Value;
        } else {
            Criteria->PriKeeping = Value;
        }
        break;
    case 42:
        if (MinFilterViewing == TRUE) {
            Criteria->MinHeading = Value;
        } else {
            Criteria->PriHeading = Value;
        }
        break;
    case 43:
        if (MinFilterViewing == TRUE) {
            Criteria->MinTackling = Value;
        } else {
            Criteria->PriTackling = Value;
        }
        break;
    case 44:
        if (MinFilterViewing == TRUE) {
            Criteria->MinPassing = Value;
        } else {
            Criteria->PriPassing = Value;
        }
        break;
    case 45:
        if (MinFilterViewing == TRUE) {
            Criteria->MinShooting = Value;
        } else {
            Criteria->PriShooting = Value;
        }
        break;
    case 46:
        if (MinFilterViewing == TRUE) {
            Criteria->MinDribbling = Value;
        } else {
            Criteria->PriDribbling = Value;
        }
        break;
    case 47:
        if (MinFilterViewing == TRUE) {
            Criteria->MinControl = Value;
        } else {
            Criteria->PriControl = Value;
        }
        break;
    case 48:
        if (MinFilterViewing == TRUE) {
            Criteria->MinDeadball = Value;
        } else {
            Criteria->PriDeadball = Value;
        }
        break;
    case 49:
        if (MinFilterViewing == TRUE) {
            Criteria->MinPace = Value;
        } else {
            Criteria->PriPace = Value;
        }
        break;
    case 50:
        if (MinFilterViewing == TRUE) {
            Criteria->MinAgility = Value;
        } else {
            Criteria->PriAgility = Value;
        }
        break;
    case 51:
        if (MinFilterViewing == TRUE) {
            Criteria->MinPower = Value;
        } else {
            Criteria->PriPower = Value;
        }
        break;
    case 52:
        if (MinFilterViewing == TRUE) {
            Criteria->MinStamina = Value;
        } else {
            Criteria->PriStamina = Value;
        }
        break;
    case 54:
        if (MinFilterViewing == TRUE) {
            Criteria->MinVision = Value;
        } else {
            Criteria->PriVision = Value;
        }
        break;
    case 55:
        if (MinFilterViewing == TRUE) {
            Criteria->MinComposure = Value;
        } else {
            Criteria->PriComposure = Value;
        }
        break;
    case 56:
        if (MinFilterViewing == TRUE) {
            Criteria->MinAggression = Value;
        } else {
            Criteria->PriAggression = Value;
        }
        break;
    case 833:
        if (MinFilterViewing == TRUE) {
            Criteria->MinSpirit = Value;
        } else {
            Criteria->PriSpirit = Value;
        }
        break;
    case 57:
        if (MinFilterViewing == TRUE) {
            Criteria->MinInteligence = Value;
        } else {
            Criteria->PriInteligence = Value;
        }
        break;
    case 58:
        if (MinFilterViewing == TRUE) {
            Criteria->MinLeadership = Value;
        } else {
            Criteria->PriLeadership = Value;
        }
        break;
    }
}

/*
================
ReturnWhereFromCountry

The part of the world that Nationality belongs to: 6 for the country that the player manages, 0 to 4 for the countries listed here, 5 for all others
================
*/
short ReturnWhereFromCountry(short Nationality)
{
    short Continent = -1;

    switch (Nationality) {
    case 32:
    case 35:
    case 37:
    case 41:
    case 42:
    case 43:
    case 50:
    case 52:
    case 57:
    case 60:
    case 64:
    case 66:
    case 67:
    case 72:
    case 79:
    case 82:
    case 83:
    case 91:
    case 92:
    case 93:
    case 96:
    case 97:
        Continent = 0;
        break;
    case 34:
    case 44:
    case 47:
    case 51:
    case 54:
    case 55:
    case 59:
    case 74:
        Continent = 2;
        break;
    case 39:
    case 48:
    case 53:
    case 56:
    case 58:
    case 81:
    case 87:
    case 88:
    case 94:
    case 95:
    case 98:
        Continent = 1;
        break;
    case 36:
    case 38:
    case 61:
    case 68:
    case 70:
    case 71:
    case 75:
    case 76:
    case 78:
    case 99:
        Continent = 4;
        break;
    case 45:
    case 46:
    case 62:
    case 63:
    case 85:
        Continent = 3;
        break;
    }
    if (PMW_GetNationBase() == Nationality) {
        return 6;
    } else if (Continent == -1) {
        return 5;
    }
    return Continent;
}

/*
================
ClearCriteria

Sets Criteria to what a search begins with: goalkeepers from 16 to 40, of all six divisions, for up to 10,000,000. Europe is left out and keeps the
value that it has.
================
*/
void ClearCriteria(SearchCriteriaT *Criteria)
{
    Criteria->GKeeper = TRUE;
    Criteria->Defender = FALSE;
    Criteria->Midfield = FALSE;
    Criteria->Forward = FALSE;

    Criteria->Left = FALSE;
    Criteria->Right = FALSE;
    Criteria->Centre = FALSE;
    Criteria->AllSides = FALSE;
    Criteria->BothSides = FALSE;
    Criteria->AnySide = TRUE;

    Criteria->MinAge = 16;
    Criteria->MaxAge = 40;

    Criteria->TransListed = FALSE;
    Criteria->LoanListed = FALSE;
    Criteria->Unsettled = FALSE;
    Criteria->ContExpiring = FALSE;
    Criteria->FreeAgent = FALSE;
    Criteria->AnyAgent = TRUE;

    Criteria->MinKeeping = 0;
    Criteria->MinHeading = 0;
    Criteria->MinTackling = 0;
    Criteria->MinPassing = 0;
    Criteria->MinShooting = 0;
    Criteria->MinDribbling = 0;
    Criteria->MinControl = 0;
    Criteria->MinDeadball = 0;
    Criteria->MinPace = 0;
    Criteria->MinAgility = 0;
    Criteria->MinPower = 0;
    Criteria->MinStamina = 0;
    Criteria->MinVision = 0;
    Criteria->MinComposure = 0;
    Criteria->MinAggression = 0;
    Criteria->MinSpirit = 0;
    Criteria->MinInteligence = 0;
    Criteria->MinLeadership = 0;

    Criteria->PriKeeping = 0;
    Criteria->PriHeading = 0;
    Criteria->PriTackling = 0;
    Criteria->PriPassing = 0;
    Criteria->PriShooting = 0;
    Criteria->PriDribbling = 0;
    Criteria->PriControl = 0;
    Criteria->PriDeadball = 0;
    Criteria->PriPace = 0;
    Criteria->PriAgility = 0;
    Criteria->PriPower = 0;
    Criteria->PriStamina = 0;
    Criteria->PriVision = 0;
    Criteria->PriComposure = 0;
    Criteria->PriAggression = 0;
    Criteria->PriSpirit = 0;
    Criteria->PriInteligence = 0;
    Criteria->PriLeadership = 0;

    Criteria->MaxPrice = 10000000;
    Criteria->MaxWage = 50000;
    Criteria->IncludeShortList = FALSE;
    Criteria->IncludeYourSqaud = FALSE;
    Criteria->IncludeSameType = FALSE;
    Criteria->Domestic = TRUE;
    Criteria->Division[0] = TRUE;
    Criteria->Division[1] = TRUE;
    Criteria->Division[2] = TRUE;
    Criteria->Division[3] = TRUE;
    Criteria->Division[4] = TRUE;
    Criteria->Division[5] = TRUE;

    Criteria->FirstTeam = TRUE;
    Criteria->ReserveTeam = TRUE;
    Criteria->YouthSquad = TRUE;

    Criteria->SearchSortFlag = 0;
}

/*
================
ClearSavedCriteria

Marks the 16 places for saved searches as empty and gives them their names. The settings are those of ClearCriteria(), but for players of all
positions, for up to 1,000,000; Europe is left out here as well.
================
*/
void ClearSavedCriteria(void)
{
    short Index;

    for (Index = 0; Index < 16; Index++) {
        SavedSearchCriteria.IfTheresASave[Index] = FALSE;
        sprintf(SavedSearchCriteria.StoreName[Index], "%s", GetTextAddr(2675 + Index));
        SavedSearchCriteria.SearchCriteria[Index].GKeeper = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Defender = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Midfield = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Forward = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Left = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].Right = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].Centre = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].AllSides = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].BothSides = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].AnySide = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].MinAge = 16;
        SavedSearchCriteria.SearchCriteria[Index].MaxAge = 40;
        SavedSearchCriteria.SearchCriteria[Index].TransListed = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].LoanListed = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].Unsettled = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].ContExpiring = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].FreeAgent = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].AnyAgent = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].IncludeShortList = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].IncludeSameType = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].IncludeYourSqaud = FALSE;
        SavedSearchCriteria.SearchCriteria[Index].Domestic = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[0] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[1] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[2] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[3] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[4] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[5] = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].Division[6] = TRUE;    // BUG: Division has 6 entries; this is an unused byte
        SavedSearchCriteria.SearchCriteria[Index].MaxPrice = 1000000;
        SavedSearchCriteria.SearchCriteria[Index].MaxWage = 10000;
        SavedSearchCriteria.SearchCriteria[Index].MinKeeping = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinHeading = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinTackling = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinPassing = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinShooting = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinDribbling = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinControl = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinDeadball = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinPace = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinAgility = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinPower = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinStamina = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinVision = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinComposure = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinAggression = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinSpirit = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinInteligence = 0;
        SavedSearchCriteria.SearchCriteria[Index].MinLeadership = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriKeeping = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriHeading = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriTackling = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriPassing = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriShooting = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriDribbling = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriControl = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriDeadball = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriPace = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriAgility = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriPower = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriStamina = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriVision = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriComposure = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriAggression = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriSpirit = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriInteligence = 0;
        SavedSearchCriteria.SearchCriteria[Index].PriLeadership = 0;
        SavedSearchCriteria.SearchCriteria[Index].FirstTeam = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].ReserveTeam = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].YouthSquad = TRUE;
        SavedSearchCriteria.SearchCriteria[Index].SearchSortFlag = 0;
    }
}
