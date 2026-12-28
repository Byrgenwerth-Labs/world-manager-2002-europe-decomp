// buildplr.c -- makes the players of a new game: their skills, physiques, personalities, and how they grow and age

#include "common.h"

extern short DayNo;
char TacticFrequency[20] = { 2, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 1, 1 };
short DefenderCreationType[10] = { 2, 2, 2, 2, 1, 1, 1, 4, 4, 3 };
short MidfieldCreationType[10] = { 5, 5, 5, 6, 6, 8, 8, 9, 9, 7 };
short ForwardCreationType[10] = { 11, 11, 11, 11, 11, 12, 12, 12, 12, 10 };
short PositionalOrdering[13][250];
AbilityT AbilityStats[250];
PhysicalT PhysicalStats[250];
PersonalityT PersonalityStats[250];
CurveT Curves[250];
ACurveT AbilityCurve[250];
char MessUpThisPlayerNameGERMAN[1000];
char MessUpThisPlayerNameDUTCH[1000];
short PhysicalOrdering[13][250];
short DebugVar;
short Ability_ability;
short Ability_temp;
short Ability_curve;
short Ability_curve2;

/*
================
SetFakeCareerGoals

Does nothing
================
*/
void SetFakeCareerGoals(short Player, short player_index)
{
}

/*
================
BuildPersonalityStats

Makes up 250 personalities, which the players share. Most values go from 0 to 199; aggression, greed and intelligence are the sum of two chances, so
that those in the middle are frequent.
================
*/
void BuildPersonalityStats(void)
{
    short personality;

    for (personality = 0; personality < 250; personality++) {
        PersonalityStats[personality].Aggression = 100 - rand() % 100;
        PersonalityStats[personality].Aggression += rand() % 100;
        PersonalityStats[personality].Greed = 100 - rand() % 100;
        PersonalityStats[personality].Greed += rand() % 100;
        PersonalityStats[personality].Intelligence = 100 - rand() % 100;
        PersonalityStats[personality].Intelligence += rand() % 100;
        PersonalityStats[personality].Spirit = rand() % 200;
        PersonalityStats[personality].Loyalty = rand() % 200;
        PersonalityStats[personality].Leadership = rand() % 200;
        PersonalityStats[personality].Outlook = rand() % 200;
    }
}

/*
================
BuildPhysicalStats

Makes up 250 physiques, which the players share, each value 0 to 100
================
*/
void BuildPhysicalStats(void)
{
    short physiche;

    for (physiche = 0; physiche < 250; physiche++) {
        PhysicalStats[physiche].Pace = 50;
        PhysicalStats[physiche].Pace += rand() % 50;
        if (rand() % 2 == 0) {
            PhysicalStats[physiche].Pace -= rand() % 40;
        }
        PhysicalStats[physiche].Agility = 60 - rand() % 25;
        PhysicalStats[physiche].Agility += rand() % 40;
        PhysicalStats[physiche].Power = 60 - rand() % 25;
        PhysicalStats[physiche].Power += rand() % 40;
        PhysicalStats[physiche].Stamina = 100 - rand() % 20;
        PhysicalStats[physiche].Resilience = 100 - rand() % 50;
        PhysicalStats[physiche].Vision = 50 - rand() % 25;
        PhysicalStats[physiche].Vision += rand() % 50;
        PhysicalStats[physiche].Composure = 60 - rand() % 25;
        PhysicalStats[physiche].Composure += rand() % 40;
    }
}

/*
================
BuildAbilityStats

Makes up 250 sets of skills, which the players share, and sorts them once for each of the 13 positions, by the skills that count there:
PositionalOrdering[] has their numbers, the worst first
================
*/
void BuildAbilityStats(void)
{
    short ability;
    short position;
    short sort;
    short result1;
    short result2;

    for (ability = 0; ability < 250; ability++) {
        AbilityStats[ability].Keeping = 22 - rand() % 22;
        AbilityStats[ability].Keeping += rand() % 22;
        AbilityStats[ability].Heading = 22 - rand() % 22;
        AbilityStats[ability].Heading += rand() % 22;
        AbilityStats[ability].Tackling = 22 - rand() % 22;
        AbilityStats[ability].Tackling += rand() % 22;
        AbilityStats[ability].Passing = 22 - rand() % 22;
        AbilityStats[ability].Passing += rand() % 22;
        AbilityStats[ability].Shooting = 22 - rand() % 22;
        AbilityStats[ability].Shooting += rand() % 22;
        AbilityStats[ability].Dribbling = 22 - rand() % 22;
        AbilityStats[ability].Dribbling += rand() % 22;
        AbilityStats[ability].Deadball = 22 - rand() % 22;
        AbilityStats[ability].Deadball += rand() % 22;
        AbilityStats[ability].Control = 22 - rand() % 22;
        AbilityStats[ability].Control += rand() % 22;
    }

    for (position = 0; position < 13; position++) {
        for (ability = 0; ability < 250; ability++) {
            PositionalOrdering[position][ability] = ability;
        }
    }

    for (position = 0; position < 13; position++) {
        for (sort = 0; sort < 250; sort++) {
            for (ability = 0; ability < 249; ability++) {
                switch (position) {
                case 0:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Keeping * 100;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Keeping * 100;
                    break;
                case 1:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 70;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 70;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 30;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 30;
                    break;
                case 2:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 70;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 70;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Heading * 30;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Heading * 30;
                    break;
                case 3:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 55;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 55;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 45;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 45;
                    break;
                case 4:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 60;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 60;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 40;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 40;
                    break;
                case 5:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 30;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 30;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 70;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 70;
                    break;
                case 6:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Tackling * 40;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Tackling * 40;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 60;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 60;
                    break;
                case 7:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Passing * 100;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 100;
                    break;
                case 8:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Shooting * 40;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Shooting * 40;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 50;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 50;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Dribbling * 10;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Dribbling * 10;
                    break;
                case 9:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Dribbling * 30;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Dribbling * 30;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Passing * 70;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Passing * 70;
                    break;
                case 10:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Heading * 40;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Heading * 40;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Shooting * 60;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Shooting * 60;
                    break;
                case 11:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Heading * 20;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Heading * 20;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Shooting * 80;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Shooting * 80;
                    break;
                case 12:
                    result1 = AbilityStats[PositionalOrdering[position][ability]].Dribbling * 10;
                    result2 = AbilityStats[PositionalOrdering[position][ability + 1]].Dribbling * 10;
                    result1 += AbilityStats[PositionalOrdering[position][ability]].Shooting * 90;
                    result2 += AbilityStats[PositionalOrdering[position][ability + 1]].Shooting * 90;
                    break;
                }
                if (result1 > result2) {
                    result1 = PositionalOrdering[position][ability];
                    result2 = PositionalOrdering[position][ability + 1];
                    PositionalOrdering[position][ability] = result2;
                    PositionalOrdering[position][ability + 1] = result1;
                }
            }
        }
    }
}

/*
================
BuildPlayerCurves

Makes up 250 curves of how a player's skills grow, which the players share: Time is how fast, 3 to 18, and Peak how much training goes by before
anything happens. Then sorts them, and the physiques as well.
================
*/
void BuildPlayerCurves(void)
{
    short curve;
    short size;
    short temp;

    for (curve = 0; curve < 250; curve++) {
        size = rand() % 20 + 8;
        temp = rand() % size;
        while (temp < 3 || temp > 18 || size - temp < 4) {
            size = rand() % 20 + 8;
            temp = rand() % size;
        }
        Curves[curve].Time = temp;
        Curves[curve].Length = size - temp;
        if (rand() % 3 == 1) {
            Curves[curve].Peak = 0;
        } else {
            Curves[curve].Peak = rand() % 600;
        }
    }
    OrderPlayerCurves();
    OrderPhysicalStats();
}

/*
================
BuildPositionalCurves

Which of the 250 curves each skill of a player takes, for each position and each of 250 levels of talent. The skills that a position needs take the
curve of the level itself or one near it, the others one of the lower ones by chance. Goalkeeping is always the worst curve for everybody else.
================
*/
void BuildPositionalCurves(void)
{
    short position;
    short curves;

    for (position = 0; position < 13; position++) {
        switch (position) {
        case 0:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Keeping[0] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Heading[0] = 0;
                    AbilityCurve[curves].Tackling[0] = 0;
                    AbilityCurve[curves].Passing[0] = 0;
                    AbilityCurve[curves].Shooting[0] = 0;
                    AbilityCurve[curves].Dribbling[0] = 0;
                    AbilityCurve[curves].Deadball[0] = 0;
                    AbilityCurve[curves].Control[0] = 0;
                } else {
                    AbilityCurve[curves].Heading[0] = rand() % curves / 2;
                    AbilityCurve[curves].Tackling[0] = rand() % curves / 8;
                    AbilityCurve[curves].Passing[0] = rand() % curves / 8;
                    AbilityCurve[curves].Shooting[0] = rand() % curves / 8;
                    AbilityCurve[curves].Dribbling[0] = rand() % curves / 8;
                    AbilityCurve[curves].Deadball[0] = rand() % curves / 8;
                    AbilityCurve[curves].Control[0] = rand() % curves / 2;
                }
            }
            break;
        case 1:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[1] = curves;
                AbilityCurve[curves].Passing[1] = curves / 2;
                AbilityCurve[curves].Control[1] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Heading[1] = 0;
                    AbilityCurve[curves].Shooting[1] = 0;
                    AbilityCurve[curves].Dribbling[1] = 0;
                    AbilityCurve[curves].Deadball[1] = 0;
                    AbilityCurve[curves].Keeping[1] = 0;
                } else {
                    AbilityCurve[curves].Heading[1] = rand() % curves / 2;
                    AbilityCurve[curves].Shooting[1] = rand() % curves / 2;
                    AbilityCurve[curves].Dribbling[1] = rand() % curves;
                    AbilityCurve[curves].Deadball[1] = rand() % curves;
                    AbilityCurve[curves].Keeping[1] = 0;
                }
            }
            break;
        case 2:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[2] = curves;
                AbilityCurve[curves].Heading[2] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[2] = 0;
                    AbilityCurve[curves].Dribbling[2] = 0;
                    AbilityCurve[curves].Deadball[2] = 0;
                    AbilityCurve[curves].Keeping[2] = 0;
                    AbilityCurve[curves].Control[2] = 0;
                    AbilityCurve[curves].Passing[2] = 0;
                } else {
                    AbilityCurve[curves].Shooting[2] = rand() % curves / 2;
                    AbilityCurve[curves].Dribbling[2] = rand() % curves / 8;
                    AbilityCurve[curves].Deadball[2] = rand() % curves;
                    AbilityCurve[curves].Keeping[2] = 0;
                    AbilityCurve[curves].Control[2] = rand() % curves / 2;
                    AbilityCurve[curves].Passing[2] = rand() % curves;
                }
            }
            break;
        case 3:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[3] = curves;
                AbilityCurve[curves].Passing[3] = curves / 2;
                AbilityCurve[curves].Control[3] = curves;
                AbilityCurve[curves].Dribbling[3] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[3] = 0;
                    AbilityCurve[curves].Deadball[3] = 0;
                    AbilityCurve[curves].Keeping[3] = 0;
                    AbilityCurve[curves].Heading[3] = 0;
                } else {
                    AbilityCurve[curves].Shooting[3] = rand() % curves / 2;
                    AbilityCurve[curves].Deadball[3] = rand() % curves;
                    AbilityCurve[curves].Keeping[3] = 0;
                    AbilityCurve[curves].Heading[3] = rand() % curves / 4;
                }
            }
            break;
        case 4:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[4] = curves;
                AbilityCurve[curves].Passing[4] = curves * 75 / 100;
                AbilityCurve[curves].Heading[4] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[4] = 0;
                    AbilityCurve[curves].Deadball[4] = 0;
                    AbilityCurve[curves].Keeping[4] = 0;
                    AbilityCurve[curves].Dribbling[4] = 0;
                    AbilityCurve[curves].Control[4] = 0;
                } else {
                    AbilityCurve[curves].Shooting[4] = rand() % curves / 4;
                    AbilityCurve[curves].Deadball[4] = rand() % curves;
                    AbilityCurve[curves].Keeping[4] = 0;
                    AbilityCurve[curves].Dribbling[4] = rand() % curves / 2;
                    AbilityCurve[curves].Control[4] = rand() % curves;
                }
            }
            break;
        case 5:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[5] = curves / 2;
                AbilityCurve[curves].Passing[5] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[5] = 0;
                    AbilityCurve[curves].Keeping[5] = 0;
                    AbilityCurve[curves].Dribbling[5] = 0;
                    AbilityCurve[curves].Control[5] = 0;
                    AbilityCurve[curves].Heading[5] = 0;
                    AbilityCurve[curves].Deadball[5] = 0;
                } else {
                    AbilityCurve[curves].Shooting[5] = rand() % curves;
                    AbilityCurve[curves].Keeping[5] = 0;
                    AbilityCurve[curves].Dribbling[5] = rand() % curves / 2;
                    AbilityCurve[curves].Control[5] = rand() % curves;
                    AbilityCurve[curves].Heading[5] = rand() % curves / 4;
                    AbilityCurve[curves].Deadball[5] = rand() % curves;
                }
            }
            break;
        case 6:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Tackling[6] = curves * 75 / 100;
                AbilityCurve[curves].Passing[6] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[6] = 0;
                    AbilityCurve[curves].Keeping[6] = 0;
                    AbilityCurve[curves].Dribbling[6] = 0;
                    AbilityCurve[curves].Control[6] = 0;
                    AbilityCurve[curves].Deadball[6] = 0;
                    AbilityCurve[curves].Heading[6] = 0;
                } else {
                    AbilityCurve[curves].Shooting[6] = rand() % curves / 2;
                    AbilityCurve[curves].Keeping[6] = 0;
                    AbilityCurve[curves].Dribbling[6] = rand() % curves / 8;
                    AbilityCurve[curves].Control[6] = rand() % curves / 2;
                    AbilityCurve[curves].Deadball[6] = rand() % curves / 2;
                    AbilityCurve[curves].Heading[6] = rand() % curves / 8;
                }
            }
            break;
        case 7:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Passing[7] = curves;
                AbilityCurve[curves].Control[7] = curves;
                AbilityCurve[curves].Deadball[7] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Shooting[7] = 0;
                    AbilityCurve[curves].Keeping[7] = 0;
                    AbilityCurve[curves].Heading[7] = 0;
                    AbilityCurve[curves].Tackling[7] = 0;
                    AbilityCurve[curves].Dribbling[7] = 0;
                } else {
                    AbilityCurve[curves].Shooting[7] = rand() % curves;
                    AbilityCurve[curves].Keeping[7] = 0;
                    AbilityCurve[curves].Heading[7] = rand() % curves / 8;
                    AbilityCurve[curves].Tackling[7] = rand() % curves / 4;
                    AbilityCurve[curves].Dribbling[7] = rand() % curves;
                }
            }
            break;
        case 8:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Passing[8] = curves;
                AbilityCurve[curves].Control[8] = curves;
                AbilityCurve[curves].Shooting[8] = curves;
                AbilityCurve[curves].Dribbling[8] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Keeping[8] = 0;
                    AbilityCurve[curves].Heading[8] = 0;
                    AbilityCurve[curves].Tackling[8] = 0;
                    AbilityCurve[curves].Deadball[8] = 0;
                } else {
                    AbilityCurve[curves].Keeping[8] = 0;
                    AbilityCurve[curves].Heading[8] = rand() % curves / 8;
                    AbilityCurve[curves].Tackling[8] = rand() % curves / 4;
                    AbilityCurve[curves].Deadball[8] = rand() % curves;
                }
            }
            break;
        case 9:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Passing[9] = curves;
                AbilityCurve[curves].Control[9] = curves;
                AbilityCurve[curves].Dribbling[9] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Tackling[9] = 0;
                    AbilityCurve[curves].Deadball[9] = 0;
                    AbilityCurve[curves].Keeping[9] = 0;
                    AbilityCurve[curves].Heading[9] = 0;
                    AbilityCurve[curves].Shooting[9] = 0;
                } else {
                    AbilityCurve[curves].Tackling[9] = rand() % curves / 2;
                    AbilityCurve[curves].Deadball[9] = rand() % curves;
                    AbilityCurve[curves].Shooting[9] = rand() % curves;
                    AbilityCurve[curves].Keeping[9] = 0;
                    AbilityCurve[curves].Heading[9] = rand() % curves / 8;
                }
            }
            break;
        case 10:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Passing[10] = curves;
                AbilityCurve[curves].Shooting[10] = curves;
                AbilityCurve[curves].Heading[10] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Keeping[10] = 0;
                    AbilityCurve[curves].Dribbling[10] = 0;
                    AbilityCurve[curves].Control[10] = 0;
                    AbilityCurve[curves].Deadball[10] = 0;
                    AbilityCurve[curves].Tackling[10] = 0;
                } else {
                    AbilityCurve[curves].Keeping[10] = 0;
                    AbilityCurve[curves].Dribbling[10] = rand() % curves / 8;
                    AbilityCurve[curves].Control[10] = rand() % curves;
                    AbilityCurve[curves].Deadball[10] = rand() % curves / 2;
                    AbilityCurve[curves].Tackling[10] = rand() % curves / 6;
                }
            }
            break;
        case 11:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Shooting[11] = curves;
                AbilityCurve[curves].Heading[11] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Tackling[11] = 0;
                    AbilityCurve[curves].Passing[11] = 0;
                    AbilityCurve[curves].Keeping[11] = 0;
                    AbilityCurve[curves].Dribbling[11] = 0;
                    AbilityCurve[curves].Control[11] = 0;
                    AbilityCurve[curves].Deadball[11] = 0;
                } else {
                    AbilityCurve[curves].Tackling[11] = rand() % curves / 8;
                    AbilityCurve[curves].Passing[11] = rand() % curves / 2;
                    AbilityCurve[curves].Keeping[11] = 0;
                    AbilityCurve[curves].Dribbling[11] = rand() % curves;
                    AbilityCurve[curves].Control[11] = rand() % curves;
                    AbilityCurve[curves].Deadball[11] = rand() % curves / 2;
                }
            }
            break;
        case 12:
            for (curves = 0; curves < 250; curves++) {
                AbilityCurve[curves].Shooting[12] = curves;
                AbilityCurve[curves].Control[12] = curves;
                AbilityCurve[curves].Dribbling[12] = curves;
                if (curves == 0) {
                    AbilityCurve[curves].Tackling[12] = 0;
                    AbilityCurve[curves].Passing[12] = 0;
                    AbilityCurve[curves].Keeping[12] = 0;
                    AbilityCurve[curves].Deadball[12] = 0;
                    AbilityCurve[curves].Heading[12] = 0;
                } else {
                    AbilityCurve[curves].Tackling[12] = rand() % curves / 8;
                    AbilityCurve[curves].Passing[12] = rand() % curves / 4;
                    AbilityCurve[curves].Keeping[12] = 0;
                    AbilityCurve[curves].Deadball[12] = rand() % curves / 2;
                    AbilityCurve[curves].Heading[12] = rand() % curves;
                }
            }
            break;
        }
    }
}

/*
================
OrderPhysicalStats

Sorts the 250 physiques once for each of the 13 positions, by what counts there: PhysicalOrdering[] has their numbers, the worst first
================
*/
void OrderPhysicalStats(void)
{
    short position;
    short ability;
    short sort;
    short result1;
    short result2;

    for (position = 0; position < 13; position++) {
        for (ability = 0; ability < 250; ability++) {
            PhysicalOrdering[position][ability] = ability;
        }
    }

    for (position = 0; position < 13; position++) {
        for (sort = 0; sort < 250; sort++) {
            for (ability = 0; ability < 249; ability++) {
                switch (position) {
                case 0:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Agility * 100;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Agility * 100;
                    break;
                case 1:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 100;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 100;
                    break;
                case 2:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 25;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 25;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Power * 75;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 75;
                    break;
                case 3:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 65;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 65;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Agility * 35;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Agility * 35;
                    break;
                case 4:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Power * 100;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 100;
                    break;
                case 5:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Power * 75;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 75;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Vision * 25;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Vision * 25;
                    break;
                case 6:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Power * 100;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 100;
                    break;
                case 7:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Vision * 100;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Vision * 100;
                    break;
                case 8:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 50;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 50;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Power * 50;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 50;
                    break;
                case 9:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 75;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 75;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Agility * 25;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Agility * 25;
                    break;
                case 10:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 20;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 20;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Power * 80;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 80;
                    break;
                case 11:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 50;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 50;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Power * 50;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 50;
                    break;
                case 12:
                    result1 = PhysicalStats[PhysicalOrdering[position][ability]].Pace * 60;
                    result2 = PhysicalStats[PhysicalOrdering[position][ability + 1]].Pace * 60;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Power * 20;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Power * 20;
                    result1 += PhysicalStats[PhysicalOrdering[position][ability]].Agility * 20;
                    result2 += PhysicalStats[PhysicalOrdering[position][ability + 1]].Agility * 20;
                    break;
                }
                if (result1 > result2) {
                    result1 = PhysicalOrdering[position][ability];
                    result2 = PhysicalOrdering[position][ability + 1];
                    PhysicalOrdering[position][ability] = result2;
                    PhysicalOrdering[position][ability + 1] = result1;
                }
            }
        }
    }
}

/*
================
OrderPlayerCurves

Sorts the 250 curves by what a player has gained on them after a long training, the least first
================
*/
void OrderPlayerCurves(void)
{
    short curve;
    short curve_sort;
    short value;      // our name
    short length;     // our name
    short time;       // our name
    short peak;       // our name

    for (curve_sort = 0; curve_sort < 250; curve_sort++) {
        for (curve = 0; curve < 249; curve++) {
            value = CalculateAbilityCurve(curve, 728);
            if (CalculateAbilityCurve(curve + 1, 728) < value) {
                length = Curves[curve].Length;
                time = Curves[curve].Time;
                peak = Curves[curve].Peak;
                Curves[curve].Length = Curves[curve + 1].Length;
                Curves[curve].Time = Curves[curve + 1].Time;
                Curves[curve].Peak = Curves[curve + 1].Peak;
                Curves[curve + 1].Length = length;
                Curves[curve + 1].Time = time;
                Curves[curve + 1].Peak = peak;
            }
        }
    }
}

/*
================
UnLoadCorrectStatsForNation

Gives back the memory of LoadCorrectStatsForNation()
================
*/
void UnLoadCorrectStatsForNation(void)
{
    FreeConversion();
}

/*
================
LoadCorrectStatsForNation

Loads the lists of players and clubs from the disc, into PlayerData[] and ClubData[]
================
*/
void LoadCorrectStatsForNation(void)
{
    Convert();
}

/*
================
BuildPlayerStructures

Makes the players of a new game: everybody in PlayerData[] who comes from the country that the player manages, plays for a club and is good enough,
and then the squads of all other countries. A player's rating decides which of the made-up skills, physiques and personalities he gets.
================
*/
void BuildPlayerStructures(void)
{
    short player;
    short player_index;
    short temp;
    short i;

    DayNo = 0;
    ClearInjuryStructure();
    BuildPersonalityStats();
    BuildPhysicalStats();
    BuildAbilityStats();
    BuildPlayerCurves();
    BuildPositionalCurves();

    player = 2;
    player_index = 0;
    while (player_index < TotalNumPlayers) {
        PlayerData[player_index].rating = PlayerData[player_index].rating * PlayerData[player_index].rating / 80;
        if (PlayerData[player_index].club >= 0 && PlayerData[player_index].club < MAX_TEAMS && PlayerData[player_index].nationality == Base &&
                PlayerData[player_index].rating > 19 && PlayerData[player_index].position != POSITION_MANAGER) {
            ACTIVE_PLAYERS = player + 1;
            ALL_PLAYERS_TOTAL = player + 1;

            temp = PlayerData[player_index].rating;
            temp *= 63;
            temp /= 100;
            SetReputation(player, temp);
            for (i = 0; i < MAX_TEAMS; i++) {
                if (ClubData[i].club_no == PlayerData[player_index].club) {
                    temp = ClubData[i].rating * 31 / 100;
                    break;
                }
            }
            SetPlayerClubRep(player, temp);

            temp = PlayerData[player_index].initial;
            temp = toupper(temp);
            temp -= 'A';
            temp++;
            SetInitial(player, temp);
            strcpy(PlayerPermanent[player].Surname, PlayerData[player_index].surname);
            PlayerPermanent[player].SkinColour = PlayerData[player_index].skin;
            PlayerPermanent[player].HairColour = PlayerData[player_index].hair_colour;
            PlayerPermanent[player].HairStyle = PlayerData[player_index].hair_style;
            i = Year - (PlayerData[player_index].year_of_birth + 1900) - 16;
            temp = PlayerData[player_index].club;
            SetAge(player, i);
            SetGoals(player, 0);
            SetApps(player, 0);
            SetFatigue(player, 0);
            SetFitness(player, 50);
            SetCaptain(player, 0);
            SetDisPoints(player, 0);
            SetSuspended(player, 0);
            SetInjuryFlag(player, 0);
            SetIntSquad(player, 0);

            SetClub(player, temp);
            SetNationality(player, PlayerData[player_index].nationality);
            SetPerformance(player, 0);
            SetShirt(player, 0);
            SetupPosition(player, player_index, 0);
            SetupSide(player, player_index);
            SetupPhysicalStats(player, PlayerData[player_index].rating / 2);
            SetupPersonalityStats(player, GetNationality(player), PlayerData[player_index].rating / 2);

            SetMorale(player, 60);
            SetIntDuty(player, 0);
            PlayerPermanent[player].Tactic = TacticFrequency[rand() % 20];
            SetReputation(player, GetAbilityCurve(player) / 12);
            SetReputation(player, GetAge(player) * GetClubReputation(GetClub(player)) / 24);
            SetReputation(player, GetClubReputation(GetClub(player)) / 4 + GetReputation(player));
            if (PlayerPermanent[player].Tactic > 5) {
                PlayerPermanent[player].Tactic = 0;
            }
            SetAbilityStats(player, GetRandomAbilityStats(player, PlayerData[player_index].rating));
            SetAbilityCurve(player, FindAbility(player, PlayerData[player_index].rating, PlayerData[player_index].international));
            player++;
        }
        player_index++;
    }
    ACTIVE_PLAYERS = player;
    ALL_PLAYERS_TOTAL = player;
    BuildExtraPlayerStructures();
}

/*
================
SetUpInitialWages

Clears two clauses in the contracts of all squads, and takes two years off some that last for three or more
================
*/
void SetUpInitialWages(void)
{
    short i;
    short p;

    for (i = 0; i < 250; i++) {
        GetSquad(i);
        for (p = 0; p < SquadSize; p++) {
            if (Squad[p]) {
                SetClause3(Squad[p], 0);
                SetClause8(Squad[p], 0);
            }
            if (rand() % 100 > 20) {
                if (GetContract(Squad[p]) > 35) {
                    SetContract(Squad[p], GetContract(Squad[p]) - 24);
                }
            }
        }
    }
}

/*
================
CreateFakePlayer

Does nothing
================
*/
void CreateFakePlayer(short player, short surname)
{
}

/*
================
SetUpManagerTactic

Meant to find the tactic that a team plays, but it never looks at the clubs' entries, only at the one behind the last
================
*/
short SetUpManagerTactic(short player, short team)
{
    short loop;
    short temp;

    for (temp = 0; temp < MAX_TEAMS; temp++) {
    }
    for (loop = 0; loop < 250; loop++) {
        if (ClubData[temp].club_no == team) {    // BUG: temp is MAX_TEAMS, one behind the last club
            return ClubData[temp].tactics;
        }
    }
    return 0;
}

/*
================
SetupPosition

Gives a player his position. In PlayerData[] 14, 15 and 16 are a defender, midfielder and forward without a certain place, who gets one by chance,
from 17 on he manages his club as well, and 13 is a manager, who gets a position by chance when mode is 0.
================
*/
void SetupPosition(short player, short player_index, short mode)
{
    short position;

    position = PlayerData[player_index].position;
    if (position == 14) {
        position = rand() % 10;
        position = DefenderCreationType[position];
    } else if (position == 15) {
        position = rand() % 10;
        position = MidfieldCreationType[position];
    } else if (position == 16) {
        position = rand() % 10;
        position = ForwardCreationType[position];
    } else if (position > 16) {
        SetPManager(player, 1);
        position -= 17;
    } else if (position == POSITION_MANAGER) {
        SetManager(player, 1);
        if (mode == 0) {
            position = rand() % 13;
        }
    }
    SetPosition(player, position);
}

/*
================
SetupSide

How well a player gets on in the middle, on the left and on the right, 0 to 3 each. In PlayerData[] his side is 1 for the left, 2 for the right, 3 for
both, 4 for unknown, which is decided by chance, and anything else for the middle.
================
*/
void SetupSide(short player, short player_index)
{
    short side;
    short position;

    position = GetRealPosition(player);
    side = PlayerData[player_index].side;
    if (position == POSITION_KEEPER) {
        SetCentre(player, 3);
        SetLeft(player, 0);
        SetRight(player, 0);
        return;
    }

    if (side == 4) {
        if (position == 1 || position == 3 || position == 9) {
            side = rand() % 3;
            side++;
        } else {
            if (rand() % 3 == 0) {
                side = rand() % 3;
                side++;
            } else {
                SetCentre(player, 3);
                SetLeft(player, rand() % 4);
                SetRight(player, rand() % 4);
                return;
            }
        }
    }

    if (side == 2) {
        SetCentre(player, rand() % 3);
        SetLeft(player, 0);
        SetRight(player, 3);
    } else if (side == 1) {
        SetCentre(player, rand() % 3);
        SetLeft(player, 3);
        SetRight(player, 0);
    } else if (side == 3) {
        SetCentre(player, rand() % 3);
        SetLeft(player, 3);
        SetRight(player, 3);
    } else {
        SetCentre(player, 3);
        SetLeft(player, 0);
        SetRight(player, 0);
    }

    if (position == 2 || position == 6 || position == 11) {
        SetCentre(player, 3);
    }
    if (position == 2 || position == 6 || position == 11) {
        SetCentre(player, 3);
    }
}

/*
================
SetupPersonalityStats

Gives a player the next of the 250 personalities whose intelligence is at least rating, or the last one that was looked at when none is. nation isn't
used.
================
*/
void SetupPersonalityStats(short player, short nation, short rating)
{
    static int index = 0;
    short timeout;
    short fail;

    timeout = 0;
    while (1) {
        fail = 0;
        if (PersonalityStats[index].Intelligence < rating) {
            fail = 1;
        }
        if (fail) {
            index++;
            timeout++;
        }
        if (index > 249) {
            index = 0;
        }
        if (fail == 0 || timeout > 249) {
            break;
        }
    }
    PlayerPermanent[player].PersonalityStats = index;
    index++;
}

/*
================
SetupPhysicalStats

Gives a player one of the 250 physiques, by chance from those that suit his position as well as his quality says, 0 to 50
================
*/
void SetupPhysicalStats(short player, short quality)
{
    if (player == 1266) {
        printf("");
    }
    switch (GetRealPosition(player)) {
    case 0:
        SetPhysicalStats(player, PhysicalOrdering[0][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 1:
        SetPhysicalStats(player, PhysicalOrdering[1][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 3:
        SetPhysicalStats(player, PhysicalOrdering[3][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 4:
        SetPhysicalStats(player, PhysicalOrdering[4][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 2:
        SetPhysicalStats(player, PhysicalOrdering[2][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 5:
        SetPhysicalStats(player, PhysicalOrdering[5][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 6:
        SetPhysicalStats(player, PhysicalOrdering[6][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 7:
        SetPhysicalStats(player, PhysicalOrdering[7][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 8:
        SetPhysicalStats(player, PhysicalOrdering[8][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 9:
        SetPhysicalStats(player, PhysicalOrdering[9][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 10:
        SetPhysicalStats(player, PhysicalOrdering[10][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 11:
        SetPhysicalStats(player, PhysicalOrdering[11][quality + 26 + quality + rand() % 12 * 2]);
        break;
    case 12:
        SetPhysicalStats(player, PhysicalOrdering[12][quality + 26 + quality + rand() % 12 * 2]);
        break;
    }
}

/*
================
PrintDebugCurves

Does nothing
================
*/
void PrintDebugCurves(void)
{
}

/*
================
PrintPlayerStats

Does nothing
================
*/
void PrintPlayerStats(void)
{
}

/*
================
PrintPlayerAgeing

Does nothing
================
*/
void PrintPlayerAgeing(short player)
{
}

/*
================
PrintTeamAverages

Does nothing
================
*/
void PrintTeamAverages(void)
{
}

/*
================
PrintDebugSquad

Does nothing
================
*/
void PrintDebugSquad(short Team)
{
}

/*
================
StatErrorCheck

Does nothing
================
*/
void StatErrorCheck(short Player, short Player_Index)
{
}

/*
================
ClearLoanStructure
================
*/
void ClearLoanStructure(void)
{
    short loan;

    for (loan = 0; loan < 200; loan++) {
        LoanInfo[loan].Player = -1;
        LoanInfo[loan].LoanClub = 255;
        LoanInfo[loan].LoanWeeks = 0;
    }
}

/*
================
ClearInjuryStructure

Makes all active players healthy
================
*/
void ClearInjuryStructure(void)
{
    short player;

    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        SetInjuryFlag(player, 0);
        SetInjuryTime(player, 0);
        SetInjuryType(player, 0);
    }
}

short Ability_best = 0;
short Ability_best_curve = -1;

/*
================
FindAbility

The level of talent, 0 to 249, whose curves make a player with these skills and this age as good as his rating says: the one that brings him nearest
to a fifth more, without going over it. The skill that counts is the main one of his position. Int isn't used.
================
*/
short FindAbility(short Player, short Rating, short Int)
{
    Ability_best = 0;
    Ability_best_curve = -1;
    if (Player == 1270) {
        printf("");
    }
    Ability_ability = Rating * 250 / 100;
    for (Ability_curve = 0; Ability_curve < Ability_ability; Ability_curve += 2) {
        if (GetRealPosition(Player) == POSITION_KEEPER) {
            Ability_curve2 = AbilityCurve[Ability_curve].Keeping[GetRealPosition(Player)];
            Ability_temp = AbilityStats[GetAbilityStats(Player)].Keeping;
        } else if (GetRealPosition(Player) < 5) {
            Ability_curve2 = AbilityCurve[Ability_curve].Tackling[GetRealPosition(Player)];
            Ability_temp = AbilityStats[GetAbilityStats(Player)].Tackling;
        } else if (GetRealPosition(Player) < 10) {
            Ability_curve2 = AbilityCurve[Ability_curve].Passing[GetRealPosition(Player)];
            Ability_temp = AbilityStats[GetAbilityStats(Player)].Passing;
        } else {
            Ability_curve2 = AbilityCurve[Ability_curve].Shooting[GetRealPosition(Player)];
            Ability_temp = AbilityStats[GetAbilityStats(Player)].Shooting;
        }
        Ability_temp += CalculateAbilityCurve(Ability_curve2, GetTraining(Player) / 2);
        if (Ability_temp <= Rating * 120 / 100) {
            if (Ability_temp > Ability_best) {
                Ability_best = Ability_temp;
                Ability_best_curve = Ability_curve;
            }
        }
    }

    Ability_ability = Ability_best_curve;
    if (Ability_ability > 249) {
        Ability_ability = 249;
    }
    return Ability_ability;
}

/*
================
FindAgentPlayer

One of the last 50 active players, by chance, if he belongs to club 251; 0 if fifty tries find none
================
*/
short FindAgentPlayer(void)
{
    short i;
    short player;    // our name

    for (i = 0; i < 50; i++) {
        player = rand() % 50;
        if (GetClub(ACTIVE_PLAYERS - 50 + player) == 251) {
            return ACTIVE_PLAYERS - 50 + player;
        }
    }
    return 0;
}

/*
================
CreateAgentPlayers

Makes room for 50 more active players. CreateAgentPlayer() was to fill it, but does nothing in this game.
================
*/
void CreateAgentPlayers(void)
{
    short i;

    for (i = 0; i < 50; i++) {
        ACTIVE_PLAYERS++;
        ALL_PLAYERS_TOTAL++;
        printf("(5) ALL_PLAYERS_TOTAL = %d\n", ALL_PLAYERS_TOTAL);
        CreateAgentPlayer(ACTIVE_PLAYERS - 1, i);
    }
}

/*
================
BuildExtraPlayerStructures

Makes the squads of all countries but the one that the player manages, up to 23 players each, from DefaultWorld[]. Their club has the number of the
country, plus 1.
================
*/
void BuildExtraPlayerStructures(void)
{
    short i;
    short j;
    short player;

    player = ACTIVE_PLAYERS;
    printf("\n--------------it is %d", PlayerInfo[17].IntSquad);
    for (i = 0; i < 111; i++) {
        if (i != Base) {
            for (j = 0; j < 23; j++) {
                ACTIVE_PLAYERS = player + 1;
                ALL_PLAYERS_TOTAL = player + 1;
                if (DefaultWorld[i][j].nationality >= 0) {
                    SetInitial(player, toupper(DefaultWorld[i][j].initial) - 64);
                    strcpy(PlayerPermanent[player].Surname, DefaultWorld[i][j].surname);
                    PlayerPermanent[player].SkinColour = DefaultWorld[i][j].skin;
                    PlayerPermanent[player].HairColour = DefaultWorld[i][j].hair_colour;
                    PlayerPermanent[player].HairStyle = DefaultWorld[i][j].hair_style;
                    SetAge(player, Year - (DefaultWorld[i][j].year_of_birth + 1900) - 16);
                    SetGoals(player, 0);
                    SetApps(player, 0);
                    SetFatigue(player, 0);
                    SetFitness(player, 50);
                    SetCaptain(player, 0);
                    SetDisPoints(player, 0);
                    SetSuspended(player, 0);
                    SetInjuryFlag(player, 0);
                    SetIntSquad(player, 1);

                    SetClub(player, i + 1);
                    SetNationality(player, DefaultWorld[i][j].nationality);
                    SetPerformance(player, 0);
                    SetShirt(player, 0);
                    SetPosition(player, DefaultWorld[i][j].position);
                    SetupPhysicalStats(player, DefaultWorld[i][j].rating / 2);
                    SetupPersonalityStats(player, GetNationality(player), DefaultWorld[i][j].rating / 2);

                    SetMorale(player, 60);
                    SetIntDuty(player, 0);
                    PlayerPermanent[player].Tactic = TacticFrequency[rand() % 20];
                    SetReputation(player, GetAbilityCurve(player) / 12);
                    SetReputation(player, GetAge(player) * GetClubReputation(GetClub(player)) / 24);
                    SetReputation(player, GetClubReputation(GetClub(player)) / 4 + GetReputation(player));
                    if (PlayerPermanent[player].Tactic > 5) {
                        PlayerPermanent[player].Tactic = 0;
                    }
                    SetAbilityStats(player, GetRandomAbilityStats(player, DefaultWorld[i][j].rating));
                    SetAbilityCurve(player, FindAbility(player, DefaultWorld[i][j].rating, DefaultWorld[i][j].international));
                    player++;
                }
            }
        }
    }
    ACTIVE_PLAYERS = player;
    ALL_PLAYERS_TOTAL = player;
}

/*
================
CreateAgentPlayer

Does nothing
================
*/
void CreateAgentPlayer(short Player, short Index)
{
}

static int ReturnToError = 0;

/*
================
DebugEscape

Reports a mistake in the game's data and stops there, until somebody sets ReturnToError with a debugger
================
*/
void DebugEscape(void)
{
    printf("\n \n IT'S CRASHED IT's CRASHED\n\n");
    while (ReturnToError == 0) {
        VSync();
    }
    printf("");
}

/*
================
SetupDefaultTeams

Calls up England's first squad, DefaultEngland[]
================
*/
void SetupDefaultTeams(void)
{
    short i;

    for (i = 0; i < 32; i++) {
        if (DefaultEngland[i] >= 0) {
            SetIntSquad(DefaultEngland[i], 1);
        }
    }
}

/*
================
ValidPlayer

If an entry of PlayerData[] is a player of the managed country without a club, whose number is 254 or -2. cut_off isn't used.
================
*/
short ValidPlayer(short player_index, short cut_off)
{
    if (PlayerData[player_index].club >= 0 || PlayerData[player_index].nationality == Base) {
        if ((PlayerData[player_index].club == 254 || PlayerData[player_index].club == -2) && PlayerData[player_index].nationality == Base) {
            return 1;
        }
    }
    return 0;
}
