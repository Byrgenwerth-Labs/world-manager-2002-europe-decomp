// sort.c -- sorts lists of players by up to four of their values

#include "common.h"

int (*SortFuncTable[])() = {
    SortPlayerByNumber, SortPlayerByValue, SortPlayerByAge, SortPlayerByPriceQuick, SortPlayerByPrice,
    SortPlayerByPosition, SortPlayerByKeeping, SortPlayerByHeading, SortPlayerByTackling, SortPlayerByPassing,
    SortPlayerByShooting, SortPlayerByDribbling, SortPlayerByControl, SortPlayerByDeadball, SortPlayerByPace,
    SortPlayerByAgility, SortPlayerByPower, SortPlayerByStamina, SortPlayerByResilience, SortPlayerByVision,
    SortPlayerByComposure, SortPlayerByAggression, SortPlayerByIntelligence, SortPlayerByLeadership,
    SortPlayerBySpirit, SortPlayerByShirt, SortPlayerByClub, SortPlayerByWage, SortPlayerByContract,
    SortPlayerByAvgPerform, SortPlayerByApperance, SortPlayerByGoals, SortPlayerByMorale, SortPlayerByFit,
    SortPlayerByFat, SortPlayerByDisPoints, SortPlayerByExperience, SortPlayerByLastPer, SortByNothing
};
short SortByList[4];
static long *Value;
static short NumberOfSorts;

/*
================
SortPlayerByClub

By the number of the club, the lowest first
================
*/
int SortPlayerByClub(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetClub(d1);
    data2 = PMW_GetClub(d2);
    if (data1 > data2) {
        return 1;
    } else if (data1 < data2) {
        return -1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByWage
================
*/
int SortPlayerByWage(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetWage(d1);
    data2 = PMW_GetWage(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByContract
================
*/
int SortPlayerByContract(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetContract(d1);
    data2 = PMW_GetContract(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPosition

From the goalkeepers to the forwards
================
*/
int SortPlayerByPosition(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPositionType(d1);
    data2 = PMW_GetPositionType(d2);
    if (data1 > data2) {
        return 1;
    } else if (data1 < data2) {
        return -1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByKeeping
================
*/
int SortPlayerByKeeping(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_KEEPING);
    data2 = PMW_GetAbilityStat(d2, STAT_KEEPING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByHeading
================
*/
int SortPlayerByHeading(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_HEADING);
    data2 = PMW_GetAbilityStat(d2, STAT_HEADING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByTackling
================
*/
int SortPlayerByTackling(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_TACKLING);
    data2 = PMW_GetAbilityStat(d2, STAT_TACKLING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPassing
================
*/
int SortPlayerByPassing(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_PASSING);
    data2 = PMW_GetAbilityStat(d2, STAT_PASSING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByShooting
================
*/
int SortPlayerByShooting(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_SHOOTING);
    data2 = PMW_GetAbilityStat(d2, STAT_SHOOTING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByDribbling
================
*/
int SortPlayerByDribbling(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_DRIBBLING);
    data2 = PMW_GetAbilityStat(d2, STAT_DRIBBLING);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByControl
================
*/
int SortPlayerByControl(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_CONTROL);
    data2 = PMW_GetAbilityStat(d2, STAT_CONTROL);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByDeadball
================
*/
int SortPlayerByDeadball(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetAbilityStat(d1, STAT_DEADBALL);
    data2 = PMW_GetAbilityStat(d2, STAT_DEADBALL);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPace
================
*/
int SortPlayerByPace(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_PACE);
    data2 = PMW_GetPhysicalStat(d2, STAT_PACE);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByAgility
================
*/
int SortPlayerByAgility(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_AGILITY);
    data2 = PMW_GetPhysicalStat(d2, STAT_AGILITY);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPower
================
*/
int SortPlayerByPower(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_POWER);
    data2 = PMW_GetPhysicalStat(d2, STAT_POWER);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByStamina
================
*/
int SortPlayerByStamina(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_STAMINA);
    data2 = PMW_GetPhysicalStat(d2, STAT_STAMINA);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByResilience
================
*/
int SortPlayerByResilience(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_RESILIENCE);
    data2 = PMW_GetPhysicalStat(d2, STAT_RESILIENCE);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByVision
================
*/
int SortPlayerByVision(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_VISION);
    data2 = PMW_GetPhysicalStat(d2, STAT_VISION);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByComposure
================
*/
int SortPlayerByComposure(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPhysicalStat(d1, STAT_COMPOSURE);
    data2 = PMW_GetPhysicalStat(d2, STAT_COMPOSURE);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByAggression
================
*/
int SortPlayerByAggression(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPersonalityStat(d1, STAT_AGGRESSION);
    data2 = PMW_GetPersonalityStat(d2, STAT_AGGRESSION);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByIntelligence
================
*/
int SortPlayerByIntelligence(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPersonalityStat(d1, STAT_INTELLIGENCE);
    data2 = PMW_GetPersonalityStat(d2, STAT_INTELLIGENCE);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByLeadership
================
*/
int SortPlayerByLeadership(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPersonalityStat(d1, STAT_LEADERSHIP);
    data2 = PMW_GetPersonalityStat(d2, STAT_LEADERSHIP);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
InitSortProcedure

Counts the entries of SortByList[] up to the last one that is used
================
*/
short InitSortProcedure(void)
{
    NumberOfSorts = 4;
    while (NumberOfSorts > 0 && SortByList[NumberOfSorts - 1] == SORT_NONE) {
        NumberOfSorts--;
    }
    return NumberOfSorts;
}

/*
================
SortProcedure

Compares two players for qsort(): by the first value of SortByList[] in which they differ
================
*/
int SortProcedure(void *d1, void *d2)
{
    short ret;
    short i;

    i = 0;
    ret = 0;
    while (ret == 0 && i < NumberOfSorts) {
        ret = (*SortFuncTable[SortByList[i]])(*(short *) d1, *(short *) d2);
        i++;
    }
    return ret;
}

/*
================
SortByNothing
================
*/
int SortByNothing(short p1, short p2)
{
    return 0;
}

/*
================
SortPlayerByNumber
================
*/
int SortPlayerByNumber(short p1, short p2)
{
    if (p1 > p2) {
        return -1;
    } else if (p1 < p2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByAge

The oldest first
================
*/
int SortPlayerByAge(short p1, short p2)
{
    short age1;
    short age2;

    age1 = PMW_GetAge(p1);
    age2 = PMW_GetAge(p2);
    if (age1 > age2) {
        return -1;
    } else if (age1 < age2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPrice
================
*/
int SortPlayerByPrice(short p1, short p2)
{
    long price1;
    long price2;

    price1 = PMW_FindRealValuationByCalculation(p1);
    price2 = PMW_FindRealValuationByCalculation(p2);
    if (price1 > price2) {
        return -1;
    } else if (price1 < price2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByShirt

The lowest number first. A player without a number, or on loan from another club, counts as 200.
================
*/
int SortPlayerByShirt(short p1, short p2)
{
    short shirt1;
    short shirt2;

    if (PMW_GetOnLoan(p1) == 1 && PMW_GetClub(p1) != ViewSquad) {
        shirt1 = 200;
    } else {
        shirt1 = PMW_GetShirtNo(p1);
    }
    if (PMW_GetOnLoan(p2) == 1 && PMW_GetClub(p2) != ViewSquad) {
        shirt2 = 200;
    } else {
        shirt2 = PMW_GetShirtNo(p2);
    }
    if (shirt1 == 0) {
        shirt1 = 200;
    }
    if (shirt2 == 0) {
        shirt2 = 200;
    }
    if (shirt1 > shirt2) {
        return 1;
    } else if (shirt1 < shirt2) {
        return -1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByAvgPerform
================
*/
int SortPlayerByAvgPerform(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetPerformance(d1);
    data2 = PMW_GetPerformance(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByApperance

By the matches they have played
================
*/
int SortPlayerByApperance(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetApps(d1);
    data2 = PMW_GetApps(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByGoals

Goalkeepers come last
================
*/
int SortPlayerByGoals(short d1, short d2)
{
    short data1;
    short data2;

    if (PMW_GetPositionType(d1) == PTYPE_KPR) {
        data1 = -1;
    } else {
        data1 = PMW_GetGoals(d1);
    }
    if (PMW_GetPositionType(d2) == PTYPE_KPR) {
        data2 = -1;
    } else {
        data2 = PMW_GetGoals(d2);
    }
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByMorale
================
*/
int SortPlayerByMorale(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetMorale(d1);
    data2 = PMW_GetMorale(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByFit
================
*/
int SortPlayerByFit(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetFitness(d1);
    data2 = PMW_GetFitness(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByFat

The most tired player first
================
*/
int SortPlayerByFat(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetFatigue(d1);
    data2 = PMW_GetFatigue(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByDisPoints

The player with the most disciplinary points first
================
*/
int SortPlayerByDisPoints(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetDisPoints(d1);
    data2 = PMW_GetDisPoints(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByExperience
================
*/
int SortPlayerByExperience(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetExperience(d1);
    data2 = PMW_GetExperience(d2);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByLastPer

By how well they played in the manager's last match. Who wasn't in it comes last.
================
*/
int SortPlayerByLastPer(short d1, short d2)
{
    short data1;
    short data2;
    short tempplayer;
    short loop;
    short t;

    tempplayer = -1;
    for (loop = 0; loop < 16; loop++) {
        if (d1 == LastHumanGamePlayerStats[loop].Number) {
            tempplayer = loop;
        }
    }
    if (tempplayer >= 0) {
        t = LastHumanGamePlayerStats[tempplayer].Stats.Performance;
    } else {
        t = -1;
    }
    if (t <= 0) {
        t = -1;
    }
    data1 = t;

    tempplayer = -1;
    for (loop = 0; loop < 16; loop++) {
        if (d2 == LastHumanGamePlayerStats[loop].Number) {
            tempplayer = loop;
        }
    }
    if (tempplayer >= 0) {
        t = LastHumanGamePlayerStats[tempplayer].Stats.Performance;
    } else {
        t = -1;
    }
    if (t <= 0) {
        t = -1;
    }
    data2 = t;

    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
ClearSortList
================
*/
void ClearSortList(void)
{
    short i;

    for (i = 0; i < 4; i++) {
        SortByList[i] = SORT_NONE;
    }
}

/*
================
AddToSortList

Adds one of SORT_... to the values that players are sorted by. FALSE if it is there already or all four places are taken.
================
*/
bool AddToSortList(short Sort)
{
    short i;
    short freeplace;

    if (Sort == SORT_NONE) {
        return TRUE;
    }
    freeplace = -1;
    for (i = 0; i < 4; i++) {
        if (SortByList[i] == SORT_NONE && freeplace == -1) {
            freeplace = i;
        }
        if (SortByList[i] == Sort) {
            return FALSE;
        }
    }
    if (freeplace == -1) {
        return FALSE;
    }
    SortByList[freeplace] = Sort;
    return TRUE;
}

/*
================
RemoveFromSortList

FALSE if it isn't in the list
================
*/
bool RemoveFromSortList(short Sort)
{
    short i;

    for (i = 0; i < 4; i++) {
        if (SortByList[i] == Sort) {
            SortByList[i] = SORT_NONE;
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
SetAllSortListPSX

Sets what SortProcedure() sorts players by: first by Sort1, equal ones by Sort2 and so on. SORT_NONE leaves a place free.
================
*/
bool SetAllSortListPSX(short Sort1, short Sort2, short Sort3, short Sort4)
{
    ClearSortList();
    if (AddToSortList(Sort1) && AddToSortList(Sort2) && AddToSortList(Sort3) && AddToSortList(Sort4)) {
        InitSortProcedure();
        return TRUE;
    } else {
        return FALSE;
    }
}

/*
================
SortPlayerBySpirit
================
*/
int SortPlayerBySpirit(short d1, short d2)
{
    short data1;
    short data2;

    data1 = PMW_GetStat(d1, STAT_SPIRIT, 0);
    data2 = PMW_GetStat(d2, STAT_SPIRIT, 0);
    if (data1 > data2) {
        return -1;
    } else if (data1 < data2) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByPriceQuick

The price is always 0, so all players are equal
================
*/
int SortPlayerByPriceQuick(short p1, short p2)
{
    if (PMW_FindRealValuation(p1) > PMW_FindRealValuation(p2)) {
        return -1;
    } else if (PMW_FindRealValuation(p1) < PMW_FindRealValuation(p2)) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
SortPlayerByValue

For SORT_VALUE, which can't work: nothing sets Value
================
*/
int SortPlayerByValue(short p1, short p2)
{
    if (Value[p1] > Value[p2]) {
        return -1;
    } else if (Value[p1] < Value[p2]) {
        return 1;
    } else {
        return 0;
    }
}
