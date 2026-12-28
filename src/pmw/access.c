// access.c -- the ways to the data of the manager game: players, clubs, loans, bids and fixtures
// The rest of the game reads and changes PlayerInfo[], TeamInfo[], FixtureInfo[] and their like through these functions. The game stems from one
// about clubs: what a national team doesn't need (wages, contracts, transfers, coaches, stands, records) is still asked for, but the answer is always
// the same.

#include "common.h"

extern short DayNo;
short InitialA;
short InitialB;
short InitialC;
short InitialD;
short InitialE;
short InitialF;
short InitialG;
short InitialH;

/*
================
GetPlayerRating

How good a player is in his own position: the sum of the two stats that count most there, 50 taken away, a third more, and 50 added
================
*/
short GetPlayerRating(short Player)
{
    short temp = 0;

    switch (GetRealPosition(Player)) {
    case POSITION_KEEPER:
        temp = GetAbilityStat(Player, STAT_KEEPING);
        temp += GetPhysicalStat(Player, STAT_AGILITY);
        break;
    case 1:
        temp = GetAbilityStat(Player, STAT_TACKLING);
        temp += GetPhysicalStat(Player, STAT_PACE);
        break;
    case 4:
        temp = GetAbilityStat(Player, STAT_TACKLING);
        temp += GetPhysicalStat(Player, STAT_POWER);
        break;
    case 2:
        temp = GetAbilityStat(Player, STAT_TACKLING);
        temp += GetAbilityStat(Player, STAT_HEADING);
        break;
    case 3:
        temp = GetAbilityStat(Player, STAT_TACKLING);
        temp += GetPhysicalStat(Player, STAT_PACE);
        break;
    case 5:
        temp = GetAbilityStat(Player, STAT_PASSING);
        temp += GetAbilityStat(Player, STAT_TACKLING);
        break;
    case 6:
        temp = GetAbilityStat(Player, STAT_TACKLING);
        temp += GetPhysicalStat(Player, STAT_POWER);
        break;
    case 7:
        temp = GetAbilityStat(Player, STAT_PASSING);
        temp += GetPhysicalStat(Player, STAT_VISION);
        break;
    case 9:
        temp = GetAbilityStat(Player, STAT_DRIBBLING);
        temp += GetPhysicalStat(Player, STAT_PACE);
        break;
    case 8:
        temp = GetAbilityStat(Player, STAT_SHOOTING);
        temp += GetAbilityStat(Player, STAT_PASSING);
        break;
    case 10:
        temp = GetAbilityStat(Player, STAT_SHOOTING);
        temp += GetAbilityStat(Player, STAT_HEADING);
        break;
    case 11:
        temp = GetAbilityStat(Player, STAT_SHOOTING);
        temp += GetPhysicalStat(Player, STAT_POWER);
        break;
    case 12:
        temp = GetAbilityStat(Player, STAT_SHOOTING);
        temp += GetPhysicalStat(Player, STAT_AGILITY);
        break;
    }
    temp -= 50;
    temp = temp * 133 / 100;
    temp += 50;
    return temp;
}

/*
================
GetConfidence

Always 0. The number of the player is only checked.
================
*/
short GetConfidence(short Player)
{
    if (Player < 0) {
        DebugEscape();
    }
    return 0;
}

/*
================
GetMatchFitness

Always 0. The number of the player is only checked.
================
*/
short GetMatchFitness(short Player)
{
    if (Player < 0) {
        DebugEscape();
    }
    return 0;
}

/*
================
GetClause3

Always 0. The number of the player is only checked.
================
*/
short GetClause3(short Player)
{
    if (Player < 0) {
        DebugEscape();
    }
    if (Player < ACTIVE_PLAYERS) {
        return 0;
    }
    printf("Trying to get Clause3 of neg player : '%d'\n", Player);
    return 0;
}

/*
================
GetClause8

Always 0. The number of the player is only checked.
================
*/
short GetClause8(short Player)
{
    if (Player < 0) {
        DebugEscape();
    }
    return 0;
}

/*
================
SetClause3

Only checks what it is given; nothing is stored
================
*/
void SetClause3(short Player, short Value)
{
    if (Player < 0) {
        DebugEscape();
    }
    if (Value > 1) {
        printf("Trying excessive clause3 with player: '%d,%d'\n", Value, Player);
        Value = 1;
    }
}

/*
================
SetClause8

Only checks what it is given; nothing is stored
================
*/
void SetClause8(short Player, short Value)
{
    if (Player < 0) {
        DebugEscape();
    }
    if (Value > 1) {
        printf("Trying excessive clause8 with player: '%d,%d'\n", Value, Player);
        Value = 1;
    }
}

/*
================
GetIntSquad

If a player belongs to the squad of his national team
================
*/
short GetIntSquad(short Player)
{
    if (Player < 0 || Player >= ACTIVE_PLAYERS) {
        printf("Trying to get IntSquad : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerInfo[Player].IntSquad;
}

/*
================
SetIntSquad
================
*/
void SetIntSquad(short Player, short Value)
{
    if (Player < 0 || Player >= ACTIVE_PLAYERS) {
        printf("Trying to set IntSquad : '%d'\n", Player);
        DebugEscape();
    }
    PlayerInfo[Player].IntSquad = Value;
}

/*
================
GetAbilityStat

What a player can do at present, 0 to 100: StatType is one of STAT_KEEPING to STAT_DEADBALL. His talent grows with his training, along the curve that
he has for his position.
================
*/
short GetAbilityStat(short Player, short StatType)
{
    short stat;
    short curve;
    short bonus = 0;    // our name

    if (Player < 0) {
        printf("Trying to get Ability stat of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Ability stat of non existent player : '%d,%d'\n", Player, StatType);
        printf("ALL_PLAYERS_TOTAL = %d\n", ALL_PLAYERS_TOTAL);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_KEEPING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Keeping[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Keeping;
        break;
    case STAT_HEADING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Heading[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Heading;
        break;
    case STAT_TACKLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Tackling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Tackling;
        break;
    case STAT_PASSING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Passing[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Passing;
        break;
    case STAT_SHOOTING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Shooting[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Shooting;
        break;
    case STAT_DRIBBLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Dribbling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Dribbling;
        break;
    case STAT_CONTROL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Control[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Control;
        break;
    case STAT_DEADBALL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Deadball[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Deadball;
        break;
    default:
        printf("Accessing as ability: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    stat += CalculateAbilityCurve(curve, GetTraining(Player) / 2);
    stat += bonus;    // guess: that something was added here. It is always 0
    if (stat < 0) {
        stat = 0;
    }
    if (stat > 100) {
        return 100;
    }
    return stat;
}

/*
================
GetPhysicalStat

What a player's body and mind give at present, 0 to 100: StatType is one of STAT_PACE to STAT_COMPOSURE. His age takes something away, but only a
quarter of that from resilience and composure and from what his position lives on.
================
*/
short GetPhysicalStat(short Player, short StatType)
{
    short stat;
    short curve;
    short bonus = 0;    // our name

    // guess: `% 250` was meant, the number of the curves. This way only 64 of them are ever used
    curve = (GetInitial(Player) + GetPersonalityStats(Player)) & 249;
    if (Player < 0) {
        printf("Trying to get Physical stat of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Physical stat of non existent player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_PACE:
        curve = AbilityCurve[curve].Keeping[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Pace;
        break;
    case STAT_AGILITY:
        curve = AbilityCurve[curve].Heading[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Agility;
        break;
    case STAT_POWER:
        curve = AbilityCurve[curve].Passing[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Power;
        break;
    case STAT_STAMINA:
        curve = AbilityCurve[curve].Tackling[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Stamina;
        break;
    case STAT_RESILIENCE:
        curve = AbilityCurve[curve].Shooting[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Resilience;
        break;
    case STAT_VISION:
        curve = AbilityCurve[curve].Dribbling[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Vision;
        break;
    case STAT_COMPOSURE:
        curve = AbilityCurve[curve].Deadball[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Composure;
        break;
    default:
        printf("Accessing as physical: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    if (StatType == STAT_RESILIENCE || StatType == STAT_COMPOSURE) {
        stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
    } else {
        switch (GetRealPosition(Player)) {
        case POSITION_KEEPER:
            if (StatType == STAT_AGILITY) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 1:
            if (StatType == STAT_PACE) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 2:
            if (StatType == STAT_PACE || StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 3:
            if (StatType == STAT_PACE || StatType == STAT_AGILITY) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 4:
            if (StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 5:
            if (StatType == STAT_VISION || StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 6:
            if (StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 7:
            if (StatType == STAT_VISION) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 8:
            if (StatType == STAT_PACE || StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 9:
            if (StatType == STAT_PACE || StatType == STAT_AGILITY) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 10:
            if (StatType == STAT_PACE || StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 11:
            if (StatType == STAT_PACE || StatType == STAT_POWER) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        case 12:
            if (StatType == STAT_PACE || StatType == STAT_POWER || StatType == STAT_AGILITY) {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player)) / 4;
            } else {
                stat -= CalculatePhysicalCurve(curve, GetAge(Player));
            }
            break;
        }
    }
    stat += bonus;    // guess: that something was added here. It is always 0
    if (stat < 0) {
        stat = 0;
    }
    if (stat > 100) {
        return 100;
    }
    return stat;
}

/*
================
GetPersonalityStat

What a player is like, 0 to 200: StatType is one of STAT_AGGRESSION to STAT_OUTLOOK. It never changes.
================
*/
short GetPersonalityStat(short Player, short StatType)
{
    short stat;
    short bonus = 0;    // our name

    if (Player < 0) {
        printf("Trying to get Personality stat of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Personality stat of non existent player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_AGGRESSION:
        stat = PersonalityStats[GetPersonalityStats(Player)].Aggression;
        break;
    case STAT_GREED:
        stat = PersonalityStats[GetPersonalityStats(Player)].Greed;
        break;
    case STAT_LOYALTY:
        stat = PersonalityStats[GetPersonalityStats(Player)].Loyalty;
        break;
    case STAT_SPIRIT:
        stat = PersonalityStats[GetPersonalityStats(Player)].Spirit;
        break;
    case STAT_INTELLIGENCE:
        stat = PersonalityStats[GetPersonalityStats(Player)].Intelligence;
        break;
    case STAT_LEADERSHIP:
        stat = PersonalityStats[GetPersonalityStats(Player)].Leadership;
        break;
    case STAT_OUTLOOK:
        stat = PersonalityStats[GetPersonalityStats(Player)].Outlook;
        break;
    default:
        printf("Accessing as personality: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    stat += bonus;    // guess: that something was added here. It is always 0
    if (stat < 0) {
        stat = 0;
    }
    if (stat > 200) {
        return 200;
    }
    return stat;
}

/*
================
GetAbilityStatPotential

What a player will be able to do after TimeSpan more years, up to 100: StatType is one of STAT_KEEPING to STAT_DEADBALL
================
*/
short GetAbilityStatPotential(short Player, short StatType, short TimeSpan)
{
    short stat;
    short curve;

    if (Player < 0) {
        printf("Trying to get Ability potential stat of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Ability potential stat of non existent player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_KEEPING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Keeping[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Keeping;
        break;
    case STAT_HEADING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Heading[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Heading;
        break;
    case STAT_TACKLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Tackling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Tackling;
        break;
    case STAT_PASSING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Passing[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Passing;
        break;
    case STAT_SHOOTING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Shooting[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Shooting;
        break;
    case STAT_DRIBBLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Dribbling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Dribbling;
        break;
    case STAT_CONTROL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Control[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Control;
        break;
    case STAT_DEADBALL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Deadball[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Deadball;
        break;
    default:
        printf("Accessing as ability: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    stat += CalculateAbilityCurve(curve, GetTraining(Player) / 2);
    stat += CalculateAbilityCurve(curve, TimeSpan * 156);
    if (stat > 100) {
        return 100;
    }
    return stat;
}

/*
================
GetPhysicalStatPotential

What will be left of a player's pace, power and so on (STAT_PACE to STAT_COMPOSURE) when he is TimeSpan years older than 16
================
*/
short GetPhysicalStatPotential(short Player, short StatType, short TimeSpan)
{
    short stat;
    short curve;
    short factor;    // our name

    // guess: `% 250` was meant, the number of the curves. This way only 64 of them are ever used
    curve = (GetInitial(Player) + GetPersonalityStats(Player)) & 249;
    if (Player < 0) {
        printf("Trying to get Physical potential of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Physical potential stat of non existent player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_PACE:
        curve = AbilityCurve[curve].Keeping[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Pace;
        break;
    case STAT_AGILITY:
        curve = AbilityCurve[curve].Heading[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Agility;
        break;
    case STAT_POWER:
        curve = AbilityCurve[curve].Passing[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Power;
        break;
    case STAT_STAMINA:
        curve = AbilityCurve[curve].Tackling[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Stamina;
        break;
    case STAT_RESILIENCE:
        curve = AbilityCurve[curve].Shooting[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Resilience;
        break;
    case STAT_VISION:
        curve = AbilityCurve[curve].Dribbling[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Vision;
        break;
    case STAT_COMPOSURE:
        curve = AbilityCurve[curve].Deadball[GetRealPosition(Player)];
        stat = PhysicalStats[GetPhysicalStats(Player)].Composure;
        break;
    default:
        printf("Accessing as physical: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    if (StatType == STAT_STAMINA) {
        factor = 250 - GetAbilityCurve(Player);
        stat -= CalculatePhysicalCurve(curve, TimeSpan) * (factor << 1) / 250;
    } else if ((StatType == STAT_AGILITY && GetRealPosition(Player) == POSITION_KEEPER) || StatType == STAT_RESILIENCE) {
        stat -= CalculatePhysicalCurve(curve, TimeSpan) / 4;
    } else {
        stat -= CalculatePhysicalCurve(curve, TimeSpan);
    }
    if (stat < 0) {
        return 0;
    }
    return stat;
}

/*
================
CalculateAbilityCurve

How much a stat has grown after so much training, along one of Curves[]: nothing until the curve's Peak is passed, then more and more slowly
================
*/
short CalculateAbilityCurve(short Curve, short Training)
{
    short x;

    x = Training * Curves[Curve].Time * 2 / 5 - Curves[Curve].Peak;
    if (x < 0) {
        return 0;
    }
    return sqrt(x);
}

/*
================
CalculatePhysicalCurve

How much a stat has lost at an age (in years above 16), along one of Curves[]: nothing until the curve's Peak is passed
================
*/
short CalculatePhysicalCurve(short Curve, short Age)
{
    short x;

    x = Age * 52 * Curves[Curve].Time / 3 - Curves[Curve].Peak;
    if (x < 0) {
        return 0;
    }
    return sqrt(x);
}

/*
================
GetLoanFromTeam

Always -1
================
*/
short GetLoanFromTeam(short Player)
{
    return -1;
}

/*
================
SetLoanFromTeam

Changes the club that has lent a player, in every loan of his
================
*/
void SetLoanFromTeam(short Player, short Value)
{
    short loan;

    for (loan = 0; loan < 200; loan++) {
        if (LoanInfo[loan].Player == Player) {
            LoanInfo[loan].LoanClub = Value;
        }
    }
}

/*
================
GetAge

A player's age in years above 16. Those of PlayerFixed[] never retire: the seasons take them from 3 to 18 and back again, and managers stay as they
are.
================
*/
short GetAge(short Player)
{
    short age;

    if (Player < 0) {
        printf("Trying to get negative player age : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player >= ACTIVE_PLAYERS) {
        if (GetPosition(Player) == POSITION_MANAGER) {
            age = PlayerFixed[Player - ACTIVE_PLAYERS].Age + 3;
        } else {
            age = ((SeasonNo + PlayerFixed[Player - ACTIVE_PLAYERS].Age) & 15) + 3;
        }
    } else {
        age = PlayerInfo[Player].Age;
    }
    return age;
}

/*
================
GetBidCount

Always 0
================
*/
short GetBidCount(short Player)
{
    return 0;
}

/*
================
GetAbilityCurve

The row of AbilityCurve[] by which a player's abilities grow. For the active players it stands in FixtureInfo[], and the lowest bit doesn't count.
================
*/
short GetAbilityCurve(short Player)
{
    if (Player < 0) {
        printf("Trying to get Ability Curve of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return FixtureInfo[Player].AbilityCurve & 0xFE;
    }
    return PlayerFixed[Player - ACTIVE_PLAYERS].AbilityCurve;
}

/*
================
GetAbilityStats

The row of AbilityStats[] that a player's abilities come from. That of the active players is kept in two parts, the lowest three bits in
PlayerPermanent[].
================
*/
short GetAbilityStats(short Player)
{
    short stats;    // our name

    if (Player < 0) {
        printf("Trying to get AbilityStats of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        stats = FixtureInfo[Player].AbilityStats2 << 3;
        stats ^= PlayerPermanent[Player].AbilityStats1;
        return stats;
    }
    return PlayerFixed[Player - ACTIVE_PLAYERS].AbilityStats;
}

/*
================
GetPhysicalStats

The row of PhysicalStats[] that a player's pace, power and so on come from. For the active players it stands in FixtureInfo[], and the lowest bit
doesn't count.
================
*/
short GetPhysicalStats(short Player)
{
    if (Player < 0) {
        printf("Trying to get PhysicalStats of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return FixtureInfo[Player].PhysicalStats & 0xFE;
    }
    return PlayerFixed[Player - ACTIVE_PLAYERS].PhysicalStats;
}

/*
================
GetClub
================
*/
short GetClub(short Player)
{
    if (Player < 0) {
        printf("Trying to get Club of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Club;
    }
    return PlayerFixed[Player - ACTIVE_PLAYERS].Club;
}

/*
================
GetPerformance

How well a player has played, 0 to 100. Those of PlayerFixed[] have 0.
================
*/
short GetPerformance(short Player)
{
    if (Player < 0) {
        printf("Trying to get perf of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Performance * 2;
    }
    return 0;
}

/*
================
SetOptimaRatings

Does nothing
================
*/
void SetOptimaRatings(short Player, PlayerRetInfoT *Plr)
{
}

/*
================
GetWage

Always 0
================
*/
short GetWage(short Player)
{
    return 0;
}

/*
================
GetMorale

0 to 60. The players of PlayerFixed[] always have 60.
================
*/
short GetMorale(short Player)
{
    if (Player < 0) {
        printf("Trying to get Morale of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Morale;
    }
    return 60;
}

/*
================
GetOnLoan

Always 0
================
*/
short GetOnLoan(short Player)
{
    return 0;
}

/*
================
GetShirt
================
*/
short GetShirt(short Player)
{
    if (Player < 0) {
        printf("Trying to get Shirt of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].ShirtNo;
    }
    return PlayerFixed[Player - ACTIVE_PLAYERS].ShirtNo;
}

/*
================
GetReserveFlag
================
*/
short GetReserveFlag(short Player)
{
    if (Player < 0) {
        printf("Trying to get resflag of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return 0;
}

/*
================
GetCaptain
================
*/
short GetCaptain(short Player)
{
    if (Player < 0) {
        printf("Trying to get captain of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Captain;
    }
    return 0;
}

/*
================
GetPlayerTactic
================
*/
short GetPlayerTactic(short Player)
{
    if (Player < 0) {
        printf("Trying to get tactic of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].Tactic;
}

/*
================
GetPManager

Always 0
================
*/
short GetPManager(short Player)
{
    return 0;
}

/*
================
GetManager

Always 0
================
*/
short GetManager(short Player)
{
    return 0;
}

/*
================
GetCaretaker

Always 0
================
*/
short GetCaretaker(short Player)
{
    return 0;
}

/*
================
GetTxList

Always 0
================
*/
short GetTxList(short Player)
{
    return 0;
}

/*
================
GetBRClause

Always 0
================
*/
short GetBRClause(short Player)
{
    return 0;
}

/*
================
GetRRClause

Always 0
================
*/
short GetRRClause(short Player)
{
    return 0;
}

/*
================
GetInjuryFlag
================
*/
short GetInjuryFlag(short Player)
{
    if (Player < 0) {
        printf("Trying to get InFlag of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].InjuryFlag;
    }
    return 0;
}

/*
================
GetIntDuty

Always 0
================
*/
short GetIntDuty(short Player)
{
    return 0;
}

/*
================
GetTxReq

Always 0
================
*/
short GetTxReq(short Player)
{
    return 0;
}

/*
================
GetLoanList

Always 0
================
*/
short GetLoanList(short Player)
{
    return 0;
}

/*
================
GetPosition

The position that a player plays in, 0 to 12, or POSITION_MANAGER when he manages a club
================
*/
short GetPosition(short Player)
{
    if (Player < 0) {
        printf("Trying to get Position of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (GetManager(Player)) {
        return POSITION_MANAGER;
    }
    return PlayerPermanent[Player].Position;
}

/*
================
GetRealPosition

The position that a player plays in, 0 to 12, also when he manages a club
================
*/
short GetRealPosition(short Player)
{
    if (Player < 0) {
        printf("Trying to get Position of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].Position;
}

/*
================
GetCentre

How well a player does in this part of the pitch, 0 to 3
================
*/
short GetCentre(short Player)
{
    if (Player < 0) {
        printf("Trying to get CSide of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].Centre;
}

/*
================
GetRight

How well a player does in this part of the pitch, 0 to 3
================
*/
short GetRight(short Player)
{
    if (Player < 0) {
        printf("Trying to get RSide of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].Right;
}

/*
================
GetLeft

How well a player does in this part of the pitch, 0 to 3
================
*/
short GetLeft(short Player)
{
    if (Player < 0) {
        printf("Trying to get LSide of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].Left;
}

/*
================
GetSuspended

0 if a player isn't suspended, up to 7
================
*/
short GetSuspended(short Player)
{
    if (Player < 0) {
        printf("Trying to get Susp of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Suspended;
    }
    return 0;
}

/*
================
IsHeSuspended

The same as GetSuspended()
================
*/
short IsHeSuspended(short Player)
{
    if (Player < 0) {
        printf("Trying to find if neg player is under susp : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Suspended;
    }
    return 0;
}

/*
================
GetIntCaps

Always 0
================
*/
short GetIntCaps(short Player)
{
    return 0;
}

/*
================
GetApps
================
*/
short GetApps(short Player)
{
    if (Player < 0) {
        printf("Trying to get apps of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Apps;
    }
    return 0;
}

/*
================
GetManagersPrice

Always -1
================
*/
long GetManagersPrice(short Player)
{
    return -1;
}

/*
================
GetGamesWithoutCard

Always 0
================
*/
short GetGamesWithoutCard(short Player)
{
    return 0;
}

/*
================
GetBanWait
================
*/
short GetBanWait(short Player)
{
    if (Player < 0) {
        printf("Trying to get banwait of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].BanWait;
    }
    return 0;
}

/*
================
GetIntGoals

Always 0
================
*/
short GetIntGoals(short Player)
{
    return 0;
}

/*
================
GetGoals
================
*/
short GetGoals(short Player)
{
    if (Player < 0) {
        printf("Trying to get goals of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Goals;
    }
    return 0;
}

/*
================
GetPersonalityStats

The row of PersonalityStats[] that says what a player is like
================
*/
short GetPersonalityStats(short Player)
{
    if (Player < 0) {
        printf("Trying to get PersonalityStats of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return PlayerPermanent[Player].PersonalityStats;
}

/*
================
GetTraining

The training that a player has behind him, worked out from his age alone: 312 for each year above 16
================
*/
short GetTraining(short Player)
{
    if (Player < 0) {
        printf("Trying to get Training of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return GetAge(Player) * 312;
}

/*
================
GetFitness

0 to 60. The players of PlayerFixed[] always have 60.
================
*/
short GetFitness(short Player)
{
    if (Player < 0) {
        printf("Trying to get Fitness of neg player : '%d'\n", Player);
        DebugEscape();
        return 60;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Fitness;
    }
    return 60;
}

/*
================
GetDisPoints
================
*/
short GetDisPoints(short Player)
{
    if (Player < 0) {
        printf("Trying to get Dispoints of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].DisPoints;
    }
    return 0;
}

/*
================
GetFatigue
================
*/
short GetFatigue(short Player)
{
    if (Player < 0) {
        printf("Trying to get Fatigue of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Fatigue;
    }
    return 0;
}

/*
================
GetReputation
================
*/
short GetReputation(short Player)
{
    if (Player < 0) {
        printf("Trying to get Reputation of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerInfo[Player].Reputation;
    }
    return 0;
}

/*
================
GetPlayerClubRep

The reputation of the club that a player plays for, 0 to 31. Those of PlayerFixed[] have 0.
================
*/
short GetPlayerClubRep(short Player)
{
    if (Player < 0) {
        printf("Trying to get Reputation of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerPermanent[Player].ClubRep;
    }
    return 0;
}

/*
================
GetNationality
================
*/
short GetNationality(short Player)
{
    if (Player < 0) {
        printf("Trying to get Nationality of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ALL_PLAYERS_TOTAL) {
        return PlayerPermanent[Player].Nationality;
    }
    return 0;
}

/*
================
GetExperience

A player's experience, 0 to 63: half of it comes from his age, half from the reputation of his club. It is worked out and stored anew each time, so
what SetExperience() stores is lost.
================
*/
short GetExperience(short Player)
{
    short age;    // our name
    short exp;    // our name

    if (Player < 0) {
        printf("Trying to get Experience of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        age = PlayerInfo[Player].Age * 100 / 19;
        exp = PlayerPermanent[Player].ClubRep;
        exp = exp * 100 / 63;
        exp = (age + exp) / 2;
        exp = exp * 63 / 100;
        PlayerInfo[Player].Experience = exp;
        return PlayerInfo[Player].Experience;
    }
    return 0;
}

/*
================
GetInitial

The first letter of a player's first name, 1 to 26, or 0 for none
================
*/
short GetInitial(short Player)
{
    if (Player < 0) {
        printf("Trying to get Initial of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    if (Player < ACTIVE_PLAYERS) {
        return PlayerPermanent[Player].Initial;
    }
    // BUG: the players of PlayerFixed[] get no value; by chance it is 0
}

/*
================
GetContract

Always 24
================
*/
short GetContract(short Player)
{
    if (Player < 0) {
        printf("Trying to get Contract of neg player : '%d'\n", Player);
        DebugEscape();
        return 0;
    }
    return 24;
}

/*
================
GetRandomAbilityStats

A row of AbilityStats[] for a new player, by chance from the last hundred of those that PositionalOrdering[] has for his position. Rating isn't used.
================
*/
short GetRandomAbilityStats(short Player, short Rating)
{
    if (GetRealPosition(Player) == POSITION_MANAGER) {
        return rand() % 100 + 150;
    }
    return PositionalOrdering[GetRealPosition(Player)][rand() % 100 + 150];
}

/*
================
SetShirt

A number above 16 is reported, but stored all the same
================
*/
void SetShirt(short Player, short ShirtNo)
{
    if (ShirtNo < 0 || ShirtNo > 16) {
        printf("Trying excessive shirt '%d'\n", ShirtNo);
        DebugEscape();
    }
    if (Player < 0) {
        printf("Trying to give negative player a shirt '%d'\n", ShirtNo);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        PlayerFixed[Player - ACTIVE_PLAYERS].ShirtNo = ShirtNo;
    } else {
        PlayerInfo[Player].ShirtNo = ShirtNo;
    }
}

/*
================
SetTxList

Only checks what it is given; nothing is stored
================
*/
void SetTxList(short Player, short Status)
{
    if (Status > 1) {
        Status = 1;
    }
    if (Player < 0) {
        printf("Trying to put negative player on txlist at club: '%d,%d'\n", Status, Player);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        printf("Trying to put fixed player on tx list: '%d,%d'\n", Status, Player);
    } else if (GetWage(Player) == 0) {
        if (Status) {
            printf("Trying to put reserve player on tx list: '%d,%d'\n", Status, Player);
        }
    }
}

/*
================
SetManagersPrice

Does nothing
================
*/
void SetManagersPrice(short Player, long Value)
{
}

/*
================
SetPManager

Does nothing
================
*/
void SetPManager(short Player, short Status)
{
}

/*
================
SetManager

Does nothing
================
*/
void SetManager(short Player, short Status)
{
}

/*
================
SetCaretaker

Does nothing
================
*/
void SetCaretaker(short Player, short Status)
{
}

/*
================
SetCaptain
================
*/
void SetCaptain(short Player, short Status)
{
    if (Status > 1) {
        Status = 1;
    }
    if (Player < 0) {
        printf("Trying to make negative player a captain club: '%d,%d'\n", Status, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Captain = Status;
    }
}

/*
================
SetReserveFlag

Only checks what it is given; nothing is stored
================
*/
void SetReserveFlag(short Player, short Status)
{
    if (Status > 1) {
        Status = 1;
    }
    if (Player < 0) {
        printf("Trying to make negative player a resflag: '%d,%d'\n", Status, Player);
        DebugEscape();
        return;
    }
}

/*
================
SetInitial

The first letter of the first name, 1 to 26. Anything else becomes 0, which is none.
================
*/
void SetInitial(short Player, short Value)
{
    if (Value < 0 || Value > 26) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player an initial at club: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerPermanent[Player].Initial = Value;
    }
}

/*
================
SetPosition
================
*/
void SetPosition(short Player, short Value)
{
    PlayerPermanent[Player].Position = Value;
}

/*
================
SetAge

Value counts from 16, as in GetAge(). Above 63 it becomes 0.
================
*/
void SetAge(short Player, short Value)
{
    if (Value < 0 || Value > 63) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player an age at club: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        PlayerFixed[Player - ACTIVE_PLAYERS].Age = Value - 3;
    } else {
        PlayerInfo[Player].Age = Value;
    }
}

/*
================
SetBidCount

Does nothing
================
*/
void SetBidCount(short Player, short Value)
{
}

/*
================
SetTraining

Does nothing
================
*/
void SetTraining(short Player, short Value)
{
}

/*
================
SetContract

Does nothing
================
*/
void SetContract(short Player, short Value)
{
}

/*
================
SetGoals
================
*/
void SetGoals(short Player, short Value)
{
    if (Value < 0 || Value > 127) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 127;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player goals: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Goals = Value;
    }
}

/*
================
SetApps
================
*/
void SetApps(short Player, short Value)
{
    if (Value < 0 || Value > 127) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 127;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player apps: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Apps = Value;
    }
}

/*
================
SetFatigue
================
*/
void SetFatigue(short Player, short Value)
{
    if (Value < 0 || Value > 15) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 15;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player fatigue: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Fatigue = Value;
    }
}

/*
================
SetFitness
================
*/
void SetFitness(short Player, short Value)
{
    if (Value < 0 || Value > 60) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 60;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player fitness: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Fitness = Value;
    }
}

/*
================
SetDisPoints
================
*/
void SetDisPoints(short Player, short Value)
{
    if (Value < 0 || Value > 31) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 31;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player disp: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].DisPoints = Value;
    }
}

/*
================
SetSuspended
================
*/
void SetSuspended(short Player, short Value)
{
    if (Value < 0 || Value > 7) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 7;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player suspension: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Suspended = Value;
    }
}

/*
================
SetIntCaps

Does nothing
================
*/
void SetIntCaps(short Player, short Value)
{
}

/*
================
SetIntGoals

Does nothing
================
*/
void SetIntGoals(short Player, short Value)
{
}

/*
================
SetInjuryFlag
================
*/
void SetInjuryFlag(short Player, short Value)
{
    if (Value > 1) {
        printf("Trying excessive injflag with player: '%d,%d'\n", Value, Player);
        Value = 1;
    }
    if (Player < 0) {
        printf("Trying to give negative player injury: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].InjuryFlag = Value;
    }
}

/*
================
SetOnLoan

Does nothing
================
*/
void SetOnLoan(short Player, short Value)
{
}

/*
================
SetClub
================
*/
void SetClub(short Player, short Value)
{
    PlayerInfo[Player].Club = Value;
}

/*
================
SetPerformance

Value goes from 0 to 100, but is kept in steps of 2
================
*/
void SetPerformance(short Player, short Value)
{
    Value /= 2;
    if (Value < 0 || Value > 50) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 50;
        }
    }
    if (Player >= 0 && Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Performance = Value;
    }
}

/*
================
SetTxReq

Does nothing
================
*/
void SetTxReq(short Player, short Value)
{
}

/*
================
SetLoanList

Does nothing
================
*/
void SetLoanList(short Player, short Value)
{
}

/*
================
SetGamesWithoutCard

Does nothing
================
*/
void SetGamesWithoutCard(short Player, short Value)
{
}

/*
================
SetBanWait
================
*/
void SetBanWait(short Player, short Value)
{
    if (Value < 0 || Value > 1) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 1;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player banwait: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].BanWait = Value;
    }
}

/*
================
SetPhysicalStats

The row of PhysicalStats[] for a player, 0 to 249
================
*/
void SetPhysicalStats(short Player, short Value)
{
    if (Value < 0 || Value > 249) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 249;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player physical stats: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        PlayerFixed[Player - ACTIVE_PLAYERS].PhysicalStats = Value;
    } else {
        FixtureInfo[Player].PhysicalStats = Value;
    }
}

/*
================
SetAbilityStats

The row of AbilityStats[] for a player. The lowest three bits are stored on the first day of the game only, so later it moves in steps of 8.
================
*/
void SetAbilityStats(short Player, short Value)
{
    if (Value < 0 || Value > 249) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 249;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player ability stats: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        PlayerFixed[Player - ACTIVE_PLAYERS].AbilityStats = Value;
    } else {
        if (SeasonNo == 0 && DayNo == 0) {
            PlayerPermanent[Player].AbilityStats1 = Value;
        }
        FixtureInfo[Player].AbilityStats2 = Value >> 3;
    }
}

/*
================
SetAbilityCurve

The row of AbilityCurve[] for a player, 0 to 249
================
*/
void SetAbilityCurve(short Player, short Value)
{
    if (Value < 0 || Value > 249) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 249;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player ability curve: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player >= ACTIVE_PLAYERS) {
        PlayerFixed[Player - ACTIVE_PLAYERS].AbilityCurve = Value;
    } else {
        FixtureInfo[Player].AbilityCurve = Value;
    }
}

/*
================
SetExperience
================
*/
void SetExperience(short Player, short Value)
{
    if (Value < 0 || Value > 63) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 63;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player exp: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Experience = Value;
    }
}

/*
================
SetReputation
================
*/
void SetReputation(short Player, short Value)
{
    if (Value < 0 || Value > 63) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 63;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player rep: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Reputation = Value;
    }
}

/*
================
SetPlayerClubRep
================
*/
void SetPlayerClubRep(short Player, short Value)
{
    if (Value < 0 || Value > 63) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 63;
        }
    }
    PlayerPermanent[Player].ClubRep = Value;    // BUG: ClubRep has five bits, so 32 to 63 lose their highest one
}

/*
================
SetNationality

The number of a country, 0 to 110. Anything else becomes 0.
================
*/
void SetNationality(short Player, short Value)
{
    if (Value < 0 || Value > 110) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player nation: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else {
        PlayerPermanent[Player].Nationality = Value;
    }
}

/*
================
SetRight

Value goes from 0 to 3; anything else becomes 0
================
*/
void SetRight(short Player, short Value)
{
    if (Value < 0 || Value > 3) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player nation: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else {
        PlayerPermanent[Player].Right = Value;
    }
}

/*
================
SetLeft

Value goes from 0 to 3; anything else becomes 0
================
*/
void SetLeft(short Player, short Value)
{
    if (Value < 0 || Value > 3) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player nation: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else {
        PlayerPermanent[Player].Left = Value;
    }
}

/*
================
SetCentre

Value goes from 0 to 3; anything else becomes 0
================
*/
void SetCentre(short Player, short Value)
{
    if (Value < 0 || Value > 3) {
        Value = 0;
    }
    if (Player < 0) {
        printf("Trying to give negative player nation: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else {
        PlayerPermanent[Player].Centre = Value;
    }
}

/*
================
SetBRClause

Does nothing
================
*/
void SetBRClause(short Player, short Value)
{
}

/*
================
SetRRClause

Does nothing
================
*/
void SetRRClause(short Player, short Value)
{
}

/*
================
SetIntDuty

Does nothing
================
*/
void SetIntDuty(short Player, short Value)
{
}

/*
================
SetMorale
================
*/
void SetMorale(short Player, short Value)
{
    if (Value < 0 || Value > 60) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 60;
        }
    }
    if (Player < 0) {
        printf("Trying to give negative player morale: '%d,%d'\n", Value, Player);
        DebugEscape();
    } else if (Player < ACTIVE_PLAYERS) {
        PlayerInfo[Player].Morale = Value;
    }
}

/*
================
ChangeMorale

Does nothing
================
*/
void ChangeMorale(short Player, short Value)
{
}

/*
================
SetWage

Does nothing
================
*/
void SetWage(short Player, short Value)
{
}

/*
================
GetLoanPlayer

Always 0
================
*/
short GetLoanPlayer(short Loan)
{
    return 0;
}

/*
================
GetLoanWeeks

Always 0
================
*/
short GetLoanWeeks(short Loan)
{
    return 0;
}

/*
================
GetLoanClub

Always 0
================
*/
short GetLoanClub(short Loan)
{
    return 0;
}

/*
================
SetLoanPlayer

Does nothing
================
*/
void SetLoanPlayer(short Loan, short Value)
{
}

/*
================
SetLoanWeeks

Does nothing
================
*/
void SetLoanWeeks(short Loan, short Value)
{
}

/*
================
SetLoanClub

Does nothing
================
*/
void SetLoanClub(short Loan, short Value)
{
}

/*
================
GetInjuryTime

How long an injured player still has to rest. Only the active players can be hurt.
================
*/
short GetInjuryTime(short Patient)
{
    if (Patient < 0) {
        printf("Trying to get negative patient injurytime : '%d'\n", Patient);
        DebugEscape();
    } else if (Patient < ACTIVE_PLAYERS) {
        return PlayerInfo[Patient].InjuryTime;
    }
    DebugEscape();
    return 0;
}

/*
================
GetInjuryType

What an injured player has. Only the active players can be hurt.
================
*/
short GetInjuryType(short Patient)
{
    if (Patient < 0) {
        printf("Trying to get negative patient injurytype : '%d'\n", Patient);
        DebugEscape();
    } else if (Patient < ACTIVE_PLAYERS) {
        return PlayerInfo[Patient].InjuryType;
    }
    DebugEscape();
    return 0;
}

/*
================
SetInjuryTime
================
*/
void SetInjuryTime(short Patient, short Value)
{
    if (Value < 0 || Value > 255) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 255;
        }
    }
    if (Patient < 0) {
        printf("Trying to give negative patient an injury time: '%d,%d'\n", Value, Patient);
        DebugEscape();
    } else if (Patient < ACTIVE_PLAYERS) {
        PlayerInfo[Patient].InjuryTime = Value;
    }
}

/*
================
SetInjuryType
================
*/
void SetInjuryType(short Patient, short Value)
{
    if (Value < 0 || Value > 255) {
        if (Value < 0) {
            Value = 0;
        } else {
            Value = 255;
        }
    }
    if (Patient < 0) {
        printf("Trying to give negative patient an injury type: '%d,%d'\n", Value, Patient);
        DebugEscape();
    } else if (Patient < ACTIVE_PLAYERS) {
        PlayerInfo[Patient].InjuryType = Value;
    }
}

/*
================
GetBalance

Always 0
================
*/
long GetBalance(short Club)
{
    return 0;
}

/*
================
GetDivision

The division that a club plays in, 0 for numbers that are no club
================
*/
short GetDivision(short Club)
{
    if (Club < 0 || Club >= 250) {
        return 0;
    }
    return TeamInfo[Club].Division;
}

/*
================
GetNation

Always 0
================
*/
short GetNation(short Club)
{
    return 0;
}

/*
================
GetNorthCapacity

Always 0
================
*/
short GetNorthCapacity(short Club)
{
    return 0;
}

/*
================
GetSouthCapacity

Always 0
================
*/
short GetSouthCapacity(short Club)
{
    return 0;
}

/*
================
GetEastCapacity

Always 0
================
*/
short GetEastCapacity(short Club)
{
    return 0;
}

/*
================
GetWestCapacity

Always 0
================
*/
short GetWestCapacity(short Club)
{
    return 0;
}

/*
================
GetNorthStyle

Always 0
================
*/
short GetNorthStyle(short Club)
{
    return 0;
}

/*
================
GetSouthStyle

Always 0
================
*/
short GetSouthStyle(short Club)
{
    return 0;
}

/*
================
GetEastStyle

Always 0
================
*/
short GetEastStyle(short Club)
{
    return 0;
}

/*
================
GetWestStyle

Always 0
================
*/
short GetWestStyle(short Club)
{
    return 0;
}

/*
================
GetAvgAttendance

Always 0
================
*/
long GetAvgAttendance(short Club)
{
    return 0;
}

/*
================
GetClubReputation

Always 0
================
*/
short GetClubReputation(short Club)
{
    return 0;
}

/*
================
GetSeasonAim

Always 0
================
*/
short GetSeasonAim(short Club)
{
    return 0;
}

/*
================
GetXcoord

Always 0
================
*/
short GetXcoord(short Club)
{
    return 0;
}

/*
================
GetYcoord

Always 0
================
*/
short GetYcoord(short Club)
{
    return 0;
}

/*
================
GetTeamWork

Always 0
================
*/
short GetTeamWork(short Club)
{
    return 0;
}

/*
================
GetPenaltySkills

Always 0
================
*/
short GetPenaltySkills(short Club)
{
    return 0;
}

/*
================
GetFreeKickSkills

Always 0
================
*/
short GetFreeKickSkills(short Club)
{
    return 0;
}

/*
================
GetCornerSkills

Always 0
================
*/
short GetCornerSkills(short Club)
{
    return 0;
}

/*
================
GetClubControl

If the player of the game manages this team
================
*/
short GetClubControl(short Club)
{
    return Base == Club;
}

/*
================
GetContractClause

Always 0
================
*/
short GetContractClause(short Club)
{
    return 0;
}

/*
================
GetFinancialClause

Always 0
================
*/
short GetFinancialClause(short Club)
{
    return 0;
}

/*
================
GetHiringClause

Always 0
================
*/
short GetHiringClause(short Club)
{
    return 0;
}

/*
================
GetTrainingClause

Always 0
================
*/
short GetTrainingClause(short Club)
{
    return 0;
}

/*
================
GetPManagerClause

Always 0
================
*/
short GetPManagerClause(short Club)
{
    return 0;
}

/*
================
GetStadiumClause

Always 0
================
*/
short GetStadiumClause(short Club)
{
    return 0;
}

/*
================
GetBidPrice

Always 0
================
*/
long GetBidPrice(short Club, short Dept)
{
    return 0;
}

/*
================
GetBidPlayer

Always 0
================
*/
short GetBidPlayer(short Club, short Dept)
{
    return 0;
}

/*
================
GetHistory

Always 0
================
*/
short GetHistory(short Club, short Index)
{
    return 0;
}

/*
================
GetCoach

Always 0
================
*/
short GetCoach(short Club)
{
    return 0;
}

/*
================
GetCoachContract

Always 0
================
*/
short GetCoachContract(short Club)
{
    return 0;
}

/*
================
GetCoachGK

Always 0
================
*/
short GetCoachGK(short Club)
{
    return 0;
}

/*
================
GetCoachGKContract

Always 0
================
*/
short GetCoachGKContract(short Club)
{
    return 0;
}

/*
================
GetCoachDF

Always 0
================
*/
short GetCoachDF(short Club)
{
    return 0;
}

/*
================
GetCoachDFContract

Always 0
================
*/
short GetCoachDFContract(short Club)
{
    return 0;
}

/*
================
GetCoachMD

Always 0
================
*/
short GetCoachMD(short Club)
{
    return 0;
}

/*
================
GetCoachMDContract

Always 0
================
*/
short GetCoachMDContract(short Club)
{
    return 0;
}

/*
================
GetCoachFW

Always 0
================
*/
short GetCoachFW(short Club)
{
    return 0;
}

/*
================
GetCoachFWContract

Always 0
================
*/
short GetCoachFWContract(short Club)
{
    return 0;
}

/*
================
GetCoachYouth

Always 0
================
*/
short GetCoachYouth(short Club)
{
    return 0;
}

/*
================
GetCoachYouthContract

Always 0
================
*/
short GetCoachYouthContract(short Club)
{
    return 0;
}

/*
================
GetYDO

Always 0
================
*/
short GetYDO(short Club)
{
    return 0;
}

/*
================
GetYDOContract

Always 0
================
*/
short GetYDOContract(short Club)
{
    return 0;
}

/*
================
GetDietition

Always 0
================
*/
short GetDietition(short Club)
{
    return 0;
}

/*
================
GetDietitionContract

Always 0
================
*/
short GetDietitionContract(short Club)
{
    return 0;
}

/*
================
GetPhysio

Always 0
================
*/
short GetPhysio(short Club)
{
    return 0;
}

/*
================
GetPhysioContract

Always 0
================
*/
short GetPhysioContract(short Club)
{
    return 0;
}

/*
================
GetPsycho

Always 0
================
*/
short GetPsycho(short Club)
{
    return 0;
}

/*
================
GetPsychoContract

Always 0
================
*/
short GetPsychoContract(short Club)
{
    return 0;
}

/*
================
GetFaith

Always 0
================
*/
short GetFaith(short Club)
{
    return 0;
}

/*
================
GetFaithContract

Always 0
================
*/
short GetFaithContract(short Club)
{
    return 0;
}

/*
================
GetRecordBuyPrice

Always 0
================
*/
long GetRecordBuyPrice(short Club)
{
    return 0;
}

/*
================
GetRecordSalePrice

Always 0
================
*/
long GetRecordSalePrice(short Club)
{
    return 0;
}

/*
================
GetRecordCrowd

Always 0
================
*/
long GetRecordCrowd(short Club)
{
    return 0;
}

/*
================
GetRecordLowCrowd

Always 0
================
*/
long GetRecordLowCrowd(short Club)
{
    return 0;
}

/*
================
GetRecordGoals

Always 0
================
*/
short GetRecordGoals(short Club)
{
    return 0;
}

/*
================
GetRecordGoalsInGame

Always 0
================
*/
short GetRecordGoalsInGame(short Club)
{
    return 0;
}

/*
================
GetRecordGoalsTotal

Always 0
================
*/
short GetRecordGoalsTotal(short Club)
{
    return 0;
}

/*
================
GetRecordPointsTotal

Always 0
================
*/
short GetRecordPointsTotal(short Club)
{
    return 0;
}

/*
================
GetSeasonDispoints

Always 0
================
*/
short GetSeasonDispoints(short Club)
{
    return 0;
}

/*
================
GetRecordWinGoalsFor

Always 0
================
*/
short GetRecordWinGoalsFor(short Club)
{
    return 0;
}

/*
================
GetRecordWinGoalsAgainst

Always 0
================
*/
short GetRecordWinGoalsAgainst(short Club)
{
    return 0;
}

/*
================
GetRecordDefeatGoalsFor

Always 0
================
*/
short GetRecordDefeatGoalsFor(short Club)
{
    return 0;
}

/*
================
GetRecordDefeatGoalsAgainst

Always 0
================
*/
short GetRecordDefeatGoalsAgainst(short Club)
{
    return 0;
}

/*
================
SetRecordBuy

Does nothing
================
*/
void SetRecordBuy(short Club, short Player, long Price, short ClubFrom)
{
}

/*
================
SetClubReputation

Does nothing
================
*/
void SetClubReputation(short Club, short Value)
{
}

/*
================
SetXcoord

Does nothing
================
*/
void SetXcoord(short Club, short Value)
{
}

/*
================
SetYcoord

Does nothing
================
*/
void SetYcoord(short Club, short Value)
{
}

/*
================
SetBidPlayer

Does nothing
================
*/
void SetBidPlayer(short Club, short Dept, short Value, long Price, short Clause)
{
}

/*
================
SetDivision
================
*/
void SetDivision(short Club, short Value)
{
    TeamInfo[Club].Division = Value;
}

/*
================
SetClubNation
================
*/
void SetClubNation(short Club, short Value)
{
    TeamInfo[Club].Nation = Value;
}

/*
================
SetTeamWork

Does nothing
================
*/
void SetTeamWork(short Club, short Value)
{
}

/*
================
SetCornerSkills

Does nothing
================
*/
void SetCornerSkills(short Club, short Value)
{
}

/*
================
SetPenaltySkills

Does nothing
================
*/
void SetPenaltySkills(short Club, short Value)
{
}

/*
================
SetFreeKickSkills

Does nothing
================
*/
void SetFreeKickSkills(short Club, short Value)
{
}

/*
================
SetContractClause

Does nothing
================
*/
void SetContractClause(short Club, short Value)
{
}

/*
================
SetFinancialClause

Does nothing
================
*/
void SetFinancialClause(short Club, short Value)
{
}

/*
================
SetHiringClause

Does nothing
================
*/
void SetHiringClause(short Club, short Value)
{
}

/*
================
SetTrainingClause

Does nothing
================
*/
void SetTrainingClause(short Club, short Value)
{
}

/*
================
SetSeasonAim

Does nothing
================
*/
void SetSeasonAim(short Club, short Value)
{
}

/*
================
SetPManagerClause

Does nothing
================
*/
void SetPManagerClause(short Club, short Value)
{
}

/*
================
SetStadiumClause

Does nothing
================
*/
void SetStadiumClause(short Club, short Value)
{
}

/*
================
SetHistoryPoints

Does nothing
================
*/
void SetHistoryPoints(short Club, short Index)
{
}

/*
================
SetClubControl

Does nothing
================
*/
void SetClubControl(short Club, short Value)
{
}

/*
================
SetCoach

Does nothing
================
*/
void SetCoach(short Club, short Value)
{
}

/*
================
SetCoachContract

Does nothing
================
*/
void SetCoachContract(short Club, short Value)
{
}

/*
================
SetCoachGK

Does nothing
================
*/
void SetCoachGK(short Club, short Value)
{
}

/*
================
SetCoachGKContract

Does nothing
================
*/
void SetCoachGKContract(short Club, short Value)
{
}

/*
================
SetCoachDF

Does nothing
================
*/
void SetCoachDF(short Club, short Value)
{
}

/*
================
SetCoachDFContract

Does nothing
================
*/
void SetCoachDFContract(short Club, short Value)
{
}

/*
================
SetCoachMD

Does nothing
================
*/
void SetCoachMD(short Club, short Value)
{
}

/*
================
SetCoachMDContract

Does nothing
================
*/
void SetCoachMDContract(short Club, short Value)
{
}

/*
================
SetCoachFW

Does nothing
================
*/
void SetCoachFW(short Club, short Value)
{
}

/*
================
SetCoachFWContract

Does nothing
================
*/
void SetCoachFWContract(short Club, short Value)
{
}

/*
================
SetCoachYouth

Does nothing
================
*/
void SetCoachYouth(short Club, short Value)
{
}

/*
================
SetCoachYouthContract

Does nothing
================
*/
void SetCoachYouthContract(short Club, short Value)
{
}

/*
================
SetPsycho

Does nothing
================
*/
void SetPsycho(short Club, short Value)
{
}

/*
================
SetPsychoContract

Does nothing
================
*/
void SetPsychoContract(short Club, short Value)
{
}

/*
================
SetPhysio

Does nothing
================
*/
void SetPhysio(short Club, short Value)
{
}

/*
================
SetPhysioContract

Does nothing
================
*/
void SetPhysioContract(short Club, short Value)
{
}

/*
================
SetDietition

Does nothing
================
*/
void SetDietition(short Club, short Value)
{
}

/*
================
SetDietitionContract

Does nothing
================
*/
void SetDietitionContract(short Club, short Value)
{
}

/*
================
SetFaith

Does nothing
================
*/
void SetFaith(short Club, short Value)
{
}

/*
================
SetFaithContract

Does nothing
================
*/
void SetFaithContract(short Club, short Value)
{
}

/*
================
SetYDO

Does nothing
================
*/
void SetYDO(short Club, short Value)
{
}

/*
================
SetYDOContract

Does nothing
================
*/
void SetYDOContract(short Club, short Value)
{
}

/*
================
SetNorthCapacity

Does nothing
================
*/
void SetNorthCapacity(short Club, short Value)
{
}

/*
================
SetSouthCapacity

Does nothing
================
*/
void SetSouthCapacity(short Club, short Value)
{
}

/*
================
SetEastCapacity

Does nothing
================
*/
void SetEastCapacity(short Club, short Value)
{
}

/*
================
SetWestCapacity

Does nothing
================
*/
void SetWestCapacity(short Club, short Value)
{
}

/*
================
SetNorthStyle

Does nothing
================
*/
void SetNorthStyle(short Club, short Value)
{
}

/*
================
SetSouthStyle

Does nothing
================
*/
void SetSouthStyle(short Club, short Value)
{
}

/*
================
SetEastStyle

Does nothing
================
*/
void SetEastStyle(short Club, short Value)
{
}

/*
================
SetWestStyle

Does nothing
================
*/
void SetWestStyle(short Club, short Value)
{
}

/*
================
SetGateReceipts

Does nothing
================
*/
void SetGateReceipts(short Club, long Value)
{
}

/*
================
SetBalance

Does nothing
================
*/
void SetBalance(short Club, long Value)
{
}

/*
================
SetAvgAttendance

Does nothing
================
*/
void SetAvgAttendance(short Club, long Value)
{
}

/*
================
SetRecordSale

Does nothing
================
*/
void SetRecordSale(short Club, short Player, long Price, short ClubFrom)
{
}

/*
================
SetRecordCrowd

Does nothing
================
*/
void SetRecordCrowd(short Club, long Crowd, short Club2)
{
}

/*
================
SetRecordGoalScorer

Does nothing
================
*/
void SetRecordGoalScorer(short Club, short Player, short Goals)
{
}

/*
================
SetRecordLowCrowd

Does nothing
================
*/
void SetRecordLowCrowd(short Club, long Crowd, short Club2)
{
}

/*
================
SetRecordPointsTotal

Does nothing
================
*/
void SetRecordPointsTotal(short Club, short Points)
{
}

/*
================
SetSeasonDispoints

Does nothing
================
*/
void SetSeasonDispoints(short Club, short Points)
{
}

/*
================
SetRecordGoalsTotal

Does nothing
================
*/
void SetRecordGoalsTotal(short Club, short Goals)
{
}

/*
================
SetRecordGoalsInGame

Does nothing
================
*/
void SetRecordGoalsInGame(short Club, short Goals, short Player, short Opponents)
{
}

/*
================
SetRecordWin

Does nothing
================
*/
void SetRecordWin(short Club, short For, short Against, short Club2)
{
}

/*
================
SetRecordDefeat

Does nothing
================
*/
void SetRecordDefeat(short Club, short For, short Against, short Club2)
{
}

/*
================
GetBidInfoPlayer

Always 1
================
*/
short GetBidInfoPlayer(short BidNo)
{
    return 1;
}

/*
================
GetBidInfoDays

Always 1
================
*/
short GetBidInfoDays(short BidNo)
{
    return 1;
}

/*
================
SetBidInfoPlayer

Does nothing
================
*/
void SetBidInfoPlayer(short BidNo, short Value)
{
}

/*
================
SetBidInfoDays

Does nothing
================
*/
void SetBidInfoDays(short BidNo, short Value)
{
}

/*
================
GetReserveClub

Always -1
================
*/
short GetReserveClub(short Reserve)
{
    return -1;
}

/*
================
GetReservePlayer

Always -1
================
*/
short GetReservePlayer(short Reserve)
{
    return -1;
}

/*
================
GetReserveInUse

Always -1
================
*/
short GetReserveInUse(short Reserve)
{
    return -1;
}

/*
================
GetReservePicked

Always -1
================
*/
short GetReservePicked(short Reserve)
{
    return -1;
}

/*
================
SetReserveClub

Does nothing
================
*/
void SetReserveClub(short Reserve, short Team)
{
}

/*
================
SetReservePlayer

Does nothing
================
*/
void SetReservePlayer(short Reserve, short Player)
{
}

/*
================
SetReserveInUse

Does nothing
================
*/
void SetReserveInUse(short Reserve, short InUse)
{
}

/*
================
SetReservePicked

Does nothing
================
*/
void SetReservePicked(short Reserve, short Picked)
{
}

/*
================
ChangeBalance

Does nothing
================
*/
void ChangeBalance(short Club, long Value)
{
}

/*
================
GetFixtureDate
================
*/
short GetFixtureDate(short slot)
{
    return FixtureInfo[slot].FixtureDate;
}

/*
================
GetCompetition
================
*/
short GetCompetition(short slot)
{
    return FixtureInfo[slot].Competition;
}

/*
================
GetHomeTeam
================
*/
short GetHomeTeam(short slot)
{
    return FixtureInfo[slot].HomeTeam;
}

/*
================
GetAwayTeam
================
*/
short GetAwayTeam(short slot)
{
    return FixtureInfo[slot].AwayTeam;
}

/*
================
GetHomeScore
================
*/
short GetHomeScore(short slot)
{
    return FixtureInfo[slot].HomeScore;
}

/*
================
GetAwayScore
================
*/
short GetAwayScore(short slot)
{
    return FixtureInfo[slot].AwayScore;
}

/*
================
GetVenue
================
*/
short GetVenue(short slot)
{
    return FixtureInfo[slot].Venue;
}

/*
================
GetAbilityStatTime

As GetAbilityStat(), but the training is given instead of being the player's own: value1 counts in full, value2 half
================
*/
short GetAbilityStatTime(short Player, short StatType, short value1, short value2)
{
    short stat;
    short curve;

    if (Player < 0) {
        printf("Trying to get Ability stat of negative player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    if (Player > ALL_PLAYERS_TOTAL) {
        printf("Trying to get Ability stat of non existent player : '%d,%d'\n", Player, StatType);
        DebugEscape();
        return 0;
    }
    switch (StatType) {
    case STAT_KEEPING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Keeping[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Keeping;
        break;
    case STAT_HEADING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Heading[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Heading;
        break;
    case STAT_TACKLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Tackling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Tackling;
        break;
    case STAT_PASSING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Passing[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Passing;
        break;
    case STAT_SHOOTING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Shooting[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Shooting;
        break;
    case STAT_DRIBBLING:
        curve = AbilityCurve[GetAbilityCurve(Player)].Dribbling[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Dribbling;
        break;
    case STAT_CONTROL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Control[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Control;
        break;
    case STAT_DEADBALL:
        curve = AbilityCurve[GetAbilityCurve(Player)].Deadball[GetRealPosition(Player)];
        stat = AbilityStats[GetAbilityStats(Player)].Deadball;
        break;
    default:
        printf("Accessing as ability: '%d'\n", StatType);
        DebugEscape();
        break;
    }
    stat += CalculateAbilityCurve(curve, (value1 + value2 / 2) / 2);
    if (stat > 100) {
        return 100;
    }
    return stat;
}

/*
================
GetTeamInfoAddr

Has no statements in this game, so what it returns is left to chance
================
*/
TeamsT *GetTeamInfoAddr(short team_no)
{
}

/*
================
GetFixtureInfoAddr

NULL when there is no such fixture
================
*/
FixturesT *GetFixtureInfoAddr(short slot)
{
    if (slot >= MAX_FIXTURES) {
        return NULL;
    }
    return &FixtureInfo[slot];
}

/*
================
GetSaleStatus

Has no statements in this game, so what it returns is left to chance
================
*/
short GetSaleStatus(short player)
{
}

/*
================
SetSaleStatus

Does nothing
================
*/
void SetSaleStatus(short player, short value)
{
}

/*
================
GetTeamDataIndex

Gives the number back as it is
================
*/
short GetTeamDataIndex(short team)
{
    return team;
}
