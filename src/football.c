// football.c -- what the pause menus ask about the match and change in it: players, takers, substitutions, statistics

#include "common.h"

short FootballTeam;
short Football_MenuOption;
short Football_SubstitutionsAllowed;
short Football_AwaitingSubstitution[2];
static short TopInvolvement;

/*
================
Football_GetPlayersPosition

The place of a player of the team in its line-up, from 0 to 15, with the substitutes last. Reports an error and gives -1 when there is none.
================
*/
short Football_GetPlayersPosition(short Team, short Player)
{
    short found;

    for (found = 0; found < 16; found++) {
        if (position_swap_table[Team][found] == Player + Team * 16) {
            return found;
        }
    }
    ExitPrintf("Football_GetPlayersPosition: invalid watch game no %d\n", Player);
    return -1;
}

/*
================
Football_GetPlayerInPosition

The player at a place of the line-up, counted within the team from 0 to 15
================
*/
short Football_GetPlayerInPosition(short Team, short Position)
{
    return position_swap_table[Team][Position] - Team * 16;
}

/*
================
Football_SubsUsed

The substitutions that the team has made in this match
================
*/
short Football_SubsUsed(short Team)
{
    return no_subs[Team];
}

/*
================
Football_PlayerSurname

The name of a player of the team
================
*/
char *Football_PlayerSurname(short Team, short Player)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();
    return Info->TeamInfo[Team].PlayerInfo[Player].Name;
}

/*
================
Football_PlayerHasPlayed

Whether the player has taken part in this match
================
*/
short Football_PlayerHasPlayed(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    return sprite[found].Performance != 0;
}

/*
================
Football_PlayerHasPlayedInGoal

Whether the player has been in goal in this match
================
*/
short Football_PlayerHasPlayedInGoal(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    return sprite[found].PlayedInGoal;
}

/*
================
Football_PlayerHasPlayedOutfield

Whether the player has played outside the goal in this match
================
*/
short Football_PlayerHasPlayedOutfield(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    return sprite[found].PlayedOutfield;
}

/*
================
Football_GetPlayerMatchRecord

Collects all that is known about a player in this match for the pages of statistics. GroundCovered, WorkRate and Involvement are percentages of the
best value of all players, but at most 95.
================
*/
void Football_GetPlayerMatchRecord(Football_PlayerMatchRecordT *Record, short Team, short Player)
{
    short found;
    int TopGroundCovered;
    int TopWorkRate;
    short TopInvolvement;
    short i;

    TopGroundCovered = 1;
    TopWorkRate = 1;
    TopInvolvement = 1;

    for (found = 0; found < 32; found++) {
        if (sprite[found].GroundCovered > TopGroundCovered) {
            TopGroundCovered = sprite[found].GroundCovered;
        }
        if (sprite[found].WorkRate > TopWorkRate) {
            TopWorkRate = sprite[found].WorkRate;
        }
        if (sprite[found].Involvement > TopInvolvement) {
            TopInvolvement = sprite[found].Involvement;
        }
    }

    found = Player + Team * 16;
    Record->PlayerNo = sprite[found].RealNo;
    Record->Fatigue = sprite[found].Fatigue;
    Record->Injured = sprite[found].Injured;
    Record->GroundCovered = (long) sprite[found].GroundCovered * 95 / TopGroundCovered;
    Record->WorkRate = (long) sprite[found].WorkRate * 95 / TopWorkRate;
    Record->Involvement = sprite[found].Involvement * 95 / TopInvolvement;
    Record->Performance = CalcGamePerformance(EndGame, found);
    Record->Touches = sprite[found].Touches;
    Record->Assists = sprite[found].Assists;
    Record->GotTackled = sprite[found].GotTackled;
    Record->PassesReceived = sprite[found].PassesReceived;
    Record->CrossesReceivedSetPiece = sprite[found].CrossesReceivedSetPiece;
    Record->CrossesReceivedOpenPlay = sprite[found].CrossesReceivedOpenPlay;
    Record->ControlledBall = sprite[found].ControlledBall;
    Record->ShotsOnTarget = sprite[found].ShotsOnTarget;
    Record->ShotsOffTarget = sprite[found].Shots - sprite[found].ShotsOnTarget;
    Record->MissedSitters = sprite[found].MissedSitters;
    Record->MissedPens = sprite[found].MissedPens;
    Record->Goals = sprite[found].GoalsScored;
    Record->SoloGoals = sprite[found].SoloGoalsScored;
    Record->OwnGoals = sprite[found].OwnGoalsScored;
    Record->CompletedPasses = sprite[found].CompletedPasses;
    Record->PoorPasses = sprite[found].Passes - sprite[found].CompletedPasses;

    // the match counts the last two itself, but what the pages get is made up from the passes that reached him
    Record->KeptPossession = sprite[found].PassesReceived;
    Record->FailedToControl = sprite[found].PassesReceived * (100 - sprite[found].Control) / 40;
    Record->Hesitated = sprite[found].PassesReceived * (100 - sprite[found].Composure) / 40;

    Record->Interceptions = sprite[found].Interceptions;
    Record->RunsMade = sprite[found].RunsMade;
    Record->ChallengesAvoided = sprite[found].ChallengesAvoided;
    Record->CrossingOpportunities = sprite[found].CrossingOpportunities;
    Record->UsefulCrosses = sprite[found].UsefulCrosses;
    Record->PoorCrosses = sprite[found].PoorCrosses;
    Record->ChallengesMade = sprite[found].ChallengesMade;
    Record->TacklesWon = sprite[found].TacklesWon;

    Record->GeneralFouls = sprite[found].GeneralFouls;
    Record->MinorFouls = sprite[found].MinorFouls;
    Record->DirtyFouls = sprite[found].DirtyFouls;
    Record->CynicalFouls = sprite[found].CynicalFouls;
    Record->Handballs = sprite[found].Handballs;
    Record->ShotsHeld = sprite[found].ShotsHeld;
    Record->ShotsParried = sprite[found].ShotsParried;
    Record->ShotsTipped = sprite[found].ShotsTipped;
    Record->ShotsFumbled = sprite[found].ShotsFumbled;
    Record->PensFaced = sprite[found].PensFaced;
    Record->PensSaved = sprite[found].PensSaved;
    Record->GoalsConceded = sprite[found].GoalsConceded;
    Record->CrossesTaken = sprite[found].CrossesTaken;
    Record->CrossesCleared = sprite[found].CrossesCleared;
    Record->Clearances = sprite[found].Clearances;
    Record->CrossesFumbled = sprite[found].CrossesFumbled;
    Record->Mistakes = sprite[found].Mistakes;
    Record->KnocksTaken = sprite[found].KnocksTaken;
    Record->KickedToFuck = sprite[found].KickedToFuck;

    Record->TimeOn = sprite[found].TimeOn / 333;
    Record->TimeOff = sprite[found].TimeOff / 333;

    Record->PlayedInGoal = sprite[found].PlayedInGoal;
    Record->PlayedOutfield = sprite[found].PlayedOutfield;
    Record->KeyActions[KEY_PASS] = sprite[found].KeyActions[KEY_PASS];
    Record->KeyActions[KEY_RUN] = sprite[found].KeyActions[KEY_RUN];
    Record->KeyActions[KEY_CROSS] = sprite[found].KeyActions[KEY_CROSS];
    Record->KeyActions[KEY_TACKLE] = sprite[found].KeyActions[KEY_TACKLE];
    Record->KeyActions[KEY_INTERCEPTION] = sprite[found].KeyActions[KEY_INTERCEPTION];
    Record->KeyActions[KEY_CLEARANCE] = sprite[found].KeyActions[KEY_CLEARANCE];
    Record->Cards = sprite[found].yellow_card_flag;

    Record->DefensiveHeadersWon = sprite[found].DefensiveHeadersWon;
    Record->AttackingHeadersWon = sprite[found].AttackingHeadersWon;
    Record->Offsides = sprite[found].Offsides;
    Record->PensTaken = sprite[found].PensTaken;
    Record->PensScored = sprite[found].PensScored;
    Record->FKTaken = sprite[found].FKTaken;
    Record->FKScored = sprite[found].FKScored;
    Record->CornerTaken = sprite[found].CornerTaken;
    Record->CornerScored = sprite[found].CornerScored;
    Record->LostPossession = sprite[found].LostPossession;

    for (i = 0; i < 16; i++) {
        Record->PassesTo[i] = sprite[found].PassesTo[i];
        Record->PassesToComplete[i] = sprite[found].PassesToComplete[i];
    }
    Record->PassesToSpace = sprite[found].PassesToSpace;
    Record->PassesToSpaceComplete = sprite[found].PassesToSpaceComplete;

    if (sprite[found].red_card_flag) {
        Record->Cards = 3;
    }

    Record->Condition = sprite[found].Condition;
}

/*
================
Football_InitGetPlayerQuickMatchRecord

Looks for the player who has done most, for the percentages of Football_GetPlayerQuickMatchRecord()
================
*/
void Football_InitGetPlayerQuickMatchRecord(void)
{
    short found;

    TopInvolvement = 1;

    for (found = 0; found < 32; found++) {
        if (sprite[found].Involvement > TopInvolvement) {
            TopInvolvement = sprite[found].Involvement;
        }
    }
}

/*
================
Football_GetPlayerQuickMatchRecord

The few numbers about a player that the lists show, after Football_InitGetPlayerQuickMatchRecord(). Cards is 0 to 2 for yellow ones and 3 for a red
one.
================
*/
void Football_GetPlayerQuickMatchRecord(Football_PlayerQuickMatchRecordT *Record, short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;

    Record->Condition = sprite[found].Condition;
    Record->Involvement = (long) (sprite[found].Involvement * 95) / TopInvolvement;
    Record->Performance = CalcGamePerformance(EndGame, found);
    Record->Goals = sprite[found].GoalsScored;
    Record->Cards = sprite[found].yellow_card_flag;

    if (sprite[found].red_card_flag) {
        Record->Cards = 3;
    }
}

/*
================
Football_IsPlayerOnPitch
================
*/
short Football_IsPlayerOnPitch(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    return !sprite[found].disabled;
}

/*
================
Football_IsPlayerOnBench

Whether the player is a substitute who hasn't come on
================
*/
short Football_IsPlayerOnBench(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    if (sprite[found].Substitute && sprite[found].Performance == 0) {
        return TRUE;
    }
    return FALSE;
}

/*
================
Football_IsPlayerInjured

How badly the player is injured, or 0
================
*/
short Football_IsPlayerInjured(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    return sprite[found].Injured > 0 ? sprite[found].Injured : 0;
}

/*
================
Football_HasPlayerBeenStretcheredOff

Whether the player was injured and has been replaced
================
*/
short Football_HasPlayerBeenStretcheredOff(short Team, short Player)
{
    short found;    // our name: the functions with a loop have it

    found = Player + Team * 16;
    if (sprite[found].Substituted && sprite[found].Injured) {
        return TRUE;
    }
    return FALSE;
}

/*
================
Football_SwapPlayerPositions

Exchanges two players in the team's line-up, the bench included. They are counted from 0 to 15 within the team, and both have to be in the line-up.
================
*/
void Football_SwapPlayerPositions(short Team, short Player1, short Player2)
{
    short temp1;
    short temp2;
    short temp;    // our name

    for (found = 0; found < 16; found++) {
        if (position_swap_table[Team][found] == Player1 + Team * 16) {
            temp1 = found;
        } else if (position_swap_table[Team][found] == Player2 + Team * 16) {
            temp2 = found;
        }
    }

    temp = position_swap_table[Team][temp1];
    position_swap_table[Team][temp1] = position_swap_table[Team][temp2];
    position_swap_table[Team][temp2] = temp;
}

/*
================
Football_EffectSubstitution

Takes a player off and puts the substitute in the same place. Both are counted within the team.
================
*/
void Football_EffectSubstitution(short Team, short PlayerOn, short PlayerOff)
{
    short found_on, found_off;    // our names

    found_on = PlayerOn + Team * 16;
    found_off = PlayerOff + Team * 16;

    InfoBar(11, found_on, found_off);
    StoreGameEvent(1, Team, found_off, found_on);

    Football_AwaitingSubstitution[Team] = 0;
    Football_SwapPlayerPositions(Team, PlayerOn, PlayerOff);

    sprite[found_off].Substituted++;
    sprite[found_off].disabled = 1;

    sprite[found_on].Substitute = 0;
    sprite[found_on].disabled = 0;
    sprite[found_on].Performance = 50;

    sprite[found_on].action = sprite[found_off].action;
    sprite[found_on].xpos_long = sprite[found_off].xpos_long;
    sprite[found_on].ypos_long = sprite[found_off].ypos_long;
    sprite[found_on].targetx = sprite[found_off].targetx;
    sprite[found_on].targety = sprite[found_off].targety;

    no_subs[Team]++;
}

/*
================
Football_ReSetupTacticData

Puts the team's first tactic back in use for the eleven players on the pitch
================
*/
void Football_ReSetupTacticData(short Team)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();

    memcpy(InGameTactics[Team], Info->TeamInfo[Team].TeamTactics[0], sizeof(InGameTactics[Team]));
}

/*
================
Football_GetTacticData

The tactics in use for the eleven players of the team
================
*/
PlayerTacticsT *Football_GetTacticData(short Team)
{
    return InGameTactics[Team];
}

/*
================
Football_InitHalf

No substitution is waiting at the start of a half
================
*/
void Football_InitHalf(void)
{
    Football_AwaitingSubstitution[1] = Football_AwaitingSubstitution[0] = 0;
}

/*
================
Football_IsPlayerCaptain

Whether the player, from 0 to 15 within the team, is its captain
================
*/
short Football_IsPlayerCaptain(short team, short player)
{
    short found;    // our name: the functions with a loop have it

    found = player + team * 16;
    return captain[team] == found;
}

/*
================
Football_IsPlayerPenaltyTaker

Whether the player, from 0 to 15 within the team, takes its penalties
================
*/
short Football_IsPlayerPenaltyTaker(short team, short player)
{
    short found;    // our name: the functions with a loop have it

    found = player + team * 16;
    return taker_of_penalties[team] == found;
}

/*
================
Football_IsPlayerDirectFreeKickTaker

Whether the player, from 0 to 15 within the team, takes its free kicks at goal
================
*/
short Football_IsPlayerDirectFreeKickTaker(short team, short player)
{
    short found;    // our name: the functions with a loop have it

    found = player + team * 16;
    return taker_of_spfk[team] == found;
}

/*
================
Football_IsPlayerFreeKickTaker

The same as Football_IsPlayerDirectFreeKickTaker(): the match has only one taker for all free kicks
================
*/
short Football_IsPlayerFreeKickTaker(short team, short player)
{
    short found;    // our name: the functions with a loop have it

    found = player + team * 16;
    return taker_of_spfk[team] == found;
}

/*
================
Football_IsPlayerCornerTaker

Whether the player, from 0 to 15 within the team, takes its corners
================
*/
short Football_IsPlayerCornerTaker(short team, short player)
{
    found = player + team * 16;
    return taker_of_corners[team] == found;
}

/*
================
Football_SelectSuitableCaptain

The best leader of the first ten in the line-up, counted within the team
================
*/
short Football_SelectSuitableCaptain(short team)
{
    short player;
    short found;
    short best;
    short who, skill;    // our names

    best = 0;
    for (player = 0; player < 10; player++) {
        who = position_swap_table[team][player];
        skill = sprite[who].Leadership;
        if (skill > best) {
            best = skill;
            found = player;
        }
    }

    if (team == 0) {
        return position_swap_table[team][found];
    }
    return position_swap_table[team][found] - 16;
}

/*
================
Football_SelectSuitablePenaltyTaker

The player of the first ten in the line-up with the best nerves, counted within the team
================
*/
short Football_SelectSuitablePenaltyTaker(short team)
{
    short player;
    short found;
    short best;
    short who, skill;    // our names

    best = 0;
    for (player = 0; player < 10; player++) {
        // BUG: the skill at set pieces is that of player `team`, not of the one that is looked at
        who = position_swap_table[team][player];
        skill = sprite[who].Composure + sprite[team].Deadball;
        if (skill > best) {
            best = skill;
            found = player;
        }
    }

    if (team == 0) {
        return position_swap_table[team][found];
    }
    return position_swap_table[team][found] - 16;
}

/*
================
Football_SelectSuitableDirectFreeKickTaker

The player of the first ten in the line-up who passes best, counted within the team
================
*/
short Football_SelectSuitableDirectFreeKickTaker(short team)
{
    short player;
    short found;
    short best;
    short who, skill;    // our names

    best = 0;
    for (player = 0; player < 10; player++) {
        // BUG: the skill at set pieces is that of player `team`, not of the one that is looked at
        who = position_swap_table[team][player];
        skill = sprite[who].Passing + sprite[team].Deadball;
        if (skill > best) {
            best = skill;
            found = player;
        }
    }

    if (team == 0) {
        return position_swap_table[team][found];
    }
    return position_swap_table[team][found] - 16;
}

/*
================
Football_SelectSuitableKickTaker

The same as Football_SelectSuitableDirectFreeKickTaker()
================
*/
short Football_SelectSuitableKickTaker(short team)
{
    short player;
    short found;
    short best;
    short who, skill;    // our names

    best = 0;
    for (player = 0; player < 10; player++) {
        // BUG: the skill at set pieces is that of player `team`, not of the one that is looked at
        who = position_swap_table[team][player];
        skill = sprite[who].Passing + sprite[team].Deadball;
        if (skill > best) {
            best = skill;
            found = player;
        }
    }

    if (team == 0) {
        return position_swap_table[team][found];
    }
    return position_swap_table[team][found] - 16;
}

/*
================
Football_AssignCaptain
================
*/
void Football_AssignCaptain(short team, short player)
{
    if (team == 0) {
        captain[team] = player;
    } else {
        captain[team] = player + 16;
    }
}

/*
================
Football_AssignPenaltyTaker
================
*/
void Football_AssignPenaltyTaker(short team, short player)
{
    if (team == 0) {
        taker_of_penalties[team] = player;
    } else {
        taker_of_penalties[team] = player + 16;
    }
}

/*
================
Football_AssignDirectFreeKickTaker
================
*/
void Football_AssignDirectFreeKickTaker(short team, short player)
{
    if (team == 0) {
        taker_of_spfk[team] = player;
    } else {
        taker_of_spfk[team] = player + 16;
    }
}

/*
================
Football_AssignFreeKickTaker

The same as Football_AssignDirectFreeKickTaker()
================
*/
void Football_AssignFreeKickTaker(short team, short player)
{
    if (team == 0) {
        taker_of_spfk[team] = player;
    } else {
        taker_of_spfk[team] = player + 16;
    }
}

/*
================
Football_AssignCornerTaker
================
*/
void Football_AssignCornerTaker(short team, short player)
{
    if (team == 0) {
        taker_of_corners[team] = player;
    } else {
        taker_of_corners[team] = player + 16;
    }
}

/*
================
CalcGamePerformance

How well a player has played so far, from 10 to 99, worked out from what the match has counted. 0 if he hasn't been on the pitch, -1 if his
Performance is below 0. At the end of the match the winners get 5 more.
================
*/
short CalcGamePerformance(short full_time_flag, short player)
{
    short performance;
    short win_bonus[2] = { 0 };

    if (full_time_flag) {
        if (gamegoals[0] > gamegoals[1]) {
            win_bonus[0] = 5;
        } else if (gamegoals[0] < gamegoals[1]) {
            win_bonus[1] = 5;
        }
    }

    if (sprite[player].Performance > 0) {
        performance = sprite[player].ShotsHeld * 3 + 65;
        performance += sprite[player].ShotsParried * 2;
        performance += sprite[player].ShotsTipped;
        performance += sprite[player].ShotsFumbled * -6;

        performance += sprite[player].ShotsHeld * 8;
        performance += sprite[player].PensSaved * 10;
        performance += sprite[player].ShotsParried * 5;
        performance += sprite[player].ShotsTipped * 5;
        performance += sprite[player].ShotsFumbled * -3;
        performance += sprite[player].CrossesTaken * 3;
        performance += sprite[player].CrossesCleared;
        performance += sprite[player].Clearances;
        performance += sprite[player].CrossesFumbled * -3;
        performance += sprite[player].Mistakes * -3;
        performance += sprite[player].ShotsOnTarget * 2;
        performance += (sprite[player].Shots - sprite[player].ShotsOnTarget) * -1;
        performance += sprite[player].MissedSitters * -2;
        performance += sprite[player].MissedPens * -3;
        performance += sprite[player].GoalsScored * 8;
        performance += sprite[player].SoloGoalsScored * 3;
        performance += sprite[player].Assists * 2;
        performance += sprite[player].OwnGoalsScored * -4;
        performance += sprite[player].FailedToControl * -1;
        performance += sprite[player].Hesitated * -1;
        performance += sprite[player].CompletedPasses;
        performance += (sprite[player].Passes - sprite[player].CompletedPasses) * -2;
        performance += sprite[player].Interceptions;
        performance += sprite[player].ChallengesAvoided * 2;
        performance += sprite[player].UsefulCrosses * 3;
        performance += sprite[player].PoorCrosses * -2;
        performance += sprite[player].TacklesWon * 2;
        performance += (sprite[player].GeneralFouls + sprite[player].MinorFouls) * -2;
        performance += (sprite[player].DirtyFouls + sprite[player].CynicalFouls) * -4;
        performance += sprite[player].Handballs * -1;
        performance += sprite[player].KeyActions[KEY_PASS];
        performance += sprite[player].KeyActions[KEY_RUN] * 3;
        performance += sprite[player].KeyActions[KEY_CROSS];
        performance += sprite[player].KeyActions[KEY_TACKLE];
        performance += sprite[player].KeyActions[KEY_INTERCEPTION];
        performance += sprite[player].KeyActions[KEY_CLEARANCE] * 5;

        performance += win_bonus[player / 16];

        if (performance < 10) {
            performance = 10;
        } else if (performance > 120) {
            performance = 99;
        } else if (performance > 100) {
            performance = 98;
        } else if (performance > 97) {
            performance = 97;
        }
        return performance;
    }

    if (sprite[player].Performance == 0) {
        return 0;
    }
    return -1;
}

/*
================
Football_GetScore

The goals of this match, and both matches together if there was a first leg. The other two are -1 if there was none, or if it ended 0:0.
================
*/
void Football_GetScore(short *home_goals, short *away_goals, short *home_agg, short *away_agg)
{
    *home_goals = gamegoals[0];
    *away_goals = gamegoals[1];

    if (GameOldGoals[0] == 0 && GameOldGoals[1] == 0) {
        *home_agg = -1;
        *away_agg = -1;
    } else {
        *home_agg = gamegoals[0] + GameOldGoals[0];
        *away_agg = gamegoals[1] + GameOldGoals[1];
    }
}
