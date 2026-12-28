// players.c -- what time does to the players: suspensions, birthdays, injuries and illnesses
// The rows 1 to 7 of SickInjuries[] are illnesses, 8 to 36 injuries.

#include "common.h"

char InitialTable[30] = {
    'A', 'A', 'B', 'C', 'C', 'D', 'D', 'F', 'G', 'G', 'H', 'I', 'J', 'J', 'K',
    'L', 'M', 'M', 'N', 'N', 'O', 'P', 'P', 'R', 'S', 'S', 'T', 'T', 'W', 'V'
};
short AgeReputationTable[] = {
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 90, 80, 70, 60, 40, 20, 10, 10, 10,
    10
};
static short ContractResult;

/*
================
PlayerDecisions

What happens to the players on each day
================
*/
void PlayerDecisions(void)
{
    PlayerSickness();
}

/*
================
AgeSuspensions

One match less to miss for the suspended players of a team, with a message about everybody who may play again. For the player's own team all players
of the country count, for others those of Squad[].
================
*/
void AgeSuspensions(short Club)
{
    short player;
    short suspended;

    if (Club != Base) {
        for (player = 0; player < SquadSize; player++) {
            if (GetClub(Squad[player]) == Club) {
                suspended = GetSuspended(Squad[player]);
                if (suspended) {
                    suspended--;
                    SetSuspended(Squad[player], suspended);
                    if (suspended == 0) {
                        SetMessage(Club, -1, Squad[player], -1, -1, -1, -1, -1, GetSuspended(Squad[player]), -1);
                        DoWaynesMessageBox(Make_Msg(78), 0, 2, Club, -1);
                    }
                }
            }
        }
    } else {
        for (player = 0; player < ACTIVE_PLAYERS; player++) {
            if (GetNationality(player) == Base) {
                suspended = GetSuspended(player);
                if (suspended) {
                    suspended--;
                    SetSuspended(player, suspended);
                    if (suspended == 0) {
                        SetMessage(Club, -1, player, -1, -1, -1, -1, -1, GetSuspended(player), -1);
                        DoWaynesMessageBox(Make_Msg(78), 0, 2, Club, -1);
                    }
                }
            }
        }
    }
}

/*
================
AgePlayers

All players become a year older and lose their disciplinary points. What becomes of those who are too old or whom nobody wants (the transfer list, or
a new life as a manager) is worked out as well, but most of it isn't stored: this game has no club football any more.
================
*/
void AgePlayers(void)
{
    short player;
    short age;
    short managers;    // BUG: nothing sets it before it is counted up

    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (player == 1) {
            SetReputation(player, 0);
            SetExperience(player, 0);
        } else {
            if (player < 1 && GetPosition(player) == POSITION_MANAGER) {
                age = GetAge(player);
                if (GetPManager(player)) {
                    age++;
                    SetAge(player, age);
                }
            } else {
                age = GetAge(player);
                age++;
                SetAge(player, age);
            }

            if (player < 1 && GetPosition(player) != POSITION_MANAGER && age > 23) {
                SetManager(player, 1);
                managers++;
            }

            SetGamesWithoutCard(player, 0);
            SetTxList(player, 0);
            SetLoanList(player, 0);
            SetBidCount(player, 0);
            SetDisPoints(player, 0);
            if (GetPosition(player) != POSITION_MANAGER) {
                if ((GetContract(player) == 0 || age > 24) && (FindCheckRealValuation(player) == 0 || age > 24)) {
                    if (age < 14) {
                        SetReserveFlag(player, 0);
                        SetWage(player, 1);
                        SetTxList(player, 1);
                        SetSaleStatus(player, 0);
                    } else if (GetPManager(player) && GetCaretaker(player) == 0) {
                        SetManager(player, 1);
                        managers++;
                        SetMessage(GetClub(player), -1, player, -1, -1, -1, -1, -1, GetAge(player) + 16, -1);
                        DoWaynesMessageBox(Make_Msg(28), 0, 2, GetClub(player), -1);
                    } else if (managers < 114) {
                        if (GetPersonalityStat(player, STAT_INTELLIGENCE) > 80) {
                            managers++;
                        }
                    } else if (managers < 134) {
                        if (GetReputation(player) + GetExperience(player) > 80) {
                            managers++;
                        }
                    }
                }
                if (age == 2 && GetClub(player) == 254) {
                    SetClub(player, 255);
                    SetReserveFlag(player, 0);
                    SetWage(player, 1);
                    SetTxList(player, 1);
                    SetSaleStatus(player, 0);
                }
            } else if (player > 1) {
                if (age < 47) {
                    SetApps(player, (GetClub(player) & 31) + 16);
                }
            }
        }
    }
}

/*
================
AgeInjuries

A day in the life of the injured. They get better by chance, a day at a time, and faster with an illness than with an injury; somebody with a
contagious illness can pass it on. A message tells when a player is fit again.
================
*/
void AgeInjuries(void)
{
    short player;
    short injury_length;
    short fitness;
    short chance;
    short physio_effect;

    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        chance = 7;
        injury_length = GetInjuryTime(player);
        if (injury_length) {
            physio_effect = 0;
            if (player < 0 || player >= ACTIVE_PLAYERS) {
                SetInjuryTime(player, 0);
                SetInjuryType(player, 0);
            } else {
                if (GetPhysioContract(GetClub(player))) {
                    physio_effect = GetPhysio(GetClub(player));
                }
                if (GetFaithContract(GetClub(player))) {
                    if (rand() % 3 == 0) {
                        chance--;
                    }
                }
                if (rand() % 40 < physio_effect) {
                    chance--;
                }
                if (GetInjuryType(player) < 8) {
                    chance -= 2;
                }

                if (rand() % chance == 1) {
                    injury_length--;
                    if (SickInjuries[GetInjuryType(player)].Contagious) {
                        AnyDiseaseSpreading(player, GetInjuryType(player));
                    }
                } else if (rand() % 100 < 30) {
                    fitness = GetFitness(player);
                    if (fitness) {
                        fitness--;
                    }
                    SetFitness(player, fitness);
                }

                SetInjuryTime(player, injury_length);
                if (injury_length == 0) {
                    if (GetClub(player) < 250) {
                        if (GetInjuryType(player) < 1) {
                            SetMessage(GetClub(player), -1, player, -1, -1, -1, PMW_GetPositionType(player) + 300, -1, GetAge(player) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(56), 0, 2, GetClub(player), -1);
                        } else if (GetInjuryType(player) < 8) {
                            SetMessage(GetClub(player), -1, player, -1, -1, -1, PMW_GetPositionType(player) + 300,
                                    GetInjuryType(player) + 360, GetAge(player) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(58), 0, 2, GetClub(player), -1);
                        } else {
                            SetMessage(GetClub(player), -1, player, -1, -1, -1, PMW_GetPositionType(player) + 300,
                                    GetInjuryType(player) + 360, GetAge(player) + 16, -1);
                            DoWaynesMessageBox(Make_Msg(57), 0, 2, GetClub(player), -1);
                        }
                    }
                    SetInjuryTime(player, 0);
                    SetInjuryType(player, 0);
                    SetInjuryFlag(player, 0);
                }
            }
        }
    }
}

/*
================
PlayerSickness

Players rest a little each day, and now and then one falls ill. The more resilient he is, the less often.
================
*/
void PlayerSickness(void)
{
    short disease;
    short player;
    short chance;
    short time;

    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (GetClub(player) < 250) {
            SetFatigue(player, GetFatigue(player) - rand() % 6);
            if (GetPosition(player) != POSITION_MANAGER) {
                if (GetInjuryFlag(player) == 0) {
                    SetFitness(player, GetFitness(player) + 1 + rand() % 2);
                    if (rand() % (GetPhysicalStat(player, STAT_RESILIENCE) + 1) == 0) {
                        disease = rand() % 7 + 1;
                        chance = SickInjuries[disease].Chance;
                        time = SickInjuries[disease].InjuryTime * 2;
                        time = time / 2 + rand() % time;
                        if (chance > 1) {
                            chance /= 4;
                        }
                        if (rand() % chance == 0) {
                            SetInjury(player, time, disease, 0);
                        }
                    }
                }
            }
        }
    }
}

/*
================
SetInjury

Enters an injury or illness of an active player: Time is how long, Type is the row of SickInjuries[]. How isn't used.
================
*/
void SetInjury(short Player, short Time, short Type, short How)
{
    if (Player < ACTIVE_PLAYERS) {
        SetInjuryFlag(Player, 1);
        SetInjuryTime(Player, Time);
        SetInjuryType(Player, Type);
    }
}

/*
================
AnyDiseaseSpreading

A contagious illness can go over to other players of the same club, the resilient ones less often
================
*/
void AnyDiseaseSpreading(short Player, short Disease)
{
    short player;
    short club;
    short chance;
    short time;

    club = GetClub(Player);
    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (player != Player) {
            if (GetClub(player) == club) {
                if (GetPosition(player) != POSITION_MANAGER) {
                    if (GetInjuryFlag(player) == 0) {
                        if (rand() % (GetPhysicalStat(player, STAT_RESILIENCE) / 2 + 1) == 0) {
                            chance = SickInjuries[Disease].Chance / 4;
                            time = SickInjuries[Disease].InjuryTime * 2;
                            time = time / 2 + rand() % time;
                            if (rand() % chance == 0) {
                                SetInjury(player, time, Disease, 0);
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
PlayerInjuriesGAME

A player is hurt in a match. Nothing happens while the national team is together, from the day on which the squad is picked to its match. The value of
Injury isn't used.
================
*/
void PlayerInjuriesGAME(short Player, short Injury, short Club)
{
    short time;
    short comp;    // our name

    Injury = rand() % 29 + 8;
    time = SickInjuries[Injury].InjuryTime * 2;
    time = time / 2 + rand() % time;
    comp = PMW_GetNextFixtureComp(Club);
    if (comp >= FIXTURE_TRAINING && comp <= FIXTURE_WORLDCUP_FINAL) {
        if (PMW_GetLastFixtureComp(Club) == FIXTURE_PICK_SQUAD || PMW_GetLastFixtureComp(Club) == FIXTURE_PICK_FINALS_SQUAD ||
                PMW_GetLastFixtureComp(Club) == FIXTURE_TRAINING || PMW_GetTodaysFixtureComp(Club) == FIXTURE_PICK_SQUAD ||
                PMW_GetTodaysFixtureComp(Club) == FIXTURE_PICK_FINALS_SQUAD || PMW_GetTodaysFixtureComp(Club) == FIXTURE_TRAINING ||
                PMW_GetTodaysFixtureComp(Club) > FIXTURE_TRAINING) {
            return;
        }
    }
    SetInjury(Player, time, Injury, 0);
}

/*
================
PlayerInjuries

A player can be hurt in training, the resilient ones less often. In a team of 20 or fewer it is never a long injury. How isn't used.
================
*/
void PlayerInjuries(short Player, short How)
{
    short injury;
    short chance;
    short time;

    if (rand() % (GetPhysicalStat(Player, STAT_RESILIENCE) / 2 + 1)) {
        return;
    }

    injury = rand() % 29 + 8;
    chance = SickInjuries[injury].Chance / 2;
    time = SickInjuries[injury].InjuryTime * 2;
    time = time / 2 + rand() % time;
    if (chance > 1) {
        chance /= 4;
    }
    if (rand() % chance == 0) {
        if (TempTeamSize[GetClub(Player)] > 20 || time < 6) {
            SetInjury(Player, time, injury, 1);
        }
    }
}
